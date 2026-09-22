# Bidirectional Stepper Motor Control with Push Button

An Arduino project that controls the rotation direction of a **28BYJ-48 5V Stepper Motor** using a **ULN2003 Driver Board** and a momentary **Push Button Switch**. Pressing the button toggles the motor's rotation dynamically between **Clockwise (CW)** and **Counter-Clockwise (CCW)**, while outputting real-time status diagnostics to the Serial Monitor.

---

## 📌 Features

- **Bidirectional Motion Control**: Dynamic direction switching (CW $\leftrightarrow$ CCW) via a push button.
- **ULN2003 Darlington Driver Interface**: Drives the 4-phase unipolar stepper motor safely and efficiently.
- **Precision Step Sequencing**: Uses the standard Arduino `Stepper.h` library configured for 2048 steps per output shaft revolution.
- **Serial Diagnostics**: Real-time logging of button state (`0` or `1`) and direction flag (`1` = CW, `0` = CCW) at `9600 baud`.

---

## 🛠️ Required Components

| Component | Quantity | Description / Value |
| :--- | :---: | :--- |
| **Arduino Board** | 1 | Arduino Uno R3, Nano, or Mega |
| **Stepper Motor** | 1 | 28BYJ-48 (5V DC Geared Stepper Motor) |
| **Stepper Driver Board** | 1 | ULN2003A Darlington Transistor Driver Module |
| **Push Button** | 1 | Momentary Tactile Switch |
| **Pull-Down Resistor** | 1 | 10kΩ Resistor (Brown-Black-Orange) |
| **Breadboard & Jumper Wires** | 1 | Standard Solderless Breadboard & Male-to-Male / Male-to-Female wires |
| **Power Source / USB Cable** | 1 | USB Type-A/B Cable (or external 5V DC power supply) |

---

## 🔌 Circuit Pin Connections

### 1. Arduino to ULN2003 Driver Board

| Arduino Pin | ULN2003 Driver Pin | Description | Wire Color / Type |
| :--- | :--- | :--- | :--- |
| **Digital Pin 8** | **IN1** | Coil Phase 1 | Jumper Wire |
| **Digital Pin 9** | **IN2** | Coil Phase 2 | Jumper Wire |
| **Digital Pin 10** | **IN3** | Coil Phase 3 | Jumper Wire |
| **Digital Pin 11** | **IN4** | Coil Phase 4 | Jumper Wire |
| **5V** | **+ (Power)** | 5V DC Driver Power Supply | Jumper Wire |
| **GND** | **- (Ground)** | Common Ground Reference | Jumper Wire |

> **Note**: Connect the 5-pin keyed female connector from the 28BYJ-48 stepper motor directly into the matching white socket on the ULN2003 driver board (Blue, Pink, Yellow, Orange, Red wires).

---

### 2. Push Button Circuit (Pin A2)

| Component / Pin | Connected To | Wiring Details |
| :--- | :--- | :--- |
| **Push Button (Terminal 1)** | **5V Power Rail** | Connects to Arduino 5V supply |
| **Push Button (Terminal 2)** | **Analog Pin A2** | Signal input to Arduino |
| **Push Button (Terminal 2)** | **10kΩ Resistor $\rightarrow$ GND** | Pull-down resistor keeping `A2` at 0V (LOW) when button is not pressed |

---

## 📐 Circuit Diagrams

### Mermaid System Architecture

```mermaid
flowchart LR
    subgraph Arduino["Arduino Board"]
        D8["Digital Pin 8 (IN1)"]
        D9["Digital Pin 9 (IN2)"]
        D10["Digital Pin 10 (IN3)"]
        D11["Digital Pin 11 (IN4)"]
        A2["Analog Pin A2 (Button Input)"]
        VCC["5V Power"]
        GND["Ground (GND)"]
    end

    subgraph ButtonCircuit["Push Button & Pull-Down"]
        BTN["Push Button Switch"]
        R10K["10kΩ Pull-Down Resistor"]
    end

    subgraph Driver["ULN2003 Driver Board"]
        IN1["IN1"]
        IN2["IN2"]
        IN3["IN3"]
        IN4["IN4"]
        PWR_POS["+ (5V-12V)"]
        PWR_NEG["- (GND)"]
        JST["5-Pin Motor Header"]
    end

    subgraph Motor["28BYJ-48 Stepper Motor"]
        STEPPER["28BYJ-48 (5V Stepper)"]
    end

    %% Arduino to ULN2003 Driver Inputs
    D8 -->|IN1 Signal| IN1
    D9 -->|IN2 Signal| IN2
    D10 -->|IN3 Signal| IN3
    D11 -->|IN4 Signal| IN4

    %% Power Connections
    VCC -->|5V Rail| PWR_POS
    VCC -->|5V Rail| BTN
    PWR_NEG -->|Return Path| GND

    %% Button Circuit Connections
    BTN -->|Signal Read| A2
    BTN -->|Pulled to Ground| R10K
    R10K -->|Return Path| GND

    %% Driver to Stepper Motor
    JST -->|5-Wire Cable| STEPPER
```

---

### ASCII Circuit Schematic

```text
                  +-----------------------------------+
                  |            ARDUINO UNO            |
                  |                                   |
                  |  5V  GND   D8   D9   D10  D11  A2 |
                  +---|---|----|----|----|----|----|--+
                      |   |    |    |    |    |    |
           +----------+   |    |    |    |    |    |
           |              |    |    |    |    |    |
           |   +----------+    |    |    |    |    |
           |   |               |    |    |    |    |
           |   |   +-----------+    |    |    |    |
           |   |   |   +------------+    |    |    |
           |   |   |   |   +-------------+    |    |
           |   |   |   |   |   +--------------+    |
           |   |   |   |   |   |                   |
           |   |   |   |   |   |                   |
         [ +   -  IN1 IN2 IN3 IN4 ]                |
         |========================|                |
         |  ULN2003 DRIVER BOARD  |                |
         |                        |                |
         |  [Motor Connector]     |                |
         +-----------|------------+                |
                     | (5-pin Ribbon)              |
             [28BYJ-48 STEPPER]                    |
                                                   |
      5V Rail ----------------+                    |
                              |                    |
                           [BUTTON]                |
                              |                    |
                              +--------------------+
                              |
                            [10kΩ] (Pull-down Resistor)
                              |
     GND Rail ----------------+
```

---

## 🔍 Why Pin Order `(8, 10, 9, 11)` in Code?

In the sketch:
```cpp
Stepper myStepper(stepsPerRevolution, 8, 10, 9, 11);
```

### The Reason:
The standard Arduino `Stepper.h` library assumes a 2-wire or 4-wire bipolar stepping sequence where it alternates energizing pins in sequence **1 $\rightarrow$ 3 $\rightarrow$ 2 $\rightarrow$ 4**. 

However, the **28BYJ-48 unipolar stepper motor** connected to the **ULN2003 driver** requires sequential excitation of coils **IN1 $\rightarrow$ IN2 $\rightarrow$ IN3 $\rightarrow$ IN4**.

By defining the constructor as `(steps, 8, 10, 9, 11)` instead of `(8, 9, 10, 11)`, the library's internal phase swapping matches the physical winding order:
- **Phase 1** $\rightarrow$ Pin 8 (IN1)
- **Phase 2** $\rightarrow$ Pin 10 (IN3)
- **Phase 3** $\rightarrow$ Pin 9 (IN2)
- **Phase 4** $\rightarrow$ Pin 11 (IN4)

This eliminates motor stalling, jitter, or vibration and ensures smooth, continuous rotation in both directions.

---

## ⚙️ How It Works

1. **Initialization (`setup`)**:
   - `pinMode(A2, INPUT)` initializes the push button input pin.
   - `myStepper.setSpeed(5)` sets the motor speed to 5 RPM (Revolutions Per Minute).
   - `Serial.begin(9600)` opens serial communication for live monitoring.

2. **Button State Reading (`loop`)**:
   - `btnSwitchVal = digitalRead(switchPin);` reads the digital status of Pin A2.
   - With the 10kΩ pull-down resistor:
     - **Button NOT pressed**: Pin A2 is connected to GND (`0` / LOW).
     - **Button PRESSED**: Pin A2 connects to 5V (`1` / HIGH).

3. **Direction Toggle**:
   - When the button press is detected (`btnSwitchVal == 1`), `isClockwise = !isClockwise;` flips the direction boolean.

4. **Motor Stepping**:
   - If `isClockwise` is `true`, `myStepper.step(5)` steps 5 steps clockwise.
   - If `isClockwise` is `false`, `myStepper.step(-5)` steps 5 steps counter-clockwise.

---

## 💻 Code Reference

Source file: [`stepper-bidirectional-with-button.ino`](file:///c:/Users/sharm/Documents/arduino/stepper-bidirectional-with-button/stepper-bidirectional-with-button.ino)

```cpp
#include <Stepper.h>

const int stepsPerRevolution = 2048; // 28BYJ-48 64:1 geared reduction
Stepper myStepper(stepsPerRevolution, 8, 10, 9, 11);
const int motorSpeed = 5; // RPM
bool isClockwise = true;
const int switchPin = A2;
int btnSwitchVal;

void setup() {
  pinMode(switchPin, INPUT);
  myStepper.setSpeed(motorSpeed);
  Serial.begin(9600);
}

void loop() {
  btnSwitchVal = digitalRead(switchPin);
  Serial.print("Val ");
  Serial.print(btnSwitchVal);
  
  if (btnSwitchVal == 1) {
    isClockwise = !isClockwise;
  }
  
  Serial.print(" |  Direction ");
  Serial.println(isClockwise);
  
  if (isClockwise) {
    myStepper.step(motorSpeed);
  } else {
    myStepper.step(-motorSpeed);
  }
}
```

---

## 🚀 How to Run & Verify

1. **Assemble the Circuit**: Connect the ULN2003 driver, 28BYJ-48 motor, push button, and 10kΩ resistor to your Arduino as shown in the [Circuit Pin Connections](#-circuit-pin-connections) section.
2. **Connect to PC**: Plug the Arduino into your computer via USB.
3. **Open Arduino IDE**: Open [`stepper-bidirectional-with-button.ino`](file:///c:/Users/sharm/Documents/arduino/stepper-bidirectional-with-button/stepper-bidirectional-with-button.ino).
4. **Select Board & Port**: Go to **Tools** > **Board** (e.g., *Arduino Uno*) and select the corresponding **Port**.
5. **Upload**: Click the **Upload** button (or press `Ctrl + U`).
6. **Open Serial Monitor**: Press `Ctrl + Shift + M` and ensure the baud rate is set to **9600 baud**.
7. **Test Direction Switching**:
   - The motor starts rotating Clockwise (`Direction 1`).
   - Press and release the push button: the motor reverses direction to Counter-Clockwise (`Direction 0`).
   - Press again to toggle back to Clockwise.

---

## 💡 Troubleshooting & Tips

- **Motor vibrates / hums without rotating?**
  - Verify that the pins in `Stepper myStepper(...)` are passed in order `8, 10, 9, 11` (mapping IN1, IN3, IN2, IN4).
  - Check that the ULN2003 board power LEDs are illuminating in sequence.
- **Motor lacks torque or stutters?**
  - The 28BYJ-48 draws ~200–300mA. If powered solely via USB, ensure the USB port supplies sufficient current, or connect an external 5V power supply to the ULN2003 `+` and `-` terminals (with shared GND to the Arduino).
- **Button feels overly sensitive or rapidly alternates?**
  - Because `loop()` executes continuously while the button is held down, each iteration will toggle `isClockwise`. A quick press or adding edge-detection/debouncing ensures single-press toggling.
