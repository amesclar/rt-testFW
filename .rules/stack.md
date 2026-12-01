<!-- profile: arduino-uno -->
# Stack profile: arduino-uno

One Arduino Uno sketch (`rt-testFW.ino`) that pulses the four timer buttons, measures the 12 V divider on
A0 and emits JUnit XML on serial, plus the KiCad project that documents the board it runs on. The stack
is C++ for AVR, compiled by `arduino-cli`.

The AI rules upstream ships python-fastapi, node-react, python-react and generic; none of them describes
an embedded sketch, so this profile is hand-written here, starting from `profiles/generic.md` and filling
in the commands that gate actually has. It is proposed upstream separately, and replaced by the upstream
copy once that lands.

## Gates

Run from the repository root:

1. **Build** the sketch for the board: `arduino-cli compile --profile uno .` with arduino-cli 1.6.0. The
   profile in `sketch.yaml` is the only place the versions are written - arduino:avr 1.8.8 and TM1637
   1.2.0 - and the compile installs exactly those into an empty data directory. No board is attached
   and none is needed.
2. **Lint and format-check**, once the lint gate lands: `arduino-lint --compliance strict` over the
   sketch and `clang-format --dry-run --Werror rt-testFW.ino`.
3. **Test with coverage**: `make test` builds and runs the host tests under `tests/`, and
   `make coverage` builds them with gcov and fails below the `backend_coverage` floor in `rules.json`.
   The `tests` workflow runs both on every pull request into `develop` and `master`. It covers the
   modules under `src/`, not the sketch's hardware calls.
4. **Audit** what is pinned: `arduino-cli lib list` against the committed pin, and `pip-audit` for the
   host tooling.

Gates 1 and 3 run today. A change that adds a gate names the exact command it adds, here, in the same
pull request.

## What no workflow can run

Flashing the board, the relay and SUT wiring, the button-pulse timings and the 12 V divider measurements
are a bench procedure: `docs/bench-procedure.md`. A change that alters observable behaviour on the target
is verified against that document by a person with the hardware. No CI runner has an Uno attached.

## Tests

- Host tests live beside the extracted logic under `tests/`, and run with the system Python and pytest.
- A test never needs an Uno, a serial port or a relay: the hardware-facing code stays a thin layer over
  logic the host can call directly.
- Anything only the board can show belongs in `docs/bench-procedure.md`, never in a test that pretends.

## Dependencies

- The AVR core and every sketch library are pinned, and CI compiles at that pin and nothing newer.
- Host tooling is pinned in `requirements.txt`, installed by it, and never edited by hand.
- The audit covers the pinned core, the sketch libraries and the host tooling.
