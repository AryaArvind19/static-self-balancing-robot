# 🤖 Static Self-Balancing Robot

A two-wheeled self-balancing robot built using Arduino UNO, MPU6050, and stepper motors. The system maintains balance in real-time using a PID control algorithm and complementary filter-based sensor fusion.

---

## 📌 Overview

A two-wheeled robot behaves like an inverted pendulum—naturally unstable. This project stabilizes it by continuously sensing the tilt angle and applying corrective motor actions. The robot achieves stable balancing through real-time feedback control running at ~1 kHz.

---

## 🎯 Key Features

- **Real-time Control Loop**: ~1000 Hz update frequency for responsive stabilization
- **Non-blocking Motor Control**: No delay() calls; uses timer-based stepping
- **Sensor Fusion**: Complementary filter combines accelerometer and gyroscope data
- **PID Stabilization**: Proportional-Integral-Derivative control with tuned gains
- **Fall Detection**: Safety mechanism to stop motors when robot falls
- **Robust Hardware**: Compact design with dedicated motor drivers

---

## ⚙️ System Workflow

**Sense → Compute → Actuate → Repeat (~1 kHz loop)**

1. **Sensor**: MPU6050 (6-axis IMU: 3-axis accelerometer + 3-axis gyroscope)
2. **Filter**: Complementary filter fuses acceleration and angular velocity
3. **Controller**: PID algorithm calculates required motor speed
4. **Actuation**: Stepper motor drivers adjust wheel velocity

---

## 🧠 Core Concepts

### Complementary Filter
Combines two sensor modalities to overcome individual limitations:
- **Accelerometer**: Stable long-term reference but noisy and slow
- **Gyroscope**: Fast response but drifts over time
- **Result**: Reliable, accurate tilt angle estimation

### PID Control Algorithm
Three-term controller tuned for this system:
- **P (Proportional)**: Kp = 32 – Corrects current tilt angle
- **I (Integral)**: Ki = 0.2 – Eliminates long-term drift
- **D (Derivative)**: Kd = 12 – Dampens oscillations and overshooting

### Inverted Pendulum Physics
The robot is inherently unstable; small deviations compound rapidly. The control system must react within milliseconds to prevent falls.

---

## 🔌 Hardware Requirements

| Component | Specification |
|-----------|---------------|
| Microcontroller | Arduino UNO (ATmega328P) |
| IMU Sensor | MPU6050 (6-axis) |
| Motors | Stepper Motors (NEMA 17 recommended) |
| Motor Drivers | DRV8825 or A4988 (2x) |
| Power Supply | 12V (motor supply), 5V (Arduino) |
| Wheels | 2x wheels with ball caster for stability |

---

## 🔗 Pin Connections

| Component | Arduino Pin | Purpose |
|-----------|-------------|---------|
| STEP_L | D2 | Left motor step signal |
| DIR_L | D3 | Left motor direction control |
| STEP_R | D4 | Right motor step signal |
| DIR_R | D5 | Right motor direction control |
| EN | D8 | Motor driver enable |
| SDA | A4 | I2C data (MPU6050) |
| SCL | A5 | I2C clock (MPU6050) |

---

## 🚀 Getting Started

### Setup & Installation

1. **Clone the Repository**
   ```bash
   git clone https://github.com/AryaArvind19/static-self-balancing-robot.git
   cd static-self-balancing-robot
   ```

2. **Install Arduino IDE**
   - Download from [arduino.cc](https://www.arduino.cc/en/software)
   - Install required libraries:
     - MPU6050 (by Jeff Rowberg)
     - I2Cdev

3. **Hardware Assembly**
   - Connect stepper motor drivers to Arduino pins (see pin table above)
   - Connect MPU6050 via I2C (SDA → A4, SCL → A5)
   - Assemble robot chassis with wheels
   - Add calibration mass for proper balance point

4. **Upload Code**
   - Open `.ino` file in Arduino IDE
   - Select board: Arduino UNO
   - Select COM port and upload

---

## ⚙️ Configuration & Tuning

### PID Tuning Guide
Adjust these constants in the code based on robot behavior:

```cpp
float Kp = 32;   // Start here, increase if response is sluggish
float Ki = 0.2;  // Small value; prevent integral windup
float Kd = 12;   // Increase to reduce oscillations
```

**Tuning Steps**:
1. Start with P only (set I, D to 0)
2. Increase Kp until robot oscillates
3. Add D to dampen oscillations
4. Fine-tune I for steady-state error

### Calibration
- Place robot on flat surface
- Run calibration routine to measure sensor offsets
- Adjust `accelOffsetX`, `accelOffsetY`, `gyroOffsetZ` in code

---

## 📊 Results & Performance

- **Balancing Success**: Stable balance achieved for extended periods
- **Response Time**: Disturbance recovery in <50 ms
- **Oscillation Reduction**: Minimal overshoot after tuning
- **Power Efficiency**: ~500mA average current draw
- **Stability Range**: ±15° tilt angle before fall detection triggers

---

## 🔍 Troubleshooting

| Issue | Cause | Solution |
|-------|-------|----------|
| Robot falls forward/backward | PID gains incorrect | Retune Kp, Kd values |
| Oscillations don't dampen | Kd too low | Increase Kd gradually |
| Robot drifts sideways | Unbalanced motors | Verify equal motor speeds |
| No response to tilt | Sensor disconnected | Check I2C connections |
| Jerky movement | Stepper microsteps high | Reduce step resolution |

---

## 📚 Algorithm Details

### Complementary Filter Equation
```
theta = α * (theta + gyro * dt) + (1 - α) * accel_angle
```
Where α ≈ 0.98 (gyro weight), typically tuned empirically.

### PID Output
```
motor_speed = Kp * error + Ki * Σ(error) + Kd * d(error)/dt
```

---

## 🔮 Future Improvements

- [ ] Add rotary encoders for closed-loop velocity control
- [ ] Implement Kalman filter for better state estimation
- [ ] Upgrade to ESP32 for WiFi communication & remote control
- [ ] Add gyroscopic stabilization for 3D balance
- [ ] Implement autonomous navigation capabilities
- [ ] Add obstacle avoidance using ultrasonic sensors
- [ ] Data logging for performance analysis

---

## 👥 Team

- **Aditya Rao** – Hardware design & integration
- **Abhilash SY** – Control algorithm & PID tuning
- **Arvind Jayanth** – Sensor integration & calibration
- **Manjunath K** – Testing, documentation & safety

---

## 📖 References

- [MPU6050 Datasheet](https://invensense.tdk.com/products/motion-tracking/6-axis/)
- [Complementary Filter Theory](https://en.wikipedia.org/wiki/Inverted_pendulum)
- [PID Control Tutorial](https://en.wikipedia.org/wiki/Proportional%E2%80%93integral%E2%80%93derivative_controller)
- [Arduino Stepper Motor Control](https://www.arduino.cc/en/Reference/Stepper)

---

## 📄 License

This project is open-source and available under the MIT License. See LICENSE file for details.

---

## 🤝 Contributing

Contributions are welcome! Please:
1. Fork the repository
2. Create a feature branch (`git checkout -b feature/improvement`)
3. Commit changes (`git commit -m "Add improvement"`)
4. Push to branch (`git push origin feature/improvement`)
5. Open a Pull Request

---

**Last Updated**: 2026-04-25 | **Status**: Active Development