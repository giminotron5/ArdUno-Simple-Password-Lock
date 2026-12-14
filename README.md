# Arduino Password Door Lock

A simple **Arduino Uno password door lock** project built with a 4x4 keypad, a 16x2 LCD, LEDs, a buzzer, and a relay module. Enter the configured PIN on the keypad to unlock a door or another low-voltage mechanism for a limited time.

This beginner-friendly Arduino security system is developed with **PlatformIO** and the Arduino framework. It can also be adapted for other relay-controlled projects.

> **Important:** This is an educational electronics project, not a certified security product. The example PIN is stored in the source code and is not suitable for protecting a real home or valuable property. Use appropriate electrical isolation and safety precautions when connecting a relay or lock.

## Features

- PIN entry using a 4x4 matrix keypad
- A 16x2 LCD displays prompts and status messages
- Entered digits are masked on the display
- The relay unlocks for 5 seconds after the correct PIN
- Automatic relocking after the unlock period
- Red LED and a long buzzer alert for an incorrect PIN
- Short beep feedback for each key press
- Clears incomplete input after 5 seconds of inactivity
- Press **A** to clear the current PIN entry

## Hardware

- Arduino Uno
- 4x4 matrix keypad
- 16x2 character LCD (compatible with the Arduino `LiquidCrystal` library)
- Relay module compatible with the lock or mechanism being controlled
- Active buzzer
- Green LED and red LED
- Current-limiting resistors for the LEDs
- Jumper wires and a suitable power supply

## Wiring

Connect the components to the Arduino Uno using this pin assignment:

| Component | Signal | Arduino Uno pin |
|---|---|---|
| LCD | RS | A0 |
| LCD | E | A1 |
| LCD | D4 | A2 |
| LCD | D5 | A3 |
| LCD | D6 | A4 |
| LCD | D7 | A5 |
| LCD | RW | GND |
| Keypad | Rows 1-4 | D5, D4, D3, D2 |
| Keypad | Columns 1-4 | D9, D8, D7, D6 |
| Buzzer | Signal | D10 |
| Green LED | Anode (through resistor) | D11 |
| Red LED | Anode (through resistor) | D12 |
| Relay module | Control input | D13 |

Connect component grounds to Arduino GND. Connect the LCD power and contrast pins according to the display module's datasheet. Relay module input polarity may differ; adjust `RELAY_ACTIVE_HIGH` in the configuration section if needed.

> Do not connect a door lock or other high-current load directly to an Arduino pin. Use a properly rated relay module and an appropriate external power supply. Mains-voltage wiring can cause severe injury and should be handled by a qualified person.

## How it works

1. The LCD prompts for a password.
2. Numeric keypad input appears as asterisks.
3. After four digits, the sketch checks the entered PIN.
4. If it matches, the green LED turns on, a success beep sequence plays, and the relay activates for five seconds.
5. If it does not match, the red LED and buzzer indicate an error; the sketch then waits three seconds before accepting new input.
6. The door relocks automatically when the unlock time expires.

Pressing **A** clears the entire current entry. The other non-numeric keys are currently unused.

## Configure the password and timings

Open [`src/main.cpp`](src/main.cpp) and edit the settings near the top of the file:

```cpp
#define PASSWORD        "1234"
#define PASSWORD_LENGTH 4
#define RELAY_ACTIVE_HIGH true
#define UNLOCK_TIME_MS 5000UL
#define WRONG_PASSWORD_TIME_MS 3000UL
#define INPUT_TIMEOUT_MS 5000UL
```

Change `PASSWORD` to your own numeric PIN and keep `PASSWORD_LENGTH` equal to the number of characters in it. The current keypad logic accepts numeric digits only. Adjust `RELAY_ACTIVE_HIGH` if your relay module is active-low.

## Build and upload with PlatformIO

The project is configured for the Arduino Uno in [`platformio.ini`](platformio.ini). PlatformIO installs the required libraries (`Keypad` and `LiquidCrystal`) when building.

1. Install [Visual Studio Code](https://code.visualstudio.com/) and the [PlatformIO IDE extension](https://platformio.org/install/ide?install=vscode), or install PlatformIO Core.
2. Clone this repository and open its folder in VS Code:

   ```sh
   git clone https://github.com/giminotron5/ArdUno-Simple-Password-Lock.git
   cd ArdUno-Simple-Password-Lock
   ```

3. Connect the Arduino Uno over USB.
4. Build the firmware:

   ```sh
   pio run
   ```

5. Upload it to the board:

   ```sh
   pio run --target upload
   ```

If PlatformIO cannot identify the serial port, specify it in `platformio.ini` with `upload_port` or pass the appropriate upload-port option for your setup.

## Project structure

```text
|-- platformio.ini   # Board, framework, and library configuration
|-- src/
|   `-- main.cpp     # Arduino password-lock firmware
`-- product/         # Packaged Arduino sketch
```

## Contributing

Suggestions, bug reports, and pull requests are welcome. When proposing hardware or pin changes, please update the wiring table and firmware configuration together.
