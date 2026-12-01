# Makefile - build, upload and monitor the accelerometer firmware with arduino-cli
#
#   make core                      install the Arduino AVR board package (once)
#   make ports                     list connected boards and serial ports
#   make                           compile (same as make build)
#   make upload PORT=/dev/ttyACM0  compile and upload
#   make monitor PORT=/dev/ttyACM0 serial monitor at 115200 baud
#   make clean                     remove the build folder
#
# PORT examples: COM3 (Windows), /dev/ttyACM0 (Linux), /dev/cu.usbmodem1101 (macOS)
#
# This folder is the sketch: its name must match accel_tilt.ino.
# Headers live in include/ and sources in src/. arduino-cli compiles src/ on its
# own; the include/ folder is added to the compiler search path below.

CLI    ?= arduino-cli
FQBN   ?= arduino:avr:uno
BUILD  ?= build
BAUD   ?= 115200
PORT   ?=

INCLUDE_DIR := $(CURDIR)/include
EXTRA_FLAGS := -I$(INCLUDE_DIR)

CLI_BUILD_FLAGS = --fqbn $(FQBN) --build-path $(BUILD) --warnings more \
	--build-property "compiler.cpp.extra_flags=$(EXTRA_FLAGS)" \
	--build-property "compiler.c.extra_flags=$(EXTRA_FLAGS)"

.PHONY: all build upload monitor ports core clean

all: build

build:
	$(CLI) compile $(CLI_BUILD_FLAGS) .

upload: build
	@test -n "$(PORT)" || { echo "Set PORT, for example: make upload PORT=/dev/ttyACM0"; exit 1; }
	$(CLI) upload --fqbn $(FQBN) -p $(PORT) --build-path $(BUILD) .

monitor:
	@test -n "$(PORT)" || { echo "Set PORT, for example: make monitor PORT=/dev/ttyACM0"; exit 1; }
	$(CLI) monitor -p $(PORT) -c baudrate=$(BAUD)

ports:
	$(CLI) board list

core:
	$(CLI) core update-index
	$(CLI) core install arduino:avr

clean:
	rm -rf $(BUILD)
