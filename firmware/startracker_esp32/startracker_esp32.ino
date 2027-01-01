// Star tracker with 28BYJ-48, ULN2003 and ESP32
// Arduino IDE, board package "esp32" by Espressif, board "ESP32 Dev Module".
// Connect your phone to the Wi-Fi "StarTracker", then open http://192.168.4.1.

#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>
#include <esp_timer.h>
#include <math.h>

// Change the password before uploading, at least 8 characters
const char* WIFI_NAME = "StarTracker";
const char* WIFI_PASSWORD = "bitte-aendern";

// GPIO -> IN1, IN2, IN3, IN4 of the driver board
const int PINS[4] = {33, 25, 26, 27};

// BOOT button on the board: short press = start/stop, hold for 2 s = rewind
const int BUTTON_PIN = 0;
const uint32_t HOLD_MS = 2000;
const uint32_t DEBOUNCE_MS = 30;

// Dimensions from the 3D model
const double RADIUS_MM = 184.55;    // hinge to the pivot of the blocks
const double CLOSED_MM = 24.0;      // distance between the pivots with the arms closed
const double PITCH_MM = 0.8;        // M5
// 64 half steps x 63.68395. Some motors have exactly 64:1, use 4096 for those
const double STEPS_PER_TURN = 4075.7728;
const double SKY_RAD_S = 2.0 * M_PI / 86164.0905;

const double MAX_TURNS = 59.0;          // before the mechanical stop
const float FAST_SPEED = 700.0f;        // half steps per second
const float START_SPEED = 250.0f;
const float ACCELERATION = 500.0f;      // half steps per second^2
const int TICK_US = 250;
const double BIG_MOVE_TURNS = 5.0;      // the "5 turns" buttons, about 30 s

// While the motor runs, the position is saved once per second. The flash memory spreads
// these writes over its pages, so even nightly use does not wear it out.
const uint32_t SAVE_MS = 1000;

const uint8_t COIL_PATTERNS[8] = {0b0001, 0b0011, 0b0010, 0b0110, 0b0100, 0b1100, 0b1000, 0b1001};

enum Mode : int { IDLE, TRACKING, MOVING };

portMUX_TYPE motorLock = portMUX_INITIALIZER_UNLOCKED;
volatile int mode = IDLE;
volatile int32_t position = 0;   // half steps from the start position (arms closed)
volatile int32_t target = 0;
volatile bool reversed = false;
bool startSet = false;
int64_t startTime = 0;
double startAngle = 0;
double phase = 0;
float speed = START_SPEED;

int32_t savedPosition = INT32_MIN;
bool savedStartSet = false;
bool savedRunning = false;
uint32_t lastSave = 0;
bool powerWasLost = false;   // the motor was running when the power failed
WebServer server(80);
Preferences storage;
esp_timer_handle_t motorTimer;

double angleAt(double turns) {
  double distance = CLOSED_MM + PITCH_MM * turns;
  return 2.0 * asin(distance / (2.0 * RADIUS_MM));
}

double turnsAt(double angle) {
  return (2.0 * RADIUS_MM * sin(angle / 2.0) - CLOSED_MM) / PITCH_MM;
}

int32_t maxPosition() { return (int32_t)(MAX_TURNS * STEPS_PER_TURN); }

void setCoils(uint8_t bits) {
  for (int i = 0; i < 4; i++) digitalWrite(PINS[i], (bits >> i) & 1);
}

uint8_t coilPattern() {
  int i = position & 7;
  return COIL_PATTERNS[reversed ? (7 - i) : i];
}

void step(int direction) {
  position = position + direction;
  setCoils(coilPattern());
}

// Runs every 250 microseconds in the timer task
void motorTick(void*) {
  static int counter = 0;
  static int64_t lastTick = 0;
  int64_t now = esp_timer_get_time();
  // Saving can hold up this task for some milliseconds. The motor then stands still and must speed up again
  bool wasHeldUp = now - lastTick > 3000;
  lastTick = now;
  bool calculate = (++counter & 7) == 0;  // every 2 ms is enough, one half step takes 15 ms
  portENTER_CRITICAL(&motorLock);
  if (wasHeldUp) speed = START_SPEED;
  if (mode == TRACKING && calculate) {
    double seconds = (now - startTime) * 1e-6;
    // Corrects the chord error of the straight rod (isosceles triangle)
    double wanted = turnsAt(startAngle + SKY_RAD_S * seconds) * STEPS_PER_TURN;
    if (position >= maxPosition()) {
      mode = IDLE;
      setCoils(0);
    } else if (wanted >= position + 1) {
      step(1);
    }
  } else if (mode == MOVING) {
    int32_t remaining = target - position;
    if (remaining == 0) {
      mode = IDLE;
      setCoils(0);
    } else {
      float dt = TICK_US * 1e-6f;
      float brakingSpeed = sqrtf(START_SPEED * START_SPEED + 2.0f * ACCELERATION * (float)abs(remaining));
      speed = fminf(fminf(speed + ACCELERATION * dt, FAST_SPEED), brakingSpeed);
      phase += speed * dt;
      if (phase >= 1.0) {
        phase -= 1.0;
        step(remaining > 0 ? 1 : -1);
      }
    }
  }
  portEXIT_CRITICAL(&motorLock);
}

void stopMotor() {
  portENTER_CRITICAL(&motorLock);
  mode = IDLE;
  setCoils(0);  // the threaded rod holds its position by itself
  portEXIT_CRITICAL(&motorLock);
}

void moveTo(int32_t newTarget) {
  portENTER_CRITICAL(&motorLock);
  target = newTarget;
  speed = START_SPEED;
  phase = 0;
  mode = MOVING;
  portEXIT_CRITICAL(&motorLock);
}

// The threaded rod holds its position without power. After a power failure the saved position is
// therefore still right, except for the last second (at most 0.02 turns tracking, 0.2 turns moving fast).
void savePosition() {
  bool running = mode != IDLE;
  int32_t current = position;
  uint32_t now = millis();
  if (running && !savedRunning) {
    storage.putBool("run", true);
    savedRunning = true;
  }
  if (current != savedPosition && (!running || now - lastSave >= SAVE_MS)) {
    storage.putInt("pos", current);
    savedPosition = current;
    lastSave = now;
  }
  if (startSet != savedStartSet) {
    storage.putBool("null", startSet);
    savedStartSet = startSet;
  }
  if (!running && savedRunning) {
    storage.putBool("run", false);
    savedRunning = false;
  }
}

// Moves by some turns for the setup. With a start position, the arms stay within their range
void moveBy(double turns) {
  if (mode != IDLE) return;
  powerWasLost = false;
  int32_t goal = position + (int32_t)(turns * STEPS_PER_TURN);
  if (startSet && goal > maxPosition()) goal = maxPosition();
  // Only the small move may go below the start position, to correct it
  if (startSet && turns <= -1.0 && goal < 0) goal = min((int32_t)position, (int32_t)0);
  moveTo(goal);
}

bool startTracking() {
  if (!startSet || mode != IDLE) return false;
  powerWasLost = false;
  portENTER_CRITICAL(&motorLock);
  startAngle = angleAt(position / STEPS_PER_TURN);
  startTime = esp_timer_get_time();
  mode = TRACKING;
  portEXIT_CRITICAL(&motorLock);
  return true;
}

void rewindArms() {
  if (!startSet) return;
  stopMotor();
  powerWasLost = false;
  moveTo(0);
}

// While the motor stands still, the LEDs on the driver board show the status:
// short flash every 3 s = ready, fast blinking = start position missing. While running they light up by themselves.
// Only the coils for the current motor position are powered, so the motor does not turn.
void showStatus() {
  static bool isOn = false;
  uint32_t now = millis();
  bool wanted = false;
  if (mode == IDLE) wanted = startSet ? (now % 3000 < 60) : (now % 600 < 150);
  if (wanted == isOn) return;
  portENTER_CRITICAL(&motorLock);
  if (mode == IDLE) setCoils(wanted ? coilPattern() : 0);
  portEXIT_CRITICAL(&motorLock);
  isOn = wanted;
}

void checkButton() {
  static bool raw = false, pressed = false, handled = false;
  static uint32_t changedAt = 0, pressedAt = 0;
  uint32_t now = millis();
  bool reading = digitalRead(BUTTON_PIN) == LOW;
  if (reading != raw) { raw = reading; changedAt = now; }
  if (raw != pressed && now - changedAt >= DEBOUNCE_MS) {
    pressed = raw;
    if (pressed) {
      pressedAt = now;
      // If the motor is running, pressing the button stops it at once
      handled = mode != IDLE;
      if (handled) stopMotor();
    } else if (!handled) {
      startTracking();
    }
  }
  if (pressed && !handled && now - pressedAt >= HOLD_MS) {
    handled = true;
    rewindArms();
  }
}

const char PAGE[] PROGMEM = R"HTML(<!doctype html><html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>Star Tracker</title><style>
body{background:#140000;color:#f55;font:18px system-ui;margin:0 auto;max-width:28rem;padding:1rem}
button{width:100%;padding:1rem;margin:.3rem 0;font:inherit;color:#f77;background:#300;border:1px solid #700;border-radius:.6rem}
button.main{font-size:1.4rem;background:#500}.pair{display:flex;gap:.6rem}#s{font-size:1.3rem;min-height:3.5rem}
</style></head><body><h1>Star Tracker</h1><p id="s">Connecting …</p>
<button class="main" onclick="r('start')">Track</button><button class="main" onclick="r('stop')">Stop</button>
<button onclick="r('rewind')">Rewind</button><h2>Setup</h2>
<div class="pair"><button onclick="r('close')">¼ turn close</button><button onclick="r('open')">¼ turn open</button></div>
<div class="pair"><button onclick="r('close-more')">5 turns close</button><button onclick="r('open-more')">5 turns open</button></div>
<button onclick="if(confirm('Is the gap between the arms 10 mm at the front?'))r('set-start')">Set start position</button>
<button onclick="if(confirm('Reverse the motor direction?'))r('reverse')">Reverse motor direction</button>
<script>const s=document.getElementById('s');
async function r(b){try{const a=await fetch('/'+b,{method:b=='status'?'GET':'POST'});s.textContent=await a.text()}catch(e){s.textContent='No connection'}}
setInterval(()=>r('status'),2000);r('status')</script></body></html>)HTML";

String statusText() {
  int m = mode;
  double u = position / STEPS_PER_TURN;
  if (!startSet) return m == IDLE ? "Please set the start position first." : "Motor is turning …";
  double openDegrees = (angleAt(u) - angleAt(0)) * 180.0 / M_PI;
  double minutesLeft = (angleAt(MAX_TURNS) - angleAt(u)) / SKY_RAD_S / 60.0;
  String t = powerWasLost && m == IDLE ? "Power was lost, position kept. " : "";
  t += m == TRACKING ? "Tracking" : (m == MOVING ? "Motor is moving" : "Stopped");
  t += ": " + String(openDegrees, 1) + "° open, " + String(max(0.0, minutesLeft), 0) + " min left";
  return t;
}

void reply(const String& text) { server.send(200, "text/plain; charset=utf-8", text); }

// Messages over USB (115200 baud) to follow along while testing
void logChanges() {
  static int lastMode = -1;
  static bool lastStartSet = false, lastReversed = false;
  static uint32_t lastLog = 0;
  int m = mode;
  bool changed = m != lastMode || startSet != lastStartSet || reversed != lastReversed;
  if (!changed && (m == IDLE || millis() - lastLog < 5000)) return;
  lastMode = m;
  lastStartSet = startSet;
  lastReversed = reversed;
  lastLog = millis();
  Serial.printf("[%lu s] steps %ld, direction %s, %s\n", (unsigned long)(lastLog / 1000), (long)position,
                reversed ? "reversed" : "normal", statusText().c_str());
}

void setup() {
  Serial.begin(115200);
  for (int p : PINS) { pinMode(p, OUTPUT); digitalWrite(p, LOW); }
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  // Keys "null" (start position set), "um" (direction reversed) and "run" (motor was running). The names are kept so that boards keep their saved settings
  storage.begin("tracker", false);
  position = storage.getInt("pos", 0);
  savedPosition = position;
  startSet = storage.getBool("null", false);
  savedStartSet = startSet;
  savedRunning = storage.getBool("run", false);
  powerWasLost = savedRunning && startSet;
  reversed = storage.getBool("um", false);

  WiFi.mode(WIFI_AP);
  bool wifiOn = WiFi.softAP(WIFI_NAME, WIFI_PASSWORD);
  Serial.printf("\nStar Tracker ready. Wi-Fi %s: %s, address http://%s\n", WIFI_NAME, wifiOn ? "on" : "ERROR",
                WiFi.softAPIP().toString().c_str());

  server.on("/", HTTP_GET, [] { server.send_P(200, "text/html; charset=utf-8", PAGE); });
  server.on("/status", HTTP_GET, [] { reply(statusText()); });
  server.on("/start", HTTP_POST, [] {
    startTracking();
    reply(statusText());
  });
  server.on("/stop", HTTP_POST, [] { stopMotor(); reply(statusText()); });
  server.on("/rewind", HTTP_POST, [] {
    rewindArms();
    reply(statusText());
  });
  server.on("/open", HTTP_POST, [] { moveBy(0.25); reply(statusText()); });
  server.on("/close", HTTP_POST, [] { moveBy(-0.25); reply(statusText()); });
  server.on("/open-more", HTTP_POST, [] { moveBy(BIG_MOVE_TURNS); reply(statusText()); });
  server.on("/close-more", HTTP_POST, [] { moveBy(-BIG_MOVE_TURNS); reply(statusText()); });
  server.on("/set-start", HTTP_POST, [] {
    stopMotor();
    position = position & 7;  // keep the coil phase, the error is below 0.002 turns
    startSet = true;
    powerWasLost = false;
    reply(statusText());
  });
  server.on("/reverse", HTTP_POST, [] {
    stopMotor();
    reversed = !reversed;
    // The old start position now counts in the wrong direction
    startSet = false;
    powerWasLost = false;
    savePosition();
    storage.putBool("um", reversed);
    reply("Direction reversed. Please set the start position again.");
  });
  server.begin();

  esp_timer_create_args_t args = {};
  args.callback = &motorTick;
  args.name = "motor";
  args.skip_unhandled_events = true;  // never make up for missed steps in a burst, the motor would stall
  esp_timer_create(&args, &motorTimer);
  esp_timer_start_periodic(motorTimer, TICK_US);
}

void loop() {
  server.handleClient();
  checkButton();
  showStatus();
  logChanges();
  savePosition();
  delay(2);
}
