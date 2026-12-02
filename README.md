# Sailing Regatta Timer - Automated Test Framework

- [Sailing Regatta Timer - Automated Test Framework](#sailing-regatta-timer---automated-test-framework)
  - [Key Features](#key-features)
  - [Code layout](#code-layout)
  - [Building](#building)
  - [Measuring 12v](#measuring-12v)
  - [Documentation](#documentation)
  - [Flow Diagram](#flow-diagram)
  - [Board and Wiring](#board-and-wiring)
    - [Schematic](#schematic)
    - [PCB](#pcb)

## Key Features

- automated routine that exercises sailing regatta timer while monitoring buzzer activation (horn voltage)
- test board connected to computer that monitors serial port
- measures and logs horn voltage

## Code layout

`rt-testFW.ino` is the Arduino layer: pins, `millis()`, `analogRead`, the TM1637
display and the serial port. Everything that is arithmetic or formatting lives
under `src/`, in files that include no Arduino header and therefore build on a
workstation with `make host`:

- `src/divider.cpp` — the 12 V divider: ADC sample to volts at the input.
- `src/mmss.cpp` — the MM:SS value and colon bit the display is given.
- `src/junit.cpp` — the JUnit XML records the serial log carries.
- `src/cycle.cpp` — the four-step cycle: durations, output pins, sequence
  identifiers and the five-second waits.

`make test` builds and runs the host tests under `tests/`, and `make coverage`
enforces the coverage floor the stack profile names over `src/`. Neither needs a
board.

## Building

The toolchain is pinned in `sketch.yaml`. `arduino-cli compile --profile uno .`
installs exactly those versions into an empty arduino-cli data directory and
then builds the sketch, with no board attached; CI runs the same command on
every pull request into `develop` and on `master`.

## Measuring 12v

```text
V_out = V_in × (R2 / (R1 + R2))

R1 = 10kΩ
R2 = 5k1
```

Ratio: 2:1 (divides voltage by 3)
Output at 12V input: 4V

## Documentation

The detail lives in [`docs/`](docs/README.md): the live
[requirements](docs/product-requirements.md), the
[bench procedure](docs/bench-procedure.md) no workflow can run, the
[walkthrough](docs/walkthrough.md) of the fixes so far, and the
[flashing references](docs/references.md).

## Flow Diagram

![Flow Diagram](images/flowChart.mermaid.png)

## Board and Wiring

### Schematic

![Schematic](images/schematic.png)

### PCB

![PCB](images/pcb.png)
