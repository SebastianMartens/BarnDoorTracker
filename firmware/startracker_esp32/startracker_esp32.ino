// Star Tracker mit 28BYJ-48, ULN2003 und ESP32
// Arduino IDE, Boardpaket "esp32" von Espressif, Board "ESP32 Dev Module".
// Handy mit dem WLAN "StarTracker" verbinden, dann http://192.168.4.1 oeffnen.

#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>
#include <esp_timer.h>
#include <math.h>

// Vor dem Aufspielen aendern, mindestens 8 Zeichen
const char* WLAN_NAME = "StarTracker";
const char* WLAN_PASSWORT = "bitte-aendern";

// GPIO -> IN1, IN2, IN3, IN4 der Treiberplatine
const int PINS[4] = {33, 25, 26, 27};

// BOOT-Taster auf der Platine: kurz = Start/Stopp, 2 s halten = Zurueckspulen
const int TASTER = 0;
const uint32_t HALTEN_MS = 2000;
const uint32_t PRELLEN_MS = 30;

// Masse aus dem 3D-Modell
const double RADIUS_MM = 184.55;    // Scharnier bis Drehpunkt der Bloecke
const double GRUND_MM = 24.0;       // Abstand der Drehpunkte bei zugeklappten Armen
const double STEIGUNG_MM = 0.8;     // M5
// 64 Halbschritte x 63,68395. Manche Motoren haben genau 64:1, dann 4096 eintragen
const double SCHRITTE_PRO_UMDREHUNG = 4075.7728;
const double HIMMEL_RAD_S = 2.0 * M_PI / 86164.0905;

const double MAX_UMDREHUNGEN = 59.0;  // vor dem mechanischen Anschlag
const float SCHNELL = 700.0f;         // Halbschritte pro Sekunde
const float START_TEMPO = 250.0f;
const float RAMPE = 500.0f;           // Halbschritte pro Sekunde^2
const int TAKT_US = 250;

const uint8_t MUSTER[8] = {0b0001, 0b0011, 0b0010, 0b0110, 0b0100, 0b1100, 0b1000, 0b1001};

enum Modus : int { AUS, NACHFUEHREN, FAHREN };

portMUX_TYPE sperre = portMUX_INITIALIZER_UNLOCKED;
volatile int modus = AUS;
volatile int32_t position = 0;   // Halbschritte ab "zugeklappt"
volatile int32_t ziel = 0;
volatile bool umgekehrt = false;
bool nullGesetzt = false;
int64_t startZeit = 0;
double startWinkel = 0;
double phase = 0;
float tempo = START_TEMPO;

int32_t gespeichert = INT32_MIN;
WebServer server(80);
Preferences speicher;
esp_timer_handle_t takt;

double winkelBei(double umdrehungen) {
  double abstand = GRUND_MM + STEIGUNG_MM * umdrehungen;
  return 2.0 * asin(abstand / (2.0 * RADIUS_MM));
}

double umdrehungenBei(double winkel) {
  return (2.0 * RADIUS_MM * sin(winkel / 2.0) - GRUND_MM) / STEIGUNG_MM;
}

int32_t maxPosition() { return (int32_t)(MAX_UMDREHUNGEN * SCHRITTE_PRO_UMDREHUNG); }

void spulen(uint8_t bits) {
  for (int i = 0; i < 4; i++) digitalWrite(PINS[i], (bits >> i) & 1);
}

uint8_t spulenbild() {
  int i = position & 7;
  return MUSTER[umgekehrt ? (7 - i) : i];
}

void schritt(int richtung) {
  position = position + richtung;
  spulen(spulenbild());
}

// Laeuft alle 250 Mikrosekunden im Timer-Task
void motorTakt(void*) {
  static int zaehler = 0;
  bool rechnen = (++zaehler & 7) == 0;  // alle 2 ms genuegt, ein Halbschritt dauert 15 ms
  portENTER_CRITICAL(&sperre);
  if (modus == NACHFUEHREN && rechnen) {
    double sekunden = (esp_timer_get_time() - startZeit) * 1e-6;
    // Gleicht den Sehnenfehler der geraden Stange aus (gleichschenkliges Dreieck)
    double soll = umdrehungenBei(startWinkel + HIMMEL_RAD_S * sekunden) * SCHRITTE_PRO_UMDREHUNG;
    if (position >= maxPosition()) {
      modus = AUS;
      spulen(0);
    } else if (soll >= position + 1) {
      schritt(1);
    }
  } else if (modus == FAHREN) {
    int32_t rest = ziel - position;
    if (rest == 0) {
      modus = AUS;
      spulen(0);
    } else {
      float dt = TAKT_US * 1e-6f;
      float bremsen = sqrtf(START_TEMPO * START_TEMPO + 2.0f * RAMPE * (float)abs(rest));
      tempo = fminf(fminf(tempo + RAMPE * dt, SCHNELL), bremsen);
      phase += tempo * dt;
      if (phase >= 1.0) {
        phase -= 1.0;
        schritt(rest > 0 ? 1 : -1);
      }
    }
  }
  portEXIT_CRITICAL(&sperre);
}

void anhalten() {
  portENTER_CRITICAL(&sperre);
  modus = AUS;
  spulen(0);  // Die Gewindestange haelt sich selbst
  portEXIT_CRITICAL(&sperre);
}

void fahreZu(int32_t neuesZiel) {
  portENTER_CRITICAL(&sperre);
  ziel = neuesZiel;
  tempo = START_TEMPO;
  phase = 0;
  modus = FAHREN;
  portEXIT_CRITICAL(&sperre);
}

// Faellt waehrend der Fahrt der Strom aus, muss neu Null gesetzt werden
void standUngueltig() {
  speicher.putBool("null", false);
  gespeichert = INT32_MIN;
}

bool starten() {
  if (!nullGesetzt || modus != AUS) return false;
  standUngueltig();
  portENTER_CRITICAL(&sperre);
  startWinkel = winkelBei(position / SCHRITTE_PRO_UMDREHUNG);
  startZeit = esp_timer_get_time();
  modus = NACHFUEHREN;
  portEXIT_CRITICAL(&sperre);
  return true;
}

void zurueckspulen() {
  if (!nullGesetzt) return;
  anhalten();
  standUngueltig();
  fahreZu(0);
}

// Die LEDs der Treiberplatine zeigen im Stillstand den Zustand:
// alle 3 s kurz = bereit, schnelles Blinken = Null fehlt. Im Lauf leuchten sie von selbst.
// Bestromt wird nur die Stellung, in der der Motor schon steht, er dreht sich also nicht.
void statusZeigen() {
  static bool an = false;
  uint32_t jetzt = millis();
  bool soll = false;
  if (modus == AUS) soll = nullGesetzt ? (jetzt % 3000 < 60) : (jetzt % 600 < 150);
  if (soll == an) return;
  portENTER_CRITICAL(&sperre);
  if (modus == AUS) spulen(soll ? spulenbild() : 0);
  portEXIT_CRITICAL(&sperre);
  an = soll;
}

void tasterPruefen() {
  static bool roh = false, gedrueckt = false, erledigt = false;
  static uint32_t seitWechsel = 0, seitDruck = 0;
  uint32_t jetzt = millis();
  bool lesen = digitalRead(TASTER) == LOW;
  if (lesen != roh) { roh = lesen; seitWechsel = jetzt; }
  if (roh != gedrueckt && jetzt - seitWechsel >= PRELLEN_MS) {
    gedrueckt = roh;
    if (gedrueckt) {
      seitDruck = jetzt;
      // Laeuft der Motor, haelt schon das Druecken ihn an
      erledigt = modus != AUS;
      if (erledigt) anhalten();
    } else if (!erledigt) {
      starten();
    }
  }
  if (gedrueckt && !erledigt && jetzt - seitDruck >= HALTEN_MS) {
    erledigt = true;
    zurueckspulen();
  }
}

const char SEITE[] PROGMEM = R"HTML(<!doctype html><html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>Star Tracker</title><style>
body{background:#140000;color:#f55;font:18px system-ui;margin:0 auto;max-width:28rem;padding:1rem}
button{width:100%;padding:1rem;margin:.3rem 0;font:inherit;color:#f77;background:#300;border:1px solid #700;border-radius:.6rem}
button.haupt{font-size:1.4rem;background:#500}.zwei{display:flex;gap:.6rem}#s{font-size:1.3rem;min-height:3.5rem}
</style></head><body><h1>Star Tracker</h1><p id="s">Connecting …</p>
<button class="haupt" onclick="r('start')">Track</button><button class="haupt" onclick="r('stop')">Stop</button>
<button onclick="r('zurueck')">Rewind</button><h2>Setup</h2>
<div class="zwei"><button onclick="r('zu')">¼ turn close</button><button onclick="r('auf')">¼ turn open</button></div>
<button onclick="if(confirm('Is the gap between the arms 10 mm at the front?'))r('null')">Set start position</button>
<button onclick="if(confirm('Reverse the motor direction?'))r('richtung')">Reverse motor direction</button>
<script>const s=document.getElementById('s');
async function r(b){try{const a=await fetch('/'+b,{method:b=='status'?'GET':'POST'});s.textContent=await a.text()}catch(e){s.textContent='No connection'}}
setInterval(()=>r('status'),2000);r('status')</script></body></html>)HTML";

String zustand() {
  int m = modus;
  double u = position / SCHRITTE_PRO_UMDREHUNG;
  if (!nullGesetzt) return m == AUS ? "Please set the start position first." : "Motor is turning …";
  double grad = (winkelBei(u) - winkelBei(0)) * 180.0 / M_PI;
  double restMin = (winkelBei(MAX_UMDREHUNGEN) - winkelBei(u)) / HIMMEL_RAD_S / 60.0;
  String t = m == NACHFUEHREN ? "Tracking" : (m == FAHREN ? "Motor is moving" : "Stopped");
  t += ": " + String(grad, 1) + "° open, " + String(max(0.0, restMin), 0) + " min left";
  return t;
}

void antwort(const String& text) { server.send(200, "text/plain; charset=utf-8", text); }

// Meldungen ueber USB (115200 Baud) zum Mitlesen beim Test
void melden() {
  static int letzterModus = -1;
  static bool letzteNull = false, letzteRichtung = false;
  static uint32_t zuletzt = 0;
  int m = modus;
  bool neu = m != letzterModus || nullGesetzt != letzteNull || umgekehrt != letzteRichtung;
  if (!neu && (m == AUS || millis() - zuletzt < 5000)) return;
  letzterModus = m;
  letzteNull = nullGesetzt;
  letzteRichtung = umgekehrt;
  zuletzt = millis();
  Serial.printf("[%lu s] steps %ld, direction %s, %s\n", (unsigned long)(zuletzt / 1000), (long)position,
                umgekehrt ? "reversed" : "normal", zustand().c_str());
}

void setup() {
  Serial.begin(115200);
  for (int p : PINS) { pinMode(p, OUTPUT); digitalWrite(p, LOW); }
  pinMode(TASTER, INPUT_PULLUP);
  speicher.begin("tracker", false);
  position = speicher.getInt("pos", 0);
  gespeichert = position;
  nullGesetzt = speicher.getBool("null", false);
  umgekehrt = speicher.getBool("um", false);

  WiFi.mode(WIFI_AP);
  bool wlan = WiFi.softAP(WLAN_NAME, WLAN_PASSWORT);
  Serial.printf("\nStar Tracker ready. Wi-Fi %s: %s, address http://%s\n", WLAN_NAME, wlan ? "on" : "ERROR",
                WiFi.softAPIP().toString().c_str());

  server.on("/", HTTP_GET, [] { server.send_P(200, "text/html; charset=utf-8", SEITE); });
  server.on("/status", HTTP_GET, [] { antwort(zustand()); });
  server.on("/start", HTTP_POST, [] {
    starten();
    antwort(zustand());
  });
  server.on("/stop", HTTP_POST, [] { anhalten(); antwort(zustand()); });
  server.on("/zurueck", HTTP_POST, [] {
    zurueckspulen();
    antwort(zustand());
  });
  server.on("/auf", HTTP_POST, [] {
    if (modus == AUS) {
      int32_t z = position + (int32_t)(SCHRITTE_PRO_UMDREHUNG / 4);
      if (nullGesetzt) { z = min(z, maxPosition()); standUngueltig(); }
      fahreZu(z);
    }
    antwort(zustand());
  });
  server.on("/zu", HTTP_POST, [] {
    if (modus == AUS) {
      int32_t z = position - (int32_t)(SCHRITTE_PRO_UMDREHUNG / 4);
      if (nullGesetzt) standUngueltig();
      fahreZu(z);
    }
    antwort(zustand());
  });
  server.on("/null", HTTP_POST, [] {
    anhalten();
    position = position & 7;  // Spulenlage behalten, der Fehler ist unter 0,002 Umdrehungen
    nullGesetzt = true;
    gespeichert = INT32_MIN;
    antwort(zustand());
  });
  server.on("/richtung", HTTP_POST, [] {
    anhalten();
    umgekehrt = !umgekehrt;
    // Der alte Nullpunkt gilt jetzt in der falschen Richtung
    nullGesetzt = false;
    standUngueltig();
    speicher.putBool("um", umgekehrt);
    antwort("Direction reversed. Please set the start position again.");
  });
  server.begin();

  esp_timer_create_args_t args = {};
  args.callback = &motorTakt;
  args.name = "motor";
  esp_timer_create(&args, &takt);
  esp_timer_start_periodic(takt, TAKT_US);
}

void loop() {
  server.handleClient();
  tasterPruefen();
  statusZeigen();
  melden();
  // Stand nur im Stillstand sichern, das schont den Speicher
  if (modus == AUS && position != gespeichert) {
    gespeichert = position;
    speicher.putInt("pos", gespeichert);
    speicher.putBool("null", nullGesetzt);
  }
  delay(2);
}
