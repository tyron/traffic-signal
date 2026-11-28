# ESP8266 Traffic Signal

A simple traffic light controller for a NodeMCU (ESP8266) using three LEDs (Red, Yellow, Green) and a 5-pin push button to cycle through the colors.

## Parts Needed

- **1× ESP8266 board** (NodeMCU, configured in `platformio.ini`)
- **3× LEDs** (Red, Yellow, Green)
- **3× 220 Ω – 330 Ω resistors** (one per LED, to limit current on the 3.3 V GPIO pins)
- **1× 5-pin push button**
- Breadboard and jumper wires

## Understanding a 5-Pin Button

Most 5-pin push buttons have **3 switch pins** and **2 built-in LED pins**:

- **`C` (Common)** — common switch terminal
- **`NO` (Normally Open)** — connects to `C` only while pressed
- **`NC` (Normally Closed)** — disconnects from `C` when pressed (leave unconnected)
- **`+` and `-`** — optional internal LED inside the button (can be left unconnected)

*(If your 5-pin button is a tactile switch with 4 corner pins + 1 ground/shield pin, use any two pins that only close when pressed and wire them the same way as `C` and `NO`.)*

## Wiring Diagram

```text
                       NodeMCU (ESP8266)
                     +-------------------+
                     |                   |
  Red LED (+) -------|--[ 220Ω ]-- D1    |  (GPIO5)
  Yellow LED (+) ----|--[ 220Ω ]-- D2    |  (GPIO4)
  Green LED (+) -----|--[ 220Ω ]-- D5    |  (GPIO14)
                     |                   |
  Button (NO) -------|------------ D6    |  (GPIO12, INPUT_PULLUP)
                     |                   |
  Common Ground -----|----------- GND    |
   ├── Red LED (-)   |                   |
   ├── Yellow LED (-)|                   |
   ├── Green LED (-) |                   |
   └── Button (C)    |                   |
                     +-------------------+
```

> **Tip:** On a standard 5 mm LED, the **longer leg** is **`+` (anode)** and the **shorter leg** (next to the flat edge on the rim) is **`-` (cathode)**.

| Component | Pin / Leg | Connects To |
| :--- | :--- | :--- |
| **Red LED** | `+` (long leg) | `D1` via 220 Ω resistor |
| **Yellow LED** | `+` (long leg) | `D2` via 220 Ω resistor |
| **Green LED** | `+` (long leg) | `D5` via 220 Ω resistor |
| **All 3 LEDs** | `-` (short leg) | `GND` |
| **5-Pin Button** | `NO` (Normally Open) | `D6` |
| **5-Pin Button** | `C` (Common) | `GND` |
| **5-Pin Button** | `NC`, `+`, `-` | Not needed (leave unconnected) |

`D1`, `D2`, `D5`, and `D6` avoid the ESP8266 boot-strapping pins (`D3`, `D4`, `D8`), so the board will boot normally even if the button is held down.

## How the Code Works

The sketch in `src/main.cpp`:

- Configures `D6` with `INPUT_PULLUP`, so it reads `HIGH` when unpressed and `LOW` when pressed to `GND`.
- Uses a 50 ms `millis()` debounce filter so each press advances the state cleanly without skipping colors.
- Starts on **Red** and cycles **Red → Green → Yellow → Red** on each button press, while logging state changes over Serial at `115200` baud.

## Building and Uploading

1. Connect your NodeMCU ESP8266 via USB.
2. In VS Code with PlatformIO, click **PlatformIO: Upload**, or run:
   ```sh
   pio run -t upload
   ```
3. *(Optional)* Open the Serial Monitor at `115200` baud (`pio device monitor -b 115200`) to see state updates.
