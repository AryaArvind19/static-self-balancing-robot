\# 🤖 Static Self-Balancing Robot



A two-wheeled self-balancing robot built using Arduino UNO, MPU6050, and stepper motors.

The system maintains balance in real-time using a PID control algorithm and sensor fusion.



\---



\## 📌 Overview



A two-wheeled robot behaves like an inverted pendulum, meaning it is naturally unstable.

This project stabilizes the robot by continuously sensing its tilt angle and applying corrective motor actions.



\---



\## ⚙️ System Workflow



\*\*Sense → Compute → Actuate → Repeat (\~1 kHz loop)\*\*



\* \*\*Sensor:\*\* MPU6050 (Accelerometer + Gyroscope)

\* \*\*Filter:\*\* Complementary Filter

\* \*\*Controller:\*\* PID (Kp = 32, Ki = 0.2, Kd = 12)

\* \*\*Actuation:\*\* Stepper Motors via drivers



\---



\## 🧠 Core Concepts



\### Complementary Filter



\* Combines accelerometer (stable but noisy) and gyroscope (smooth but drifting)

\* Produces a reliable tilt angle for control



\### PID Control



\* \*\*P:\*\* Corrects current tilt

\* \*\*I:\*\* Fixes long-term drift

\* \*\*D:\*\* Reduces oscillations



\---



\## 🔗 Pin Connections



| Component | Arduino Pin |

| --------- | ----------- |

| STEP\_L    | D2          |

| DIR\_L     | D3          |

| STEP\_R    | D4          |

| DIR\_R     | D5          |

| EN        | D8          |

| SDA       | A4          |

| SCL       | A5          |



\---



\## 🚀 Features



\* Real-time control loop (\~1000 Hz)

\* Non-blocking motor control (no delay())

\* Complementary filter for sensor fusion

\* PID-based stabilization

\* Fall detection safety mechanism



\---



\## 📊 Results



\* Stable balancing achieved

\* Reduced oscillations after tuning

\* Fast response to disturbances



\---



\## 👥 Team



\* Aditya Rao – Hardware

\* Abhilash SY – Control Algorithm

\* Arvind Jayanth – Sensor Integration

\* Manjunath K – Testing \& Documentation



\---



\## 🔮 Future Improvements



\* Add encoders for closed-loop control

\* Implement Kalman filter

\* Upgrade to ESP32

\* Add navigation capabilities



\## Contribution



\### Manjunath K – Testing \& Documentation



\- Reviewed and improved project documentation

\- Added contribution section for clarity

\- Verified system workflow and explained components

\---

