/*
 * DIY kiln / muffle-furnace temperature controller (educational reference)
 *
 * Hardware (generic - verify against your own parts):
 *   - Arduino Uno/Nano
 *   - MAX6675 K-type thermocouple module: SCK=D11, CS=D10, SO(MISO)=D12
 *   - SSR driving the heater: control pin D9
 *
 * Safety:
 *   - The heater is mains-powered and gets extremely hot. The mains-side
 *     wiring must be done by a qualified electrician with power off.
 *   - Use an independent hardware over-temperature cut-out / thermal fuse in
 *     series with the heater. The software limit below is NOT a substitute.
 *   - SSRs can fail shorted; add a mechanical contactor / thermal fuse for
 *     critical kilns.
 *   - PID gains are example starting points only - tune for your own kiln.
 *
 * Libraries (Library Manager):
 *   - "PID" by Brett Beauregard
 *   - "Adafruit MAX6675"
 */

#include <SPI.h>
#include <PID_v1.h>
#include <MAX6675.h>

// ---------------- Pins ----------------
const int thermoSCK = 11;
const int thermoCS  = 10;
const int thermoSO  = 12;
const int ssrPin    = 9;

// ---------------- Setpoint / safety (deg C) ----------------
const double SETPOINT_C      = 500.0;   // example target; change for your process
const double MAX_SAFE_TEMP_C = 1050.0;  // software cut-off; stay below element/kiln rating

// ---------------- PID (example starting gains; TUNE for your kiln) ----------------
double inputTemp = 0.0;
double outputPct = 0.0;
double setpoint  = SETPOINT_C;
double Kp = 1.5, Ki = 0.01, Kd = 0.3;
PID myPID(&inputTemp, &outputPct, &setpoint, Kp, Ki, Kd, DIRECT);

// ---------------- Time-proportional SSR output ----------------
const unsigned long WINDOW_MS = 2000;   // SSR cycle window
unsigned long windowStart = 0;
bool ssrOn = false;

// Adafruit MAX6675 constructor order: (SCLK, CS, MISO)
MAX6675 thermocouple(thermoSCK, thermoCS, thermoSO);

void setup() {
  Serial.begin(115200);
  SPI.begin();

  pinMode(ssrPin, OUTPUT);
  digitalWrite(ssrPin, LOW);

  myPID.SetMode(AUTOMATIC);
  myPID.SetOutputLimits(0, 100);   // output in percent
  myPID.SetSampleTime(1000);       // recompute PID once per second

  windowStart = millis();
  Serial.println(F("DIY kiln controller started (educational)."));
}

void loop() {
  double tempC = thermocouple.readCelsius();

  // MAX6675 returns NaN on thermocouple open / fault
  if (isnan(tempC)) {
    digitalWrite(ssrPin, LOW);
    ssrOn = false;
    Serial.println(F("THERMOCOUPLE FAULT - heater off"));
    delay(1000);
    return;
  }

  inputTemp = tempC;

  // Software over-temperature protection
  if (inputTemp >= MAX_SAFE_TEMP_C) {
    digitalWrite(ssrPin, LOW);
    ssrOn = false;
    Serial.print(F("OVER-TEMP CUT-OFF at "));
    Serial.print(inputTemp, 1);
    Serial.println(F(" C - heater off"));
    delay(1000);
    return;
  }

  myPID.Compute();

  // Time-proportional SSR drive inside WINDOW_MS
  unsigned long now = millis();
  unsigned long onMs = (unsigned long)(outputPct / 100.0 * WINDOW_MS);

  if (now - windowStart >= WINDOW_MS) {
    windowStart = now;
  }

  bool shouldBeOn = (now - windowStart) < onMs;
  if (shouldBeOn != ssrOn) {
    ssrOn = shouldBeOn;
    digitalWrite(ssrPin, ssrOn ? HIGH : LOW);
  }

  Serial.print(F("T="));
  Serial.print(inputTemp, 1);
  Serial.print(F(" C  SP="));
  Serial.print(setpoint, 0);
  Serial.print(F(" C  OUT="));
  Serial.print(outputPct, 1);
  Serial.print(F("%  SSR="));
  Serial.println(ssrOn ? F("ON") : F("off"));

  delay(250);
}
