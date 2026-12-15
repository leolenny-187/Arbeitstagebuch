#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();

const int TRIG_PIN = 2;
const int ECHO_PIN = 3;

const uint8_t CH_RADAR_PAN = 0;
const uint8_t CH_RADAR_TILT = 3;
const uint8_t CH_LAUNCHER_PAN = 4;
const uint8_t CH_LAUNCHER_TILT = 8;
const uint8_t CH_TRIGGER = 12;

const int TARGET_THRESHOLD_CM = 50;
const int TRIGGER_REST_POS = 105;
const int TRIGGER_PULL_POS = 575;

const int PAN_START = 100;
const int PAN_END = 280;
const int PAN_STEP = 15;
const int TILT_STEPS[] = {100, 110, 120, 130, 140, 150, 160, 170};
const int NUM_ROWS = sizeof(TILT_STEPS) / sizeof(TILT_STEPS[0]);

bool getLimits(uint8_t channel, int &minPulse, int &maxPulse);
int transferPulse(int pulse, uint8_t fromChannel, uint8_t toChannel);
bool runRasterScan();
bool scanAndEngage(int panPulse, int tiltPulse);
long readDistanceCM();
void fireMechanism();
void moveServo(uint8_t channel, int pulse);

void setup() {
  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIG_PIN, LOW);

  pwm.begin();
  pwm.setPWMFreq(50);
  delay(10);

  moveServo(CH_TRIGGER, TRIGGER_REST_POS);
  moveServo(CH_RADAR_TILT, TILT_STEPS[0]);
  moveServo(CH_LAUNCHER_TILT, transferPulse(TILT_STEPS[0], CH_RADAR_TILT, CH_LAUNCHER_TILT));
  moveServo(CH_RADAR_PAN, PAN_START);
  moveServo(CH_LAUNCHER_PAN, transferPulse(PAN_START, CH_RADAR_PAN, CH_LAUNCHER_PAN));

  delay(1000);
  Serial.println("System mit PCA9685 bereit. Starte Umgebungsscan...");
}

void loop() {
  if (runRasterScan()) {
    delay(500);
  }
}

bool getLimits(uint8_t channel, int &minPulse, int &maxPulse) {
  switch (channel) {
    case CH_RADAR_PAN:     minPulse = 95;  maxPulse = 565; return true;
    case CH_RADAR_TILT:    minPulse = 100; maxPulse = 570; return true;
    case CH_LAUNCHER_PAN:  minPulse = 95;  maxPulse = 565; return true;
    case CH_LAUNCHER_TILT: minPulse = 95;  maxPulse = 570; return true;
    case CH_TRIGGER:       minPulse = 105; maxPulse = 575; return true;
    default: return false;
  }
}

int transferPulse(int pulse, uint8_t fromChannel, uint8_t toChannel) {
  int fromMin, fromMax, toMin, toMax;
  if (!getLimits(fromChannel, fromMin, fromMax)) return pulse;
  if (!getLimits(toChannel, toMin, toMax)) return pulse;
  return map(pulse, fromMin, fromMax, toMin, toMax);
}

bool runRasterScan() {
  for (int r = 0; r < NUM_ROWS; r++) {
    int tilt = TILT_STEPS[r];

    if (r % 2 == 0) {
      for (int pan = PAN_START; pan <= PAN_END; pan += PAN_STEP) {
        if (scanAndEngage(pan, tilt)) return true;
      }
    } else {
      for (int pan = PAN_END; pan >= PAN_START; pan -= PAN_STEP) {
        if (scanAndEngage(pan, tilt)) return true;
      }
    }
  }
  return false;
}

bool scanAndEngage(int panPulse, int tiltPulse) {
  moveServo(CH_RADAR_PAN, panPulse);
  moveServo(CH_RADAR_TILT, tiltPulse);
  delay(150);

  long distance = readDistanceCM();

  if (distance > 0 && distance <= TARGET_THRESHOLD_CM) {
    Serial.print("ZIEL ERKANNT! Distanz: ");
    Serial.print(distance);
    Serial.print(" cm | Pan: ");
    Serial.print(panPulse);
    Serial.print(" | Tilt: ");
    Serial.println(tiltPulse);

    moveServo(CH_LAUNCHER_PAN, transferPulse(panPulse, CH_RADAR_PAN, CH_LAUNCHER_PAN));
    moveServo(CH_LAUNCHER_TILT, transferPulse(tiltPulse, CH_RADAR_TILT, CH_LAUNCHER_TILT));
    delay(500);

    fireMechanism();

    delay(3000);
    return true;
  }

  return false;
}

long readDistanceCM() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return 999;

  return (long)(duration * 0.0343 / 2);
}

void fireMechanism() {
  Serial.println(">>> FEUER! Schnur wird gezogen... <<<");
  moveServo(CH_TRIGGER, TRIGGER_PULL_POS);
  delay(800);
  moveServo(CH_TRIGGER, TRIGGER_REST_POS);
  delay(300);
}

void moveServo(uint8_t channel, int pulse) {
  int minPulse, maxPulse;
  if (!getLimits(channel, minPulse, maxPulse)) return;
  pulse = constrain(pulse, minPulse, maxPulse);
  pwm.setPWM(channel, 0, pulse);
}
