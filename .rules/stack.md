<!-- profile: arduino-uno -->
<!-- coverage-gates: backend -->
# Stack profile: Arduino Uno

Supplies the commands the stack-blind rules leave to "your gates", for a repository whose artifact is one
Arduino sketch for the Uno: a single `.ino` at the repository root, the logic it calls in modules under
`src/`, and a core and libraries the project pins. Every gate below runs on a runner with no board
attached, which is the point of the split.

## Gates

A copy names the commands in its own `Makefile`; this profile fixes what each gate is, and that none of
them needs hardware.

```bash
make build          # regenerate the version header, then compile the sketch at the pin
make lint           # arduino-lint in specification mode
make format-check   # clang-format --dry-run --Werror over the sketch, src/ and tests/
make tree           # no build artefact or editor backup is tracked
make test           # the host tests
make coverage       # the host tests with gcov, floor from rules.json
```

1. **Build**, at a pin. `arduino-cli compile --profile <board> .` against the core and the libraries the
   project pins, installed into an empty data directory for that compile. One `sketch.yaml` profile is
   the only place the toolchain versions are written, and CI compiles at it and nothing newer: a copy
   that builds with whatever the runner happens to have is not running this gate. Where the sketch
   prints a version, it comes from a `VERSION` file through a generated header, and the check fails when
   the two disagree.
2. **Lint and format-check.** `arduino-lint` in specification mode over the sketch, and
   `clang-format --dry-run --Werror` over the sketch, `src/` and `tests/`. A lint waiver is a line with a
   reason in `.arduino-lint-waivers`; anything else fails. A generated file is left out of the format
   targets rather than formatted, because it is not edited by hand.
3. **Test with coverage.** The host suite over the modules under `src/`, built by the workstation
   toolchain, and gcov over those modules with the floor from `backend_coverage` in `rules.json`. That
   suite is this profile's backend gate; no frontend gate is declared, because a sketch has no front end.
4. **Audit the pins,** because a sketch has no lockfile. `arduino-cli lib list` and the compile at the pin
   show what is installed, and a bump is a diff in `sketch.yaml` reviewed like any other; host tooling
   pinned in `requirements.txt` is audited with `pip-audit -r requirements.txt`. A copy that keeps neither
   has nothing to audit and says so, rather than adding a scanner for an ecosystem it does not use.

Run every command CI runs before you push.

## Tests

- `loop()` reads pins, so the sketch itself is not testable on the host. Keep the logic it calls in
  modules under `src/` that include no Arduino header, and let the sketch be a thin layer over them.
- A test never needs a board, a serial port or a relay. Anything that would is not a host test.
- The suite covers `src/`. A test that reaches hardware, or that asserts a mock of it, proves nothing.

## What no workflow can run

Flashing, the wiring, the button pulse timings and the measurements on an analogue input are a bench
procedure: a document with a pass criterion per check, followed by a person. It is not a gate, and no
workflow on a runner with no board attached can be one.

- A change that alters what the board does is verified against that procedure before it is merged, and
  the pull request says who ran it and what they saw.
- A repository with no such document has an untested half: write it before claiming the change is done.
- A photograph or a trace taken at the bench is evidence for one observation, cited from the procedure,
  and is not a requirement.

## Sizes and layout

- Arduino builds one sketch per project, so the `.ino` is the entry point by definition: the `file_size`
  mark in `rules.json` applies to the modules under `src/`, and the sketch stays a thin layer calling
  them.
- A module that grows past the mark is split like any other source file; the sketch is not the place to
  put the logic back.

## Dependencies

- The core and every sketch library are pinned, and the compile installs exactly those.
- Host tooling is pinned in `requirements.txt`, installed by it, and never edited by hand.
- A library bump is its own pull request, with the compile output that proves the sketch still builds.
