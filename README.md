# stringToSevenSegmentDisplay Arduino Library

## Overview

![6-Digit 7-Segment Display with Arduino and 74HC595 Shift Registers](hardware/6x7-segment-display/image.jpg)

This Arduino library allows you to easily drive a 7-segment display (with decimal point support) using shift registers (like 74HC595). It converts strings (letters, numbers, symbols) into segment codes and sends them to the display. Theoretically supports unlimited digits by adding more shift registers and display modules—no hard limit in the code.

**Key features:**
- Handles alphanumeric characters, punctuation, and special symbols.
- Automatic handling of decimal points (e.g., "4.2" displays as expected).
- Optional string reversing for displays that fill from the opposite side.
- Completely flicker-free operation since no multiplexing is required.

## Python (Raspberry Pi)

A Python port for Raspberry Pi (using `RPi.GPIO`) is available as a separate repository: [pyStringToSevenSegmentDisplay](https://github.com/neoge/pyStringToSevenSegmentDisplay)

## Hardware Designs

| Design                          | OSHWLab (open & edit live)                                              | Gerber + JSONs |
|---------------------------------|-------------------------------------------------------------------------|----------------|
| **6x7 Segment Display** (main)  | [Open Project](https://oshwlab.com/neoge/6x7-segment-display-with-shiftregister) | [hardware/6x7-segment-display/](hardware/6x7-segment-display/) |
| **74HC595N Binary Display**     | [Open Project](https://oshwlab.com/neoge/74hc595n-binary-display)      | [hardware/74hc595n-binary-display/](hardware/74hc595n-binary-display/) |
| **DIP Switch Serial Shift**     | [Open Project](https://oshwlab.com/neoge/dip-switch-serial-shift)      | [hardware/dip-switch-serial-shift/](hardware/dip-switch-serial-shift/) |

## Usage

### Basic Example

```cpp
#include <stringToSevenSegmentDisplay.h>

// Define pins
int latchPin = 8;
int clockPin = 12;
int dataPin = 11;

stringToSevenSegmentDisplay display(latchPin, clockPin, dataPin);

void setup() {
  // Your setup code
}

void loop() {
  display.stringToSegments("HELLO");  // Display "HELLO"
  delay(1000);
}
```

- `stringToSegments(inputString, autoLatch = true)`: Converts and sends the string to the display. Set `autoLatch` to `false` if you need manual latching.

Supported characters: 0-9, A-Z (case-insensitive), and symbols like ., -, _, ", ', [, ], /, \, <, >, ^, :, ;, |, !, ?.

Unknown characters default to underscore (_).

## Configuring REVERSE_STRINGS

This option reverses the string order for displays that shift data from the opposite end (e.g., left-to-right vs. right-to-left).

Default is `0` (disabled). When enabled:
- Strings are reversed before processing.
- Decimal point handling adjusts accordingly (e.g., ".2.4" vs "4.2.").

This is a compile-time option, so the compiler optimizes away unused code, saving space on small microcontrollers.

To enable it, create or edit `platform.local.txt` in your Arduino platform hardware folder (e.g. inside `.arduino15/packages/arduino/hardware/avr/<version>/`) and add:

```
compiler.cpp.extra_flags=-DREVERSE_STRINGS=1
```

This passes the flag to all `.cpp` files during compilation. Remove the line to disable it. Recompile after changing.

**Note:** A `#define` in your sketch does not work because the Arduino build system compiles the library as a separate unit.

## Example Sketches

Two example sketches are included in the `examples/` folder:

**`7_segment_test/`** — A comprehensive demo for a 6-digit display. Cycles through:
- Scrolling "HELLO WORLD" character by character
- All digits 0–9 and letters A–Z
- Decimal numbers, π, and a temperature value
- A clock simulation with blinking colon separators
- Special characters and symbols
- Manual latch control (`autoLatch = false`)

**`serial_to_7_segment/`** — Reads characters from the serial port (9600 baud) and displays them live on the display. Useful for testing individual characters and as a starting point for serial-driven projects.

## Hardware Notes

- Connect your 7-segment display to shift registers.
- Common setup: Multiple 74HC595 chained for multi-digit displays.
- The library shifts out one byte per digit (MSBFIRST).
- Add as many shift registers as needed for more digits.

## Background

This library started as one of my first Arduino projects and I also designed a matching PCB. The project sat untouched but in use by me for several years. I always wanted to release it as open source at some point, but simply had more important things to do. Now the time has finally come. After some minimal cleanup and polishing, I think it's in good enough shape to be useful to others.

## License

- **Software** (library & examples): MIT License — see [LICENSE](LICENSE)
- **Hardware designs** (`hardware/`): [CERN Open Hardware Licence Version 2 - Permissive (CERN-OHL-P v2)](https://ohwr.org/cern_ohl_p_v2.txt)
