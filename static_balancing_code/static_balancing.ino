#include <Wire.h>
#include <MPU6050.h>

MPU6050 mpu;

#define STEP_L 2
#define DIR_L  3
#define STEP_R 4
#define DIR_R  5
#define EN     8

// ── Tuning ──────────────────────────────────────────
float offset =  1.72;   // mechanical lean offset (degrees)
float alpha  =  0.98;  // complementary filter weight

float Kp = 32.0;
float Ki =  0.2;
float Kd =  12.0;

float FALL_ANGLE = 30.0;   // cut motors if fallen over
// ─────────────────────────────────────────────────────

float angle = 0;
float integral = 0;
float prevError = 0;

unsigned long prevTime;
unsigned long lastStepL = 0, lastStepR = 0;
bool stepStateL = false, stepStateR = false;

// Convert PID output (0–100) → step interval in microseconds
// Higher output = shorter interval = faster stepping
unsigned long outputToInterval(float absOutput) {
  // clamp
  if (absOutput < 1)   return 0;          // effectively stopped
  if (absOutput > 100) absOutput = 100;

  // map: output=1 → 8000µs (very slow), output=100 → 400µs (fast)
  return (unsigned long)(8000.0 - (absOutput / 100.0) * 7600.0);
}

void setup() {
  Serial.begin(115200);
  Wire.begin();
  mpu.initialize();

  pinMode(STEP_L, OUTPUT); pinMode(DIR_L, OUTPUT);
  pinMode(STEP_R, OUTPUT); pinMode(DIR_R, OUTPUT);
  pinMode(EN, OUTPUT);

  digitalWrite(EN, HIGH);
  delay(2000);
  digitalWrite(EN, LOW);

  prevTime = micros();
}

void loop() {
  // ── 1. Read IMU ──────────────────────────────────
  int16_t ax, ay, az, gx, gy, gz;
  mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);

  unsigned long now = micros();
  float dt = (now - prevTime) / 1e6;
  prevTime = now;

  // ── 2. Complementary Filter ──────────────────────
  float accAngle = atan2((float)ay, (float)az) * 180.0 / PI;
  if (accAngle >  90) accAngle -= 180;
  if (accAngle < -90) accAngle += 180;
  accAngle -= offset;

  float gyroRate = gx / 131.0;
  angle = alpha * (angle + gyroRate * dt) + (1 - alpha) * accAngle;

  // ── 3. Fall detection ────────────────────────────
  if (abs(angle) > FALL_ANGLE) {
    digitalWrite(EN, HIGH);   // disable drivers
    integral = 0;
    return;
  } else {
    digitalWrite(EN, LOW);
  }

  // ── 4. PID ───────────────────────────────────────
  float error = angle;

  integral += error * dt;
  integral = constrain(integral, -50, 50);  // anti-windup

  float derivative = (error - prevError) / dt;
  prevError = error;

  float output = Kp * error + Ki * integral + Kd * derivative;
  output = constrain(output, -100, 100);

  // ── 5. Direction ─────────────────────────────────
  if (output > 0) {
    digitalWrite(DIR_L, LOW);  digitalWrite(DIR_R, HIGH);
  } else {
    digitalWrite(DIR_L, HIGH); digitalWrite(DIR_R, LOW);
  }

  // ── 6. Non-blocking step generation ─────────────
  // Each motor gets its own timer; we toggle the step pin
  // at the rate demanded by |output|, without any delay().
  unsigned long interval = outputToInterval(abs(output));

  if (interval == 0) {
    // Dead-band: tiny error, don't step
    stepStateL = stepStateR = false;
    digitalWrite(STEP_L, LOW);
    digitalWrite(STEP_R, LOW);
  } else {
    if (now - lastStepL >= interval) {
      stepStateL = !stepStateL;
      digitalWrite(STEP_L, stepStateL ? HIGH : LOW);
      lastStepL = now;
    }
    if (now - lastStepR >= interval) {
      stepStateR = !stepStateR;
      digitalWrite(STEP_R, stepStateR ? HIGH : LOW);
      lastStepR = now;
    }
  }

  // ── 7. Debug (comment out when tuning physically) 
  Serial.print("A:"); Serial.print(angle, 2);
  Serial.print(" E:"); Serial.print(error, 2);
  Serial.print(" O:"); Serial.println(output, 1);
}