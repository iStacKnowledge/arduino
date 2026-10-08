# L293D DC Motor Control with Arduino Uno

A complete Arduino Uno project to control the **speed** and **direction** of a DC motor using the **L293D Dual H-Bridge Motor Driver IC**.

---

## 📌 Features

- **Direction Control:** Full H-Bridge control (Forward, Backward, Stop).
- **Speed Control:** Variable speed modulation using Arduino PWM (`analogWrite`).
- **Clean Code Architecture:** Modular function `setMotor(speed, direction)` with variable-driven control.

---

## 🛠️ Required Components

| Component | Quantity | Description |
| :--- | :--- | :--- |
| **Arduino Uno** | 1 | Microcontroller board |
| **L293D IC** | 1 | Quadruple Half-H Driver Chip (16-pin DIP) |
| **DC Motor** | 1 | 5V - 12V Brushed DC Motor |
| **External Power Source** | 1 | 6V - 12V Battery / DC Power Supply for motor |
| **Breadboard & Wires** | -- | Connecting wires |

---

## ⚡ L293D IC Pinout Reference

```
                   +---\/---+
     Enable 1 (PWM) | 1   16 | VCC1 (Logic 5V)
    Input 1 (IN1)   | 2   15 | Input 4
    Output 1 (OUT1) | 3   14 | Output 4
             GND    | 4   13 | GND
             GND    | 5   12 | GND
    Output 2 (OUT2) | 6   11 | Output 3
    Input 2 (IN2)   | 7   10 | Input 3
VCC2 (Motor Power)  | 8    9 | Enable 2
                    +--------+
```

---

## 🔌 Connection Table

| L293D Pin | Pin Name | Connected To | Notes |
| :--- | :--- | :--- | :--- |
| **Pin 1** | 1,2EN | **Arduino Pin 9** | Enable 1 (PWM pin for speed control) |
| **Pin 2** | 1A (IN1) | **Arduino Pin 8** | Direction input 1 |
| **Pin 3** | 1Y (OUT1) | **Motor Terminal 1** | Output to motor terminal |
| **Pin 4** | GND | **GND** | Shared Ground (Arduino + External Power) |
| **Pin 5** | GND | **GND** | Shared Ground |
| **Pin 6** | 2Y (OUT2) | **Motor Terminal 2** | Output to motor terminal |
| **Pin 7** | 2A (IN2) | **Arduino Pin 7** | Direction input 2 |
| **Pin 8** | VCC2 | **External Power (+V)** | 6V to 12V DC Motor Power Supply |
| **Pin 16**| VCC1 | **Arduino 5V** | 5V Logic Power Supply |

---

## 🕹️ H-Bridge Logic Truth Table

| Enable (Pin 1) | IN1 (Pin 2) | IN2 (Pin 7) | Motor Action |
| :---: | :---: | :---: | :--- |
| **LOW (0)** | X | X | **Motor Off (Disabled)** |
| **HIGH (1)** | **HIGH** | **LOW** | **Forward Rotation** |
| **HIGH (1)** | **LOW** | **HIGH** | **Reverse Rotation** |
| **HIGH (1)** | **LOW** | **LOW** | **Brake / Stop** |
| **HIGH (1)** | **HIGH** | **HIGH** | **Brake / Stop** |

---

## 🚀 Getting Started

1. Wire up the components as detailed in the **Connection Table** and **Circuit Diagram**.
2. Connect your Arduino Uno to your PC via USB.
3. Open [`dc-motor-L293D.ino`](file:///c:/Users/sharm/Documents/arduino/dc-motor-L293D/dc-motor-L293D.ino) in the Arduino IDE.
4. Select board: `Tools -> Board -> Arduino Uno`.
5. Select port: `Tools -> Port -> (Your Arduino COM Port)`.
6. Click **Upload** and open the **Serial Monitor** at `9600 baud` to view live status logs.

---

## ⚠️ Important Safety Guidelines

- **Shared Ground:** Ensure the ground pin of the external power supply and the Arduino GND are connected together.
- **Do NOT power the motor directly from Arduino 5V:** Motors draw high current and induce voltage spikes that can crash or permanently damage the microcontroller.
- **Heat Dissipation:** L293D IC pins 4, 5, 12, and 13 double as heat sinks. Connect them to a large ground copper area on a PCB or breadboard for thermal dissipation.
