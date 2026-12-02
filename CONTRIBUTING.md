# Contributing

This repository is a hardware test bench and the firmware that runs it. It is MIT-licensed
(`LICENSE`), and the live record of what the framework must do is
[docs/product-requirements.md](docs/product-requirements.md). Everything below is what the
repository actually does; where a rule file and this page disagree, fix one of them in the same pull
request.

## Tickets and branches

- Every change has a Jira ticket in `SCRUM`. If it has none, create one before the branch.
- Branch from an up-to-date `develop`, named for the ticket: `feature/SCRUM-123-<description>` for a
  new capability and `fix/SCRUM-123-<description>` for a correction, which is the form
  `.rules/core/01-git.md` states. A patch cut straight from `master` uses the `fix/` form too.
- Never commit to `develop` or `master`; every change goes through a pull request into `develop`.
- Commits: `SCRUM-123: what changed`, with an optional body that says why.
- Pull requests: title `[SCRUM-123] what changed`, base `develop`.
- Merge only when every check is green, then delete the branch. Delete with `git branch -d` after
  `git merge-base --is-ancestor` confirms the merge, never with `-D`.

## Before you push

These are the eight checks a pull request reports; the `codeql` job and the `CodeQL` verdict it
uploads share one row because they are one workflow. Run the same commands locally; each needs the
tool the repository pins.

| Check | Run locally | What it does |
| --- | --- | --- |
| `compile` | `make build` | regenerates `src/version.h` from `VERSION`, then compiles the sketch at the `sketch.yaml` pin |
| `lint` | `make lint` | arduino-lint 1.3.0 in specification mode; a waiver needs a line with a reason in `.arduino-lint-waivers` |
| `format` | `make format-check` | clang-format 23.1.5 over the sketch, `src/` and `tests/` |
| `tree` | `make tree` | no build artefact or KiCad backup is tracked |
| `tests` | `make test` and `make coverage` | the host tests, then the 80% floor over `src/` |
| `check / rules check` | `python3 scripts/rules.py check` | the pinned rules, against `.rules/` and `rules.json` |
| `codeql`, reported as `CodeQL` | `make build` inside the CodeQL wrapper | the `c-cpp` scan in `.github/workflows/scan.yml`; the analysis is the `CodeQL` check |

`compile` runs `make version-check` first, so a `src/version.h` that disagrees with `VERSION` fails
before the build. Branch protection is what makes four of the eight a requirement for a merge:
`check / rules check`, `compile`, `tests` and `CodeQL`, and administrator enforcement is on, so there
is no bypass for the owner either. An approving review is not required: the repository has a single
account and GitHub does not allow self-approval. The `codeql` job is not listed on its own because a
failed scan never reports the `CodeQL` verdict, which blocks the merge anyway. `lint`, `format` and `tree` are reported and reviewed but not yet required. SCRUM-452 turned
all of this on.

Also useful:

- `make host` compiles the host-only modules without running the tests.
- A bench change — anything a person with the board observes — is verified against
  [docs/bench-procedure.md](docs/bench-procedure.md); no workflow can run that.
- Tools: arduino-cli 1.6.0, clang-format 23.1.5 and arduino-lint 1.3.0 are the versions CI uses,
  and `sketch.yaml` pins the core and the libraries.

## Generated files

Never edit a generated file; change its source and regenerate.

- `AGENTS.md`, `GEMINI.md`, `.config/antigravity/instructions.md`,
  `.kiro/steering/00-project-rules.md` and `.freebuff/rules.md` are rendered from `.rules/` and
  `rules.json` by `python3 scripts/rules.py render`. A hand edit is caught by
  `check / rules check`.
- `src/version.h` is written from `VERSION` by `python3 scripts/version.py` (or `make version`) and
  is gitignored. To release a new number, edit `VERSION` only. `make version-check` fails if a
  header in the tree disagrees with it.
- `scripts/rules.py` is vendored from `tcx-utilities`, not written here. A fix belongs upstream and
  arrives as a re-pin that changes only that file, in its own pull request
  (`.rules/local/rules-toolchain.md`).

## Style

- `.clang-format` is the formatter and `make format-check` is the gate.
- The modules under `src/` include no Arduino header, so they build and test on a workstation. Keep
  hardware calls in `rt-testFW.ino`, and keep each source file under the 400-line limit in
  `rules.json`.
- Documentation moves with the code: the requirements page is updated in the pull request that
  changes the behaviour, and every relative link resolves.
