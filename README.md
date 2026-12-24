# Embedded-System-Schematics
Proteus 8 simulation schematics for ESP32 embedded systems labs—covering LEDs, buzzers, LCDs, counters, relays, servos, stepper/brushless motors, and sensors. Includes required third-party libraries and MODELS folders (sourced from The Engineering Projects &amp; Electronics Tree). Re-verify .hex paths before running.


# Embedded-Schematics

A collection of **Proteus Design Suite** simulation schematics and **Arduino** firmware folders for embedded systems experiments, simulated using an **ESP32** module.

---

## What’s Included

Each project folder contains:

- **Proteus Simulation Files (`.pdsprj` / `.DSN`)** – Circuit schematics wired around an ESP32 module, complete with virtual instruments, power/ground nets, and component properties.
- **Arduino Code (`.ino` & optional `.hex`)** – Sketches used to drive the ESP32 logic in each lab, plus compiled binaries when linked directly to the Proteus *Program File* field.

### Included Folders
- **Motor Control & Relays:** `Brushless Motor`, `Relay Motion Buzzer`, `Servo Relay Motor`, `Stepper Relay Motion`
- **Displays & Motion:** `Motion LCD`
- **Sensors:** `Soil Moisture Sensor`, `Temperature Sensor`
- **Included Sensor Libraries:** `PIR Sensor Library for Proteus`, `Ultrasonic Sensor Library for Proteus`

---

## Required Libraries & Models

Aside from the `PIR Sensor Library for Proteus` and `Ultrasonic Sensor Library for Proteus` folders included above, other third-party Proteus libraries and model files are **not** bundled in this repository.

If Proteus reports missing components or models when opening a schematic, download the corresponding files from:

- **The Engineering Projects** – Microcontroller/board models and sensor simulation packages (e.g., soil moisture, relay, and peripheral modules).
- **Electronics Tree** – Additional Proteus component libraries, model files, and schematic assets.

---

## How to Run a Simulation

> **Important:** Always **re-run/re-compile your code in the Arduino IDE** and **double-check the `.hex` file destination path** before starting a Proteus simulation. Stale binaries or broken local paths will cause the ESP32 to fail to simulate or run outdated logic.

1. **Install Required Libraries/Models:**
   - Copy the files from `PIR Sensor Library for Proteus` and `Ultrasonic Sensor Library for Proteus` into your local Proteus `LIBRARY` (and `MODELS`, if applicable) directory.
   - Download any other missing component libraries/models from **The Engineering Projects** or **Electronics Tree**, place them in the same Proteus directories, and restart Proteus.
2. **Re-Compile & Verify the `.hex` Output in Arduino IDE:**
   - Open the folder’s `.ino` sketch in Arduino IDE.
   - Re-verify/export the compiled binary (**Sketch → Export Compiled Binary**).
   - Double-check the generated `.hex` file destination folder so you know the exact path.
3. **Link Firmware in Proteus:**
   - Open the `.pdsprj` file in Proteus.
   - Double-click the ESP32 module, confirm **Program File** points to the newly generated `.hex` destination, and update the path if it still references an old machine or folder.
4. **Simulate:**
   - Click **Play** to run the schematic and verify pin, serial, and actuator behavior.

---

## Notes
- Simulation behavior (especially timing, ADC scaling, Wi-Fi/BLE peripherals, and third-party sensor test pins) can differ from real silicon. Always verify pinouts, logic levels (3.3V ESP32), and power isolation before wiring physical hardware.
