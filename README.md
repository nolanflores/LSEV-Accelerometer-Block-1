# Accelerometer Data Code (Section 3.4)

Arduino Uno R3 + ShillehTek ADXL345. Reads acceleration at 100 Hz, filters it,
computes pitch and roll, and sends a 12-byte packet at 20 Hz over USB serial.

## Layout

    accel_tilt.ino        main loop and validity checker
    include/              headers
        config.h          range, rates, alpha, limits
        accel_driver.h    I2C register access, counts to g
        filter.h          5 Hz low-pass filter
        tilt.h            roll and pitch
        publisher.h       packet formatting and serial output
    src/                  implementations (accel_driver, filter, tilt, publisher)
    Makefile              build / upload / monitor through arduino-cli
    sketch.yaml           default board for arduino-cli
    .vscode/tasks.json    the same targets as VS Code tasks

This folder is an Arduino sketch, so its name must stay `accel_tilt` to match
`accel_tilt.ino`. arduino-cli compiles `src/` recursively; the Makefile adds
`include/` to the compiler search path.

## Wiring (ShillehTek manual, Arduino)

| ADXL345 | Uno |
|---|---|
| 5V | 5V |
| GND | GND |
| SDA | A4 |
| SCL | A5 |
| CS | 3.3V |

## Setup (once)

1. Install arduino-cli: https://arduino.github.io/arduino-cli/latest/installation/
2. Install GNU make (Linux and macOS have it; on Windows use MSYS2, Git Bash with make, or Chocolatey).
3. `make core`

## Build and run

    make ports                      # find the serial port
    make                            # compile
    make upload PORT=/dev/ttyACM0   # compile and upload
    make monitor PORT=/dev/ttyACM0  # 115200 baud

Without make, run the arduino-cli commands shown in the Makefile directly.
On Linux you may need to add your user to the `dialout` group.
Keep the project path free of spaces, or the include flag in the Makefile will need quoting.

## Serial modes

Power-up is text mode. Type `B` in the monitor for binary packets, `T` to go back.
Text mode prints `ms,seq,pitch_deg,roll_deg,valid` at 20 Hz and `SAMPLES_10S,<n>` every 10 s.
