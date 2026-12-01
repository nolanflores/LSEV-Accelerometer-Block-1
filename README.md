# Accelerometer Data Code (Section 3.4)

Arduino Uno R3 + ShillehTek ADXL345. Reads acceleration at 100 Hz, filters it,
computes pitch and roll, and sends a 12-byte packet at 20 Hz over USB serial.

## Layout

    LSEV-Accelerometer-Block-1.ino  main loop and validity checker
    include/              headers
        config.h          range, rates, alpha, limits
        accel_driver.h    I2C register access, counts to g
        filter.h          5 Hz low-pass filter
        tilt.h            roll and pitch
        publisher.h       packet formatting and serial output
    src/                  implementations (accel_driver, filter, tilt, publisher)
    Makefile              build / upload / monitor through arduino-cli
    sketch.yaml           default board for arduino-cli

This repository is an Arduino sketch, so its folder name and main `.ino`
filename must match. Cloning this repository creates the
`LSEV-Accelerometer-Block-1` folder, which matches
`LSEV-Accelerometer-Block-1.ino`. arduino-cli compiles `src/` recursively; the
Makefile adds `include/` to the compiler search path.

## Wiring (ShillehTek manual, Arduino)

| ADXL345 | Uno |
| --- | --- |
| 5V | 5V |
| GND | GND |
| SDA | A4 |
| SCL | A5 |
| CS | 3.3V |

## Setup (once)

1. [Install arduino-cli](https://arduino.github.io/arduino-cli/latest/installation/)
2. Install GNU make (Linux and macOS have it; on Windows use MSYS2, Git Bash with make, or Chocolatey).
3. `make core`

## Build and run

    make ports                      # find the serial port
    make                            # compile in binary mode (the default)
    make binary                     # compile in binary mode
    make compile                    # compile in text mode
    make text PORT=<Your arduino serial port>    # compile and upload in text mode
    make upload PORT=<Your arduino serial port>   # compile and upload in binary mode
    make monitor PORT=<Your arduino serial port>  # 115200 baud

Without make, run the arduino-cli commands shown in the Makefile directly.
On Linux you may need to add your user to the `dialout` group.
Keep the project path free of spaces, or the include flag in the Makefile will need quoting.

## Serial modes

Select the serial output format with the `binary` (default) or `text` Makefile
target. The Makefile passes this selection to the compiler as
`PUBLISHER_BINARY_MODE`. The `compile` target builds text mode in `build/text/`;
the `text` target builds there and uploads it.
Binary mode outputs only 12-byte packets at 20 Hz; text mode prints sequence,
pitch, roll, and validity at 20 Hz, plus a completed sample count every
10 seconds. The format cannot be switched over serial while the firmware is
running.
