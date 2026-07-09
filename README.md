# 🤖 Obstacle Avoiding Robot

An Arduino-based obstacle avoiding robot that uses an ultrasonic sensor to scan its surroundings in steps and intelligently choose the most free direction to navigate.

---

## 📹 Demo
*(Add your video link here)*

---

## 🧠 How It Works

1. Robot moves forward continuously
2. When ultrasonic sensor detects an obstacle within 35cm it stops
3. Robot reverses away from the obstacle
4. It scans RIGHT in 5 steps measuring distance at each step
5. Returns to center
6. Scans LEFT in 5 steps measuring distance at each step
7. Compares both sides and turns toward the side with most free space
8. Bursts forward to clear the obstacle zone
9. Repeats!

---

## 🛒 Components

| Component | Quantity |
|---|---|
| Arduino Uno | 1 |
| HC-SR04 Ultrasonic Sensor | 1 |
| L298N Motor Driver Module | 1 |
| DC Gear Motors | 2 |
| 18650 Li-ion Batteries | 2 |
| 18650 Battery Holder | 1 |
| Robot Chassis with wheels | 1 |
| Jumper Wires | Several |

---

## 🔌 Wiring Connections

### Power
```
Battery +     →  L298N 12V pin
Battery +     →  Arduino VIN pin
Battery -     →  L298N GND pin
Battery -     →  Arduino GND pin
```

### L298N Motor Driver → Arduino
```
ENA  →  Pin 5
ENB  →  Pin 3
IN1  →  Pin 6
IN2  →  Pin 7
IN3  →  Pin 10
IN4  →  Pin 11
```

### L298N → Motors
```
OUT1  →  Left Motor wire 1
OUT2  →  Left Motor wire 2
OUT3  →  Right Motor wire 1
OUT4  →  Right Motor wire 2
```

### HC-SR04 Ultrasonic Sensor → Arduino
```
VCC   →  5V
GND   →  GND
TRIG  →  Pin 9
ECHO  →  Pin 8
```

---

## ⚙️ Tuning

Open the `.ino` file and adjust these values at the top:

```cpp
const int SAFE_DIST   = 35;   // increase if robot hits things
const int SPEED_LEFT  = 180;  // increase if left motor is slower
const int SPEED_RIGHT = 160;  // increase if right motor is slower
const int BACK_DELAY  = 600;  // increase to reverse further
const int STEP_DELAY  = 100;  // increase for wider scan steps
```

---

## 📦 How To Upload

1. Install [Arduino IDE](https://www.arduino.cc/en/software)
2. Clone this repo or download the `.ino` file
3. Open `obstacle_avoiding_robot.ino` in Arduino IDE
4. Select **Board** → Arduino Uno
5. Select correct **Port**
6. Click **Upload**

---

## ⚠️ Important Notes

- Battery must be **7.4V minimum** (2x 18650 Li-ion works perfectly)
- L298N ENA and ENB must be connected to Arduino pins 5 and 3 (no jumper caps needed)
- If one motor spins wrong direction swap its OUT wires on L298N
- Both battery + and - connect to BOTH L298N and Arduino directly

---

## 📄 License
MIT License — free to use and modify!
