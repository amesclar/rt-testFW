# Sailing Regatta Timer — Automated Test Framework

A test board that drives a Sailing Regatta Timer through a complete event and records what it sees.
One press of its initiate button pulses the timer's 1, 2, 3 and 5 minute inputs in order, shows each
countdown on a TM1637 display, measures the horn voltage through a 3:1 divider on A0, and writes
JUnit XML to the serial port. A host reads that stream; this repository only produces it.

## What it proves

- the timer accepts a 400 ms active-low pulse on each of its four button inputs;
- every test runs for its whole duration, and the display counts it down in MM:SS;
- every horn burst is timed and its peak voltage recorded at the divider;
- the cycle is deterministic and non-blocking, so monitoring never loses an edge.

The requirements are the full record: [docs/product-requirements.md](docs/product-requirements.md).

## Wiring summary

| Uno pin | Connects to |
| --- | --- |
| D2, D7, D8, D12 | the timer's 1, 2, 3 and 5 minute button inputs |
| D3 / D5 | TM1637 CLK / DIO, with 5 V and GND |
| D6 | the test-initiator button, to GND |
| A0 | the divider tap: R1 = 10k to the horn line, R2 = 5.1k to GND |

The timer's buttons are active LOW and the tester idles HIGH. The pin-by-pin evidence is in the
requirements page; the board itself is the KiCad project.

## Build

The core and library versions are pinned once, in `sketch.yaml` (arduino:avr 1.8.8, TM1637 1.2.0).
arduino-cli 1.6.0 installs exactly those into an empty data directory and builds the sketch with no
board attached.

```bash
make build
```

`make build` writes `src/version.h` from `VERSION` and then compiles the sketch. `VERSION` is the only
place the version is written; the startup banner prints it, and CI fails when the two disagree.

## Flash

```bash
arduino-cli upload --profile uno -p /dev/ttyACM0 .
```

On Linux the port needs `dialout` membership; the commands are in
[docs/references.md](docs/references.md).

## Reading the stream

Open the port at 115200 baud, 8N1. Setup prints `Regatta Timer Test Framework Ready`; press the
initiator, or send `s`, to start a cycle, and `d` to toggle raw A0 samples. A cycle is wrapped in
`<testsuite name="RegattaTimerAutomatedTest">`, and the records are the lines that begin with `<`:

```xml
<testcase classname="TestStart" testsequence="1" iteration="1" elapsed="1" type="Start" duration="60"/>
```

Every record and field is in the
[serial contract](docs/product-requirements.md#serial-contract).

## A cycle

Four tests, five seconds apart, repeated 100 times: 680 s per iteration, about 18 h 53 min for a full
run. The state machine is `src/cycle.cpp`.

![Cycle state diagram](docs/assets/flowChart.mermaid.png)

## Gates

| Command | What it enforces |
| --- | --- |
| `make build` | regenerates `src/version.h` from `VERSION`, then builds at the pinned core and libraries |
| `make version-check` | `VERSION` is semver, the header agrees with it, the generator is reproducible |
| `make lint` | arduino-lint 1.3.0 in specification mode, every waiver named with a reason |
| `make format-check` | clang-format 23.1.5 over the sketch, `src/` and `tests/` |
| `make test`, `make coverage` | the host tests, and the 80% coverage floor over `src/` |
| `make tree` | no build artefact or KiCad backup is tracked |

CI runs them as `compile`, `lint`, `format`, `tree`, `tests` and the rules check on every pull request
into `develop` and on `master`, and CodeQL analyses the sketch and `src/` for code scanning, recorded in
[docs/security.md](docs/security.md). The stack profile names the same commands:
[.rules/stack.md](.rules/stack.md).

## Bench

Flashing, the 5 V and 9 V divider checks and the pass criteria for each sequence need the hardware:
[docs/bench-procedure.md](docs/bench-procedure.md).

## Board and wiring

![Test shield](docs/assets/circuitBoardProto.jpg)

![Schematic](docs/assets/schematic.png)

![PCB](docs/assets/pcb.png)

## Documentation

[docs/README.md](docs/README.md) indexes the requirements, the bench procedure, the walkthrough, the
references and the security record. How to contribute, the gates and the licence are in
[CONTRIBUTING.md](CONTRIBUTING.md); the repository is MIT-licensed.
