# Joystick-Controlled Toy Car (DC Motor & Servo Steering)

An Arduino Uno project that controls toy car movement using a **2-Axis Analog Joystick**. Moving the joystick **left and right (X-axis)** steers a **Servo Motor** just like a car's front wheels, while pushing it **up and down (Y-axis)** drives a **DC Motor** forward and backward with proportional PWM speed control via an **L293D Dual H-Bridge Motor Driver IC**.

---

## 📌 Features

- **Car-Style Servo Steering (X-Axis)**: Maps joystick left/right analog readings (`0–1023`) smoothly across $0^\circ–180^\circ$ on a Servo Motor (centered at $90^\circ$ on startup).
- **Bidirectional DC Drive & Speed Control (Y-Axis)**: Drives the DC motor forward or backward with variable PWM speed (`0–255`) proportional to how far the joystick is pushed.
- **Center Deadzone Filtering**: Holds the DC motor in `STOP` state when the Y-axis rests near center ($510 \le V_y \le 515$) to prevent motor jitter or creeping.
- **Modular H-Bridge Driver Logic**: Reuses the clean `setMotor(speed, dir)` and `enum Direction { FORWARD, BACKWARD, STOP }` pattern with the L293D IC.
- **Real-Time Serial Diagnostics**: Streams live `X value`, `Y value`, `Motor Speed`, and `Servo Val` to the Serial Monitor at `9600 baud`.

---

## 🛠️ Required Components

| Component | Quantity | Description |
| :--- | :---: | :--- |
| **Arduino Uno** | 1 | Microcontroller board (Uno R3, Nano, or compatible) |
| **2-Axis Joystick Module** | 1 | Dual potentiometer analog joystick (`VRx`, `VRy`) |
| **Servo Motor** | 1 | Micro Servo Motor (e.g., SG90 or MG90S) for steering |
| **L293D IC** | 1 | Quadruple Half-H Driver Chip (16-pin DIP) |
| **DC Motor** | 1 | 5V – 12V Brushed DC Motor for drive wheels |
| **External Power Source** | 1 | 6V – 12V Battery Pack / DC Power Supply for the DC motor |
| **Breadboard & Jumper Wires** | -- | Solderless breadboard and M/M & M/F jumper wires |

---

## ⚡ L293D IC Pinout Reference

```text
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

### 1. Arduino to 2-Axis Joystick & Steering Servo

| Arduino Pin | Connected Component | Pin / Wire | Notes |
| :--- | :--- | :--- | :--- |
| **A0 (Analog)** | **Joystick** | `VRx` | Reads X-axis analog position (`0–1023`) for steering |
| **A1 (Analog)** | **Joystick** | `VRy` | Reads Y-axis analog position (`0–1023`) for drive & speed |
| **Pin 10 (PWM)** | **Servo Motor** | Signal (Orange/Yellow) | PWM control signal for steering angle ($0^\circ–180^\circ$) |
| **5V** | **Joystick & Servo** | `VCC` / Red wire | +5V power rail (use external 5V if servo draws high current) |
| **GND** | **Joystick & Servo** | `GND` / Brown-Black wire | Common ground reference |

### 2. Arduino to L293D IC & DC Motor

| L293D Pin | Pin Name | Connected To | Notes |
| :--- | :--- | :--- | :--- |
| **Pin 1** | `1,2EN` (`ENA`) | **Arduino Pin 9 (PWM)** | Enable 1 (PWM pin for motor speed control) |
| **Pin 2** | `1A` (`IN1`) | **Arduino Pin 8** | Direction input 1 |
| **Pin 3** | `1Y` (`OUT1`) | **DC Motor Terminal 1** | Output to DC motor terminal |
| **Pins 4, 5, 12, 13** | `GND` | **Shared GND** | Common Ground (Arduino + External Power) |
| **Pin 6** | `2Y` (`OUT2`) | **DC Motor Terminal 2** | Output to DC motor terminal |
| **Pin 7** | `2A` (`IN2`) | **Arduino Pin 7** | Direction input 2 |
| **Pin 8** | `VCC2` | **External Power (+V)** | 6V – 12V DC motor power supply |
| **Pin 16** | `VCC1` | **Arduino 5V** | 5V logic power supply |

---

## 📐 Circuit Diagram

See [`circuit.mmd`](./circuit.mmd) for the standalone Mermaid schematic source.

```mermaid
flowchart LR
    subgraph Arduino_Uno["Arduino Uno"]
        A0["Analog Pin A0 (VRx)"]
        A1["Analog Pin A1 (VRy)"]
        D10["Pin 10 (PWM - Servo)"]
        D9["Pin 9 (PWM - ENA)"]
        D8["Pin 8 (Digital - IN1)"]
        D7["Pin 7 (Digital - IN2)"]
        V5["5V Pin"]
        GND["GND Pin"]
    end

    subgraph Joystick["2-Axis Joystick Module"]
        J_VCC["VCC (+5V)"]
        VRX["VRx (X-Axis / Steering)"]
        VRY["VRy (Y-Axis / Drive)"]
        J_GND["GND"]
    end

    subgraph SteeringServo["Steering Servo Motor"]
        SERVO_VCC["VCC (+5V)"]
        SERVO_SIG["Signal (Orange/Yellow)"]
        SERVO_GND["GND"]
    end

    subgraph L293D_IC["L293D IC Driver"]
        EN1["Pin 1 (1,2EN / ENA)"]
        IN1["Pin 2 (1A / IN1)"]
        OUT1["Pin 3 (1Y / OUT1)"]
        GND_IC["Pins 4, 5, 12, 13 (GND)"]
        OUT2["Pin 6 (2Y / OUT2)"]
        IN2["Pin 7 (2A / IN2)"]
        VCC2["Pin 8 (VCC2 - Motor V+)"]
        VCC1["Pin 16 (VCC1 - Logic 5V)"]
    end

    subgraph External_Power["External Power Supply"]
        EXT_POS["External Power (+) [6-12V]"]
        EXT_GND["External Power (-) GND"]
    end

    subgraph Motor["DC Drive Motor"]
        M1["Terminal 1"]
        M2["Terminal 2"]
    end

    %% Joystick Connections
    V5 -->|5V Logic Power| J_VCC
    VRX -->|X-Axis Analog| A0
    VRY -->|Y-Axis Analog| A1
    J_GND -->|Return Path| GND

    %% Steering Servo Connections
    V5 -->|5V Power| SERVO_VCC
    D10 -->|PWM Steering Signal| SERVO_SIG
    SERVO_GND -->|Return Path| GND

    %% L293D Signal Connections
    D9 -->|PWM Speed Signal| EN1
    D8 -->|Direction Control 1| IN1
    D7 -->|Direction Control 2| IN2

    %% L293D Power Connections
    V5 -->|Logic Power| VCC1
    EXT_POS -->|Motor Power| VCC2
    GND --- GND_IC
    EXT_GND --- GND_IC

    %% DC Motor Connections
    OUT1 --> M1
    OUT2 --> M2
```

---

## 🕹️ Joystick Mapping & Control Logic

### Steering (X-Axis on `A0`)

| Joystick X Reading (`VRx`) | Mapped Formula | Servo Angle | Steering Action |
| :---: | :--- | :---: | :--- |
| `0` (Full Left) | `(180 * 0) / 1023` | $0^\circ$ | Full Left Turn |
| `~512` (Center) | `(180 * 512) / 1023` | $\approx 90^\circ$ | Straight Ahead (Centered) |
| `1023` (Full Right) | `(180 * 1023) / 1023` | $180^\circ$ | Full Right Turn |

### Drive & Speed Control (Y-Axis on `A1` + L293D H-Bridge)

| Joystick Y Reading (`VRy`) | Speed Calculation | `IN1` | `IN2` | `ENA` (PWM) | Car Action |
| :--- | :--- | :---: | :---: | :---: | :--- |
| `tempMotorVal < 510` | `256 - (tempMotorVal / 2)` (constrained `0–255`) | `HIGH` | `LOW` | `1 – 255` | **Forward** (faster toward `0`) |
| `510 <= tempMotorVal <= 515` | `0` | `LOW` | `LOW` | `0` | **Stop / Deadzone** |
| `tempMotorVal > 515` | `(tempMotorVal / 2) - 256` (constrained `0–255`) | `LOW` | `HIGH` | `1 – 255` | **Backward** (faster toward `1023`) |

---

## 🚀 Getting Started

1. Wire the Joystick, Steering Servo, L293D IC, DC Motor, and external motor power supply according to the **Connection Table** and **Circuit Diagram**.
2. Connect your Arduino Uno to your PC via USB.
3. Open [`joystick-car-movement-dc-motor-and-servo.ino`](./joystick-car-movement-dc-motor-and-servo.ino) in the **Arduino IDE**.
4. Ensure the built-in `<Servo.h>` library is available.
5. Select your board (`Tools -> Board -> Arduino Uno`) and active COM port (`Tools -> Port`).
6. Click **Upload** ($\rightarrow$) and open the **Serial Monitor** at `9600 baud` to monitor live `X value`, `Y value`, `Motor Speed`, and `Servo Val` output.

---

## ⚠️ Important Safety Guidelines

- **Shared Ground:** Always connect the negative (`-`) terminal of the external motor power supply to the Arduino `GND` rail; without a common reference, control signals to the L293D will be unreliable.
- **Do NOT power the DC motor from Arduino 5V:** DC motors draw high current and produce inductive voltage spikes that can reset or permanently damage the microcontroller. Always use an external power source on L293D `Pin 8 (VCC2)`.
- **Servo Power Stability:** If using a heavy-duty or high-torque steering servo that causes the Arduino to brown out or reset under load, power the servo from a dedicated regulated 5V supply (keeping `GND` shared with the Arduino).
- **Heat Dissipation:** L293D pins 4, 5, 12, and 13 double as thermal heat sinks; keep all four grounded cleanly.
