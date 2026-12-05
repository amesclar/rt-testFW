# Bench procedure

What no workflow can run: flashing the board, the relay and SUT wiring, the button-pulse timings and
the 12 V divider measurements. A change that alters observable behaviour on the target is verified
against this document by a person with the hardware. No CI runner has an Uno attached, and the four
gates in `.rules/stack.md` say nothing about any of this.

## Equipment

- An Arduino Uno with the test shield: four 2-pin leads to the timer's 1, 2, 3 and 5 minute buttons,
  a TM1637 display, the test-initiator button, and the divider with the A0 tap. The annotated board
  photo is `docs/assets/circuitBoardProto.jpg`.
- The Sailing Regatta Timer (the SUT) with its 12 V supply and horn.
- A 5 V source (the Uno's own 5V pin is enough) and a 9 V battery for the two stimulus checks.
- A digital multimeter.
- A USB cable and a serial terminal at 115200 baud, 8N1.
- On Linux, membership of the `dialout` group; `docs/references.md` has the commands.

## Safety and wiring

- Tester GND and SUT GND must be connected, or the pulses have no reference (walkthrough,
  2026-03-25).
- The timer's buttons are active LOW with internal pull-ups: one side of each button goes to its pin
  and the other to GND. The tester's outputs idle HIGH and pulse LOW.
- The divider accepts the horn line, up to 12 V, and presents a third of it to A0. Never put 12 V on
  A0 directly; 4 V is the most it should see, and more than 5 V damages the pin.
- Disconnect the horn from the divider before the 5 V stimulus check, and reconnect it before a
  timed run.

## Flash the sketch

```bash
make build
arduino-cli upload --profile uno -p /dev/ttyACM0 .
```

`make build` regenerates `src/version.h` from `VERSION` and compiles at the profile `sketch.yaml`
pins; `arduino-cli upload` does not compile, so it uploads what that build produced. On a board that
enumerates as something other than `/dev/ttyACM0`, use the port it reports.

## Read a run

Open the serial port at 115200 baud. After reset the sketch prints
`Regatta Timer Test Framework Ready v0.1.2` and shows `00:00`. Press the test-initiator button (D6), or send
`s`, to start a cycle; send `d` to toggle `A0 Raw: <n>` every 250 ms. The XML records are the lines
that begin with `<`; the ready banner and the raw lines are not XML.

## Pass criteria

### Power-on

- The display shows `00:00`, the horn is silent, and the ready line appears once.
- The ready line carries the version in `VERSION` (`v0.1.2` today) - the same string CI's version
  check accepted. A banner with a different number is a stale `src/version.h`; run `make build`.
- No `TestStart` record appears until the initiator is pressed or `s` is sent.

### Divider check: 5 V stimulus

1. Disconnect the horn. Jumper the Uno's 5V pin to the divider input, the top of R1. This is the
   "Golden Proof" the 2026-03-28 note records.
2. Send `d` and read `A0 Raw`.
3. Send `d` again to stop the raw output.

Pass: the raw count settles between 335 and 350. The conversion predicts 341 and the recorded run
read 344. A raw count of 0 means the tap or the divider is open; a count near 1023 means the tap is
shorted to 5 V.

### Divider check: 9 V stimulus

1. Connect the 9 V battery to the "Horn Volts In" male pins, positive to pin 4 and negative to
   pin 3 (`debug/scrum-73/scrum-73.md`, step 2).
2. Send `d` and read `A0 Raw`.
3. Expect one `VoltageStart` record while the raw output runs.

Pass: the raw count settles between 600 and 630, and a `VoltageStart` appears. The conversion
predicts 614; the recorded run read 617–620 at 8.5 V measured across the connector. A missing
`VoltageStart` with a good raw count is a software regression, not a wiring problem.

### Horn event, each test

Run one test from the initiator and watch the stream.

- `VoltageStart` appears inside the test window, at the moment the horn starts.
- `VoltageEnd` appears when the horn stops. Pass: `durationMs` is within 100 ms of the horn duration
  the SUT is specified to produce, and `peakVoltage` is within 5% of the measured SUT supply voltage
  (the record reports the input side of the divider, not the tap voltage).
- No `VoltageEnd` is written for a burst shorter than 10 ms, and a PWM-driven horn produces one
  event, not one per carrier gap.

The 2026-03-28 observation: with a working divider and a 9 V stimulus, the monitoring is proven. The
absence of horn events during a normal run was traced to the SUT's relay, whose COM was shorted to
ground; a missing `VoltageEnd` after the 5 V and 9 V checks pass is an SUT fault, not a framework
failure. `debug/scrum-73/scrum-73.JPG` is the board at the time of that observation.

### Each sequence: 1, 2, 3 and 5 minutes

For each of the four steps:

- `TestStart` carries the matching `testsequence` (1, 2, 3, 5) and `duration` (60, 120, 180, 300).
- The SUT starts exactly one sequence, and the tester's output pulses LOW for 400 ms at the start.
  One reaction, not two; a second reaction means the pulse was too long or was repeated.
- The display starts at the test's MM:SS and loses one second per second: 01:00, 00:59, … for the
  1 minute test, and the same shape for 02:00, 03:00 and 05:00. No skipped or repeated second.
- `TestEnd` follows with `elapsed` equal to the duration, within one second.
- The next `TestStart` is 5 s after `TestEnd`, within 100 ms.
- No `VoltageStart` appears outside the test window.

### One full iteration

- Four sequences and four waits, in order, then `SequenceComplete` with the finished iteration.
- The time from the first `TestStart` to `SequenceComplete` is 680 s, within 2 s.
- `AutoCycleEnd` follows, the display returns to `00:00`, and the suite closes with `</testsuite>`.
- The next press starts a new cycle; a press during a cycle does nothing.

## Record the result

Write down the date, the board, the SUT supply voltage, the raw counts from both stimulus checks and
the serial log of the run, and attach them to the ticket. A failed check that names a framework bug
gets its own ticket with that log; a failed check that names the SUT gets recorded here as an SUT
fault with the same evidence.
