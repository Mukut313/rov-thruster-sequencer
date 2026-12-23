# 4-Thruster Vehicle Sequencer

Switch-triggered autonomous thrust sequence for a vehicle with two horizontal and two vertical thrusters.

**Category:** Robotics · **Board:** Arduino Uno

## Overview

Runs a timed, non-blocking sequence on four bidirectional ESCs (for example an underwater ROV): pause, vertical thrust, horizontal thrust, pause, and vertical thrust again. A switch starts and aborts the mission; an LED blinks while the thrusters are idle.

## Features

- Non-blocking timing with `millis()`
- One-shot mission with switch re-arm
- Status LED blinking during stop phases

## Components

| Qty | Component |
|----:|-----------|
| 1 | Arduino Uno |
| 4 | Thrusters with bidirectional ESCs |
| 1 | Toggle switch and 10 kΩ pull-down resistor |
| 1 | Battery with power distribution and fuse |

## Circuit

![Thruster sequencer wiring](docs/circuit.svg)

| Module | Module pin | Arduino Uno pin |
|---|---|---|
| Horizontal ESCs | ESC 1 signal | D5 |
| Horizontal ESCs | ESC 2 signal | D10 |
| Horizontal ESCs | Signal GND | GND |
| Vertical ESCs | ESC 3 signal | D9 |
| Vertical ESCs | ESC 4 signal | D11 |
| Vertical ESCs | Signal GND | GND |
| Start switch | Switch output | D3 |
| Start switch | Switch input | 5V |

> **Power:** ESCs take power directly from the battery; common GND with the Arduino.

## Software setup

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. Select **Tools → Board → Arduino Uno** (a Nano works with the same pin numbers).

### Libraries

- Servo (built in)

## Configuration

Phase durations are set by `verticalInterval`, `horizontalInterval` and `stopInterval`. Pulses of 1500 µs stop a thruster; 1250/1750 µs drive a counter-rotating pair.

## Build and upload

1. Clone or download this repository.
2. Open `thruster_sequencer/thruster_sequencer.ino` in the Arduino IDE.
3. Install the libraries listed above with **Library Manager**.
4. Remove the propellers for the first test.
5. Select the board and port, then click **Upload**.

## Usage

Switch off, power the system and let the ESCs initialise, then switch on to run the sequence once. Switch off and on again to repeat.

## How it works

A state counter (1–8) advances when the current phase’s interval expires.

## Repository layout

```
rov-thruster-sequencer/
├── docs/
│   └── circuit.svg
├── thruster_sequencer/
│   └── thruster_sequencer.ino
├── .gitignore
└── README.md
```

## Known limitations

- The "inverted vertical thrust" phase currently sends the same pulses as the normal one; swap 1250 and 1750 in `invertedVerticalThrust()` to reverse it.
- No depth or orientation feedback.

## Safety

Spinning propellers cause cuts. Bench-test without propellers and seal all electronics before putting anything in water.

## Author

[Mukut313](https://github.com/Mukut313)
