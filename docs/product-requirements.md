# Product requirements

This is the live requirements record for the Regatta Timer test framework (`rt-testFW`). Each
requirement names the ticket that introduced or last changed it. It supersedes the original
specification document, which is folded in here and removed (SCRUM-450); where that document
disagreed with the hardware or the sketch, the current behaviour below is the requirement and the
disagreement is named.

## Purpose

The framework proves that a Sailing Regatta Timer behaves through a complete event. It pulses the
timer's four buttons in order — 1, 2, 3 and 5 minutes —, shows each countdown, measures the horn
voltage on A0 and writes JUnit XML to the serial port for a host to read. It is a tester, not the
product: it observes the timer and never drives the horn. One press of the test-initiator button
starts the whole cycle, and only one cycle runs at a time (SCRUM-450).

What it proves, one line each:

- the timer accepts a 400 ms active-low pulse on each of the four button inputs, on the pins the
  KiCad board wires to them;
- each test runs for its full duration and the display counts it down in MM:SS;
- each horn event's start, duration and peak voltage is measured at the divider and recorded in the
  stream;
- the sequence, waits included, is deterministic and does not block on anything.

## Hardware

| Signal | Uno pin | Where the connection is recorded |
| --- | --- | --- |
| Test-initiator button | D6 | `TestStart-Peach1` switch, net `Net-(A1-D6)` in `rt-testFW.kicad_pcb` |
| 1 min output | D2 | `J1-1Min1` pad 2, net `Net-(A1-D2)` in `rt-testFW.kicad_pcb` |
| 2 min output | D7 | `J2-2Min1` pad 2, net `Net-(A1-D7)` in `rt-testFW.kicad_pcb` |
| 3 min output | D8 | `J3-3Min1` pad 2, net `Net-(A1-D8)` in `rt-testFW.kicad_pcb` |
| 5 min output | D12 | `J4-5Min1` pad 2, net `Net-(A1-D12)` in `rt-testFW.kicad_pcb` |
| Display CLK | D3 | `J5-CLK-DIO1` pad 1, net `Net-(A1-D3)` in `rt-testFW.kicad_pcb` |
| Display DIO | D5 | `J5-CLK-DIO1` pad 2, net `Net-(A1-D5)` in `rt-testFW.kicad_pcb` |
| Display supply | +5V, GND | `J5-TM1367+5-GND1` pads 1 and 2 in `rt-testFW.kicad_pcb` |
| Horn voltage tap | A0 | annotated board photo, `docs/assets/circuitBoardProto.jpg`; A0 is unconnected on the KiCad PCB |
| Horn input | divider | R1 = 10k, R2 = 5.1k on the protoshield, photo and bench observations above |
| Indicator LED | D4 | `R1` = 1k and `LED1`, net `Net-(A1-D4)`; not driven by the sketch |

- The timer's buttons are active LOW with its internal pull-ups. The tester holds each output HIGH
  and pulses it LOW for 400 ms (`kButtonPulseMs`), then returns it HIGH; the outputs are set HIGH
  before they become outputs in `setup()` (walkthrough, 2026-03-25).
- The test-initiator input is `INPUT_PULLUP` and edge-triggered on HIGH to LOW, with a 50 ms
  debounce (`DEBOUNCE_DELAY_MS`); it also waits for a release after reset, so a stuck button cannot
  start a cycle (SCRUM-450).
- The display is a TM1637 at maximum brightness (`0x0f`), showing MM:SS with segment bit
  `0b01000000` as the colon.
- The KiCad board's LED on D4 is wired but unused. It is recorded here so the pin map is complete,
  not because the framework needs it (SCRUM-450).

## Voltage measurement

- Divider: R1 = 10k from the measured node to the tap, R2 = 5.1k from the tap to ground. A 12 V horn
  therefore presents 4 V to A0, inside the ADC's 0–5 V range.
- Conversion, in `src/divider.cpp`: `Vout = raw × 5.0 / 1024` and `Vin = Vout × 3.0`. One ADC count
  is 4.88 mV at the tap and 14.6 mV at the input; a 12 V input reads about raw 819.
- The sketch uses the 3.0 multiplier the original specification named. With 10k and 5.1k the exact
  ratio is 15.1 / 5.1 = 2.96, so the reported input voltage is 1.3% high. The bench checks in
  `docs/bench-procedure.md` compare raw counts, and this is not changed by documentation (SCRUM-450).
- Event threshold: `VOLTAGE_LOG_THRESHOLD` = 1.0 V at the input. The original specification said 2 V
  in its purpose paragraph and 1 V in its state table; the sketch uses 1 V and 1 V is the
  requirement (SCRUM-450).
- An event opens on the first sample above the threshold and closes after 50 ms with no sample above
  it (`VOLTAGE_HOLD_DURATION_MS`), which bridges the gaps in a PWM-driven horn. Events measured
  shorter than 10 ms are dropped (`MIN_VOLTAGE_DURATION_MS`).
- Peak is the highest input voltage seen during the event. Duration is the time from the first
  sample above the threshold to the last one, not including the hold.
- `VoltageStart` is written once at the rising edge; `VoltageEnd` is written when the event closes.
  `elapsedSec` is the running test's whole seconds and resets at each test start, so an event during
  a wait carries the last test's final value.

## Serial contract

- Serial runs at 115200 baud, 8N1: `BAUD_RATE` is 115200. The original specification's 9600 is
  superseded (SCRUM-450); the 2026-03-25 note and the sketch already agreed on 115200.
- One record per line. Lines that are XML begin with `<`; the ready banner and the raw debug lines
  do not, so a consumer reads only the lines whose first character is `<`.
- A cycle is wrapped in `<testsuite name="RegattaTimerAutomatedTest">` and `</testsuite>`. Each
  cycle opens its own suite, so a board reset mid-cycle leaves the previous suite unclosed and a
  consumer must treat that as an interrupted run.
- The records, as written by `src/junit.cpp`:

| Record | Example | Fields |
| --- | --- | --- |
| Cycle start | `<testcase classname="AutoCycleStart" iterations="100" type="CycleStart"/>` | `iterations` is `kCycleRepeat` |
| Test start | `<testcase classname="TestStart" testsequence="1" iteration="1" elapsed="0" type="Start" duration="60"/>` | sequence 1, 2, 3 or 5; iteration 1–100; duration in seconds |
| Test end | `<testcase classname="TestEnd" testsequence="1" iteration="1" elapsed="60" type="End"/>` | elapsed whole seconds |
| Sequence complete | `<testcase classname="SequenceComplete" iteration="1"/>` | the iteration that finished; written after its last 5 s wait |
| Cycle end | `<testcase classname="AutoCycleEnd" type="CycleEnd"/>` | last record before the suite closes |
| Voltage start | `<testcase classname="VoltageMonitor" elapsedSec="12" type="VoltageStart"/>` | elapsed seconds in the current test |
| Voltage end | `<testcase classname="VoltageMonitor" elapsedSec="12" durationMs="250" peakVoltage="9.03" type="VoltageEnd"/>` | duration in ms, peak in volts to two decimals |

- The longest record is a TestStart line of about 105 characters; `kJunitLineMax` is 128 and a
  writer returns a negative value rather than truncating.
- Plain text also appears on the stream: `Regatta Timer Test Framework Ready v0.1.2` once after setup,
  `--- Raw Debug ON ---` and `--- Raw Debug OFF ---`, and `A0 Raw: <n>` every 250 ms while raw debug
  is on.
- The banner's version is not written in the sketch: it comes from `VERSION` through the generated
  `src/version.h`, so a release edits `VERSION` and nothing else (SCRUM-451). The header is gitignored;
  `make build` regenerates it and CI's `make version-check` fails when `VERSION` is not semver, when a
  header left in the tree disagrees with it, or when the generator stops being reproducible.

## Cycle timing

| Step | Sequence | Output pin | Test duration |
| --- | --- | --- | --- |
| 1 | 1 | D2 | 60 s |
| 2 | 2 | D7 | 120 s |
| 3 | 3 | D8 | 180 s |
| 4 | 5 | D12 | 300 s |

- A press pulses the step's output LOW for 400 ms (`kButtonPulseMs`), then returns it HIGH.
- A test begins with `TestStart`, ticks once a second, shows the remaining seconds as MM:SS
  (`src/mmss.cpp`), and ends when the elapsed whole seconds reach the duration: `TestEnd`, then a
  5 s wait (`kWaitBetweenTestsMs`).
- There is a wait after every test, including the last. After that wait the next iteration's 1 min
  test starts immediately, and `SequenceComplete` names the iteration that finished.
- One iteration is 660 s of tests plus 4 × 5 s of waits = 680 s (11 min 20 s). `kCycleRepeat` is
  100, so a full run is 68,000 s, about 18 h 53 min 20 s. The original specification's "default of
  10" is superseded (SCRUM-450).
- The cycle cannot be interrupted: the initiator is ignored while `cycle.running`. Sending `s` on
  the serial port starts the same cycle when idle; sending `d` toggles raw A0 printing.

## Non-blocking design

- No `delay()` anywhere: every wait is a `millis()` comparison, and the 400 ms button pulse is a
  state variable closed by `handleButtonPulse()`. The 50 ms voltage hold is a timer too. A blocking
  call would drop voltage samples and merge horn edges.
- `src/cycle.cpp` owns the state machine and is handed `millis()` values; `pollCycle()` returns at
  most one event per call, and a completed sequence waits one poll before the next test starts so
  each record is written on its own.
- Anything added to the loop must keep this property. A bench run that misses horn edges on a
  revision that did not touch the divider is the symptom to look for (SCRUM-450).

## Retired and deferred

- **`rt_data_validation.py` is retired (SCRUM-450).** The 2026-03-25 note says it was improved, but
  no copy exists in the tree or anywhere in the repository's history (`git log --all`), so there is
  nothing to restore. The JUnit stream above is the validation contract: a consumer parses the
  lines that begin with `<`. If a validation script comes back, it lives in this repository and is
  gated.
- **9600 baud, the 2 V threshold and "a default of 10" repeats are superseded (SCRUM-450).** The
  values in this file are the requirement.
- **The flash and the bench checks need hardware.** A person with the board follows
  `docs/bench-procedure.md`; no workflow can run it (SCRUM-450).
- **The checked-in images' weight** is decided and recorded under `.rules/local/` by SCRUM-447,
  which owns the disposition of each large asset. No history rewrite happens in this ticket.
