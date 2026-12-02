# Security scanning, and what was already on

What scans this repository, what was enabled on it before this page existed, and what is deliberately
left out. Written in SCRUM-457 on 2026-12-02, from the repository's own settings rather than from memory.

## Code scanning

| Tool | Looks at | Where |
| --- | --- | --- |
| CodeQL, `c-cpp` | the sketch, and every module under `src/` and `tests/` | `.github/workflows/scan.yml` |

An Arduino sketch has no `CMakeLists.txt` or package manifest for CodeQL's autobuild to find, so the
workflow uses manual build mode and runs `make build` — the command the compile gate already runs, at
the core and library pins in `sketch.yaml`. A traced `arduino-cli compile` is what produces the database.

It runs on every pull request into `develop` and `master`, and on every push to `master`, and uploads the
analysis to code scanning, so a finding appears on the pull request that introduced it with its file and
line, rather than in a dashboard nobody opens.

### The baseline, and how a finding will be handled

The first analysis — PR #14, CodeQL 2.27.6, category `.github/workflows/scan.yml:codeql` — ran **58
rules** over the extracted database and **reported no results**. There is therefore nothing to triage at
this baseline and no query is excluded: there is no suppression list and no `// cppcheck-suppress`-style
silence anywhere in `src/`. The first real finding gets a line in this section naming the query, the
file and what was done about it — fixed, or suppressed with the reason it cannot be.

## What was already enabled, and the day it was checked

Read from the repository's security settings on 2026-12-02:

| Setting | State |
| --- | --- |
| Secret scanning | enabled |
| Push protection, provider patterns | enabled |
| Push protection, non-provider patterns | **disabled** |
| Secret scanning validity checks | disabled |
| Dependabot alerts | enabled, no open alerts |
| Dependabot security updates | enabled |

Two are recorded as disabled rather than as expected: a password or a provider key pattern is blocked
from being pushed, but a *non-provider* pattern — a credential no provider recognises — is not, and
validity checks do not run. Turning either on is a repository settings change for the owner, not a code
change, so the state is recorded and the gap is named here instead of being quietly claimed as closed.

## Dependabot, for Actions only

`.github/dependabot.yml` opens weekly pull requests for the actions the workflows use. Nothing else in
this tree is a registry manifest Dependabot reads: the AVR core and the sketch libraries are pinned in
`sketch.yaml`, which no ecosystem covers, and clang-format is pinned inline in `lint.yml`. Both are bumps
a person makes, which is why the file says so where otherwise a `pip` or `npm` entry would be expected.

A Dependabot pull request is the one change here without a ticket of its own, because the bot cannot
open one. The ticket is the review that reads the queue, once a quarter, in
[`.rules/core/04-review.md`](../.rules/core/04-review.md).

## Not covered

- The hardware: flashing, the button pulses, the relay and the divider measurements are a bench
  procedure ([bench-procedure.md](bench-procedure.md)), not a scan.
- Branch protection: since 2026-12-02 both `develop` and `master` require four status checks —
  `check / rules check`, `compile`, `tests` and `CodeQL` — and block force pushes and branch deletion.
  A pull request whose check is red, or has not reported at all, cannot be merged, and a direct push is
  refused. Administrator enforcement is **on**, so the owner is held to that too; there is no bypass.
  No approving review is required: the repository has one account, GitHub does not allow self-approval,
  and the requirement was dropped the same day it was added because keeping it meant turning
  administrator enforcement off, which would have made the checks bypassable. `master` stays as the
  release branch and moves only at a release; that decision is in
  [`.rules/local/rules-branches.md`](../.rules/local/rules-branches.md) (SCRUM-452).
