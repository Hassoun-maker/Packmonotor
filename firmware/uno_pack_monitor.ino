// 3S pack monitor: cutoff + HM-10 Bluetooth
// Upload from the Arduino IDE (Uno on COM9, Serial Monitor 9600).

#include <SoftwareSerial.h>

// ========== SETTINGS ==========
const float CUTOFF_V = 3.1;            // cut load if any cell stays below this
const unsigned long CUTOFF_MS = 1000;  // for this long (ms)

// Calibration: new = old * (multimeter / printed T)
float tapScale[3] = {1.644, 2.005, 3.211};  // A0, A1, A2
// ==============================

const int PIN_LOAD = 8;   // load MOSFET gate

SoftwareSerial bt(2, 3);  // RX=D2, TX=D3

bool low[3] = {false, false, false};   // "has been low since lowSince[i]"
unsigned long lowSince[3] = {0, 0, 0};
unsigned long lastSend = 0;
bool cutoff = false;

float readTap(int pin, int i) {
  analogRead(pin);                // dummy read
  long sum = 0;
  for (int n = 0; n < 16; n++) {
    sum += analogRead(pin);
    delay(1);
  }
  float v = (sum / 16.0) * 5.0 / 1023.0;
  return v * tapScale[i];
}

void readCells(float c[3], float t[3]) {
  t[0] = readTap(A0, 0);
  t[1] = readTap(A1, 1);
  t[2] = readTap(A2, 2);
  c[0] = t[0];
  c[1] = t[1] - t[0];
  c[2] = t[2] - t[1];
}

void setup() {
  pinMode(PIN_LOAD, OUTPUT);
  digitalWrite(PIN_LOAD, LOW);    // load off at start

  Serial.begin(9600);
  bt.begin(9600);

  // Startup check
  float c[3], t[3];
  readCells(c, t);
  bool ok = true;
  for (int i = 0; i < 3; i++) {
    if (c[i] < CUTOFF_V) ok = false;
  }
  if (ok) digitalWrite(PIN_LOAD, HIGH);
  else cutoff = true;
}

void loop() {
  float c[3], t[3];
  readCells(c, t);

  // Cutoff check (stays off until you power the Uno off and on)
  if (!cutoff) {
    for (int i = 0; i < 3; i++) {
      if (c[i] < CUTOFF_V) {
        if (!low[i]) { low[i] = true; lowSince[i] = millis(); }
        if (millis() - lowSince[i] >= CUTOFF_MS) {
          digitalWrite(PIN_LOAD, LOW);
          cutoff = true;
        }
      } else {
        low[i] = false;
      }
    }
  }

  // Once per second
  if (millis() - lastSend >= 1000) {
    lastSend = millis();

    // Bluetooth line
    bt.print("C1 "); bt.print(c[0], 2);
    bt.print(" C2 "); bt.print(c[1], 2);
    bt.print(" C3 "); bt.println(c[2], 2);
    if (cutoff) bt.println("CUTOFF");

    // USB serial, with tap voltages for calibration
    Serial.print("C1 "); Serial.print(c[0], 2);
    Serial.print(" C2 "); Serial.print(c[1], 2);
    Serial.print(" C3 "); Serial.print(c[2], 2);
    Serial.print(" | T1 "); Serial.print(t[0], 2);
    Serial.print(" T2 "); Serial.print(t[1], 2);
    Serial.print(" T3 "); Serial.print(t[2], 2);
    Serial.println(cutoff ? " | CUTOFF" : "");
  }
}