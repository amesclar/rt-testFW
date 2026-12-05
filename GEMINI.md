<!-- GENERATED FILE. Do not edit by hand. -->
<!-- Source of truth: the .rules/ layers (core at https://github.com/amesclar/ai-rules v0.2.4, stack arduino-uno, then group and local).
     Change a rule there, then run: python scripts/rules.py render -->

# Project rules for AI coding tools

You must follow every rule below for every task, without waiting to be asked. Every agent tool this
repository supports reads the same generated body.

---
<!-- from .rules/core/01-git.md -->

<!-- rule: git -->
# Git, tickets and branches

Stack-blind: these hold whatever the language, the framework or the tracker. A repository fills the
placeholders from `rules.json`; it does not rewrite them.

- **A ticket first.** Every change — code, documentation, configuration and these rule files — has a
  ticket in Jira. If it has none, create one with a story point estimate before you create the branch.
- **"Create ticket to …" means plan, not do.** Create it with a thorough plan — scope, steps, decisions
  needed, tests, acceptance criteria and an estimate — and put the same plan in your reply. Creating the
  ticket, its links and its child tickets is allowed; questions about unclear scope go in the reply.
- **Then wait for direction.** Do not implement, branch or change files for that ticket until the user
  explicitly says to proceed (for example "implement SCRUM-123" or "go ahead").
- **Name the owning repository in the tracker's system field.** A ticket carries the repository its change
  lands in, in the field the tracker keeps for it (`System` in Jira), and the value is one the field
  already offers. Read the field's options before the write: if the owning repository has no option,
  stop, say which option is missing and which repository needs it, and leave the field unset. Do not
  invent the option, create it, substitute a near match or fall back to a retired one; a person adds the
  option in the tracker's field configuration first, and the value is set once it exists.
- **The value comes from the ticket, not from the checkout.** The repository is the one that owns the code
  the ticket changes; the repository the working copy happens to be is not evidence of it.
- **The ticket appears in the branch, the commit and the pull request.** The project key is
  `SCRUM`.
- **Branch naming:** `feature/SCRUM-123-<description>` or `fix/SCRUM-123-<description>`,
  created from an up-to-date `develop`.
- **Commit messages:** `SCRUM-123: <summary>` — the key, a colon, then what changed.
- **Pull request titles:** `[SCRUM-123] <summary>`.
- **Every change goes on a branch** and is merged through a pull request. Never commit directly to
  `develop` or `master`, not even for a one-line or rules-only change. If you notice uncommitted
  work on either branch, create the branch first and commit there.
- **Nothing is complete until the required checks pass.** Merge only when every check branch protection
  requires is green: check / rules check, compile, tests and CodeQL. Do not use an administrator bypass; if a bypass seems necessary,
  ask.
- **Mark the ticket done when the checks pass,** before the merge. Skip a ticket that is already done,
  and do not mark one done when the pull request only partly delivers it — comment why instead. If a check
  fails afterwards or the pull request is closed unmerged, move the ticket back and say why.
- **Record the merge hash.** Right after the merge, comment on the ticket:
  `Merged PR #<n> into <target> as <short-hash>`, where the hash is the merge commit on the target branch,
  not the branch commit.
- **Delete the branch after its merge,** locally and on the remote, as part of completing the merge. Do
  not wait to be asked. Verify first that it is fully merged (`git merge-base --is-ancestor`, then
  `git branch -d`, never `-D`); if the check fails, report it and ask instead of forcing.
- **Stacked pull requests:** retarget the dependent pull request to `develop` before deleting the branch
  it was based on, or the merge closes it.
- **Never delete** `develop` or `master`.
- **Estimate every ticket** with Fibonacci story points (1, 2, 3, 5, 8, 13) when you create it, and
  estimate a ticket you pick up that has none. Line count is an anchor, not the definition: weigh
  complexity, uncertainty and work that is not code. Split anything above 8 points.
- **Give the estimate a rationale:** one line at the end of the description,
  `Estimate: <n> points. <why>.`
- **Create an epic when a ticket is split** into two or more tickets and no existing epic covers the
  work: unpointed, titled for the outcome, listing every child with its estimate, the scope boundary and
  what is out of scope. Set the parent on every resulting ticket, the spike included; a `Relates` link
  between the pieces does not replace it. A fitting epic wins — use it rather than making another, but do
  not force pieces into an unrelated epic to avoid creating one.
- **Dependencies are links, not prose.** When one ticket cannot start or finish before another, link them:
  `Blocks` when one must be done first (the blocker points at the blocked ticket, which then "is blocked
  by" it), `Relates` for loose or parallel connections. Hierarchy is the parent field, not a link.
- **Check the blockers first.** When you pick up a ticket, read its "is blocked by" links; if a blocker
  is not done, say so before starting and ask how to proceed.
- **Say what you unblocked.** When you finish a ticket, name the tickets it blocked in your summary.

---
<!-- from .rules/core/02-tests.md -->

<!-- rule: tests -->
# Tests and gates

The policy here is stack-blind. Which command runs is the stack profile's business: this file says
"your gates", the profile says which command they are, and a stack is named in one place only.

- **Tests ship with the change.** Create or update unit tests for every functional code change without
  waiting to be asked.
- **A task is complete only when the declared gates run and exit 0.** No gates, no completion: a
  repository whose gate commands are unknown is not finished, whatever the code looks like.
- **Run the same checks CI runs before you push.** The commands come from the stack profile
  (`.rules/stack.md`), not from memory.
- **Branch protection is the enforcement.** `develop` and `master` require the checks to pass;
  do not push through them and do not use an administrator bypass without asking.
- **Fix findings; do not hide them.** Never make a check pass by disabling it, lowering a coverage
  threshold or adding a blanket suppression. A suppression needs a one-line reason next to it, in the
  code or the config.
- **Coverage thresholds ratchet up.** Each coverage gate a profile declares in its `coverage-gates`
  line sits at that gate's measured baseline rounded down, so it fails on a drop instead of tolerating
  one. The threshold is that gate's own parameter in `rules.json` — `backend_coverage` for a declared
  backend gate, `frontend_coverage` for a declared frontend gate — and a copy sets only the gates it
  has: no frontend gate, no `frontend_coverage`, and no sentence here claiming one. Raise a threshold
  with the release in which the baseline rises above it; lower one only with a linked ticket that
  states why, and record the new numbers in that release's notes.
- **One source, generated files.** A value that appears in more than one file is generated from one
  source, and a test fails when a generated file drifts. Do not edit a generated file by hand; change the
  source and regenerate.
- **A how-to is a skill, a what is a rule.** A reusable workflow (a skill, a runbook) explains how to do
  something and stays tool-neutral; a rule says it must be done. Keep the two consistent, and never put
  the same command in both places with different flags.
- **A profile that names no gates cannot satisfy this rule,** and there is no profile that can excuse it.

---
<!-- from .rules/core/03-docs.md -->

<!-- rule: docs -->
# Documentation

- **Documentation moves with the code.** Update the documentation in the same change, before or alongside
  the code, never afterwards.
- **The requirements record is live.** A capability that arrives, changes or leaves gets its requirement
  written down in the project's requirements file, naming the ticket that did it. The section titles are
  fixed by the repository's documentation rule: a new capability joins the matching group rather than
  adding a group.
- **Never complete a change of scope or of a technical dependency without the documentation for it.**
- **The front page stays a front page.** The README says what the project is, shows it, maps its
  architecture and links to the detail; longer material lives in `docs/`, whose index lists every page,
  and every relative link and image path resolves. The repository's documentation rule names the pages
  and the size limit.

---
<!-- from .rules/core/04-review.md -->

<!-- rule: review -->
# Release review

What the periodic deep review is, when it runs and what it must leave behind. It is not a release gate:
CI gates the release, the review produces tickets.

- **Every release is reviewed automatically.** The gates already run the documented tests, the linters,
  the dependency audits and the image scan; the review adds no blocking step to that list.
- **The deep review runs on a cadence:** every minor release, and any patch that touches dependencies,
  authentication or the content security policy. A handful of times a year.
- **Never by version parity.** An even-numbered patch is not structurally different from an odd one, and
  gating on parity would skip exactly the releases that change dependencies.
- **Between releases,** dependency updates and a periodic audit pass cover drift; the deep review is
  about structure, not advisories.
- **Documentation:** the documentation tests are green, the front page is inside its size limit and names
  only files that exist, every documentation page is still true, and nothing points at a file, route or
  setting that has gone.
- **Dependencies:** every audit is clean or every finding has a ticket; the dependency queue has been read
  and anything stale was merged or closed with a reason.
- **Maintainability on five axes.** *Size* — every source file under about 400 lines (list the
  largest); *duplication* — a helper used twice is shared, not copied; *coupling* — a module's imports
  stay inside its layer, and a service does not reach into the web layer; *coverage and tests* — the gates
  are at or above the measured baseline and no test only asserts a mock; *churn* — the files changed most
  often since the last minor are the ones worth splitting next.
- **Security and configuration:** headers on every response, every exception still justified in a
  comment, rate limits on the proxied endpoints, no secret in the repository or in a client bundle, and
  the deployed service still reporting its configured keys.
- **Record the outcome in one line, in the release notes,** and open every ticket it names before the
  release is tagged:

  ```
  Review: YYYY-MM-DD — clean
  Review: YYYY-MM-DD — follow-ups SCRUM-123, SCRUM-124
  ```

  A clean review says so; it never leaves the line out.
- **Read the override list.** Once a quarter, read every override in `rules.json`; an override nobody can
  explain any more is a rule waiting to be written upstream or dropped.

---
<!-- from .rules/core/05-release.md -->

<!-- rule: release -->
# Releases and versions

- **One source for the version.** A `VERSION` file holds plain semver `MAJOR.MINOR.PATCH` with no `v`.
  Nothing else is the version.
- **Keep the manifests in sync with it** using the mechanism the stack profile names. A test fails when
  they disagree, and the version is never hardcoded in code or markup: the build reads the file.
- **Release notes for every release,** one file per version, covering features, fixes, performance and
  rules, committed with the version bump. A release whose notes are missing is not a release.
- **Tag from the release branch,** `v` plus the contents of `VERSION`, with the notes as the tag message.
- **Dependency updates ride the next release.** They merge into `develop` like any other change, and
  `develop` deploys nothing.
- **A security fix may go straight to production:** cherry-pick the bump onto a
  `fix/SCRUM-123-<description>` branch from `master`, open the pull request against
  `master`, and cut a patch release so the image tag and the health endpoint stay traceable.
- **Dependency updates are scheduled, grouped and reviewed:** a weekly bot opens pull requests against
  `develop`, routine minor and patch bumps grouped per ecosystem, a major version on its own. The queue is
  read at review time rather than left to age.
- **Deploys are deliberate.** Nothing deploys `develop` automatically; a release is the only routine way
  production changes. A deploy from anywhere else is asked for by name, and the repository's deployment
  rule says where that is allowed.

---
<!-- from .rules/stack.md (arduino-uno) -->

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

---
<!-- from .rules/local/jira.md -->

# Jira writes in this repository

- **Every write goes through the agent's own account.** Issue, comment, transition, link, attachment,
  estimate and resolution all use `python scripts/jira_agent.py` (`create`, `comment`, `transition`,
  `set`, `link`, `attach`, `myself`), so the history shows what the agent did. Do not write through the
  Jira integration, which acts as the human account.
- **Screenshots and logs** are attached with `attach <KEY> --file <path> [--name <name>]`, so evidence goes
  through the same path as the report.
- **Reads** (search, get issue, permissions) may keep using the integration tools.
- **Credentials:** the token is read from `FREEBUFF_JIRA_KEY`, or from the variable `--key-variable` names,
  and is never written to the repository, a command line, a log or a ticket. A non-interactive shell does
  not read the profile, so run the script through `zsh -ic`.
- **The script is a pinned copy, not code of this repository.** `tools.lock` names the `repo-tools` tag and
  the sha256, and `.github/workflows/tools-pin.yml` refetches the tagged file and fails when the tag or the
  copy drifts. An upgrade is a bump of the tag in `tools.lock` with a refreshed copy, in a pull request of
  its own; never edit `scripts/jira_agent.py` here.

---
<!-- from .rules/local/rules-assets.md -->

# The checked-in images, and what happens to them

This is the written decision the images never had. It was taken in SCRUM-447, and it decides each
large asset without rewriting history.

The clone carries about 11.4 MB across three files. None of it blocks a build, but it is most of what
a new contributor downloads, so each one gets a disposition rather than being left as it is.

| Asset | Was | Now | Disposition |
| --- | --- | --- | --- |
| `images/circuitBoardProto.png` | 7.9 MB, 2561 × 2430 PNG | `docs/assets/circuitBoardProto.jpg`, 435 KB, 1500 × 1423 | Downsized and moved. It is a photograph, so JPEG at quality 82 is the right format; the annotation stays legible at 1500 px. |
| `images/flowChart.mermaid.png` | 1.7 MB, 7096 × 6500 PNG | `docs/assets/flowChart.mermaid.png`, 314 KB, 1800 × 1649 | Downsized and moved. It is a diagram, so it stays PNG; 1800 px keeps the text crisp. |
| `debug/scrum-73/scrum-73.JPG` | 1.9 MB, 3024 × 4032 | unchanged | Kept in place. It is the evidence for the 2026-03-28 bench observation, its path is cited from the bench procedure, and resizing evidence is a worse trade than the weight. Deferred to LFS. |
| `images/schematic.png` | 354 KB | `docs/assets/schematic.png` | Moved unchanged; it is under the limit. |
| `images/pcb.png` | 78 KB | `docs/assets/pcb.png` | Moved unchanged; it is under the limit. |

The working tree drops from about 10.4 MB of images and diagrams to about 1.2 MB, plus the 1.9 MB
debug photograph that stays.

## What is deferred, and why

- **A history rewrite is not part of this ticket.** Everything above changes what a checkout gets,
  not what a clone downloads: the old blobs stay in the history. Removing them means rewriting every
  commit that touched them, which changes every hash and forces every clone to re-fetch. That is a
  migration of its own, with its own ticket, and it is worth doing only when the weight is a real
  problem for someone.
- **Git LFS is deferred for the debug photograph.** Adopting LFS after the fact does not drop the
  old blobs either; it only keeps new versions out of the packfile and adds a dependency for every
  clone. Doing it properly means LFS plus the same history migration, so it waits for that ticket
  rather than being half-done here.
- **No new large asset is checked in without a decision.** A picture that is not source material
  does not belong in the repository.

## Going forward

- Images used by the front page or by `docs/` live in `docs/assets/`.
- An image there is at most 500 KB and 2000 px on its long edge. A photograph is a JPEG; a diagram
  or a screenshot stays a PNG.
- A new image over the limit is downscaled before it is committed; if it cannot be, the reason goes
  in this file with the asset's row.

---
<!-- from .rules/local/rules-branches.md -->

# `develop`, `master`, and what each one is for

The decision SCRUM-452 asked for, taken on 2026-12-02. It is written down because the core git rule
names both branches without saying which is which here, and because branch protection now enforces it.

- **`develop` is the trunk.** It is the default branch, every branch is cut from it, and every pull
  request is merged back into it. Nothing deploys from it (`.rules/core/05-release.md`).
- **`master` stays, as the release branch.** It is not deleted: the core git rule forbids deleting
  either branch, and a release needs a branch that is not the working trunk to tag from.
- **`master` moves only at a release.** Release notes and the `VERSION` bump land on `develop` first,
  then that state is merged into `master` through a pull request and tagged there. No feature, fix,
  documentation or rules change is merged into `master` between releases.
- **It was behind, and 0.1.0 brought it forward.** `master` sat at `c3bfe15` (2025-09-09) until the
  0.1.0 release merged `develop` into it on 2026-12-02 (SCRUM-454). Since then `master` holds the
  released state and `develop` moves ahead of it again, so nobody should expect the two to match
  between releases; bringing it up is a release, not a branch-protection change.
- **The security-fix exception still applies.** A fix that must ship before the next release is cut
  from `master` as `fix/SCRUM-123-<description>`, merged into `master` through a pull request, and
  merged back into `develop` afterwards (`.rules/core/05-release.md`). It is still a pull request,
  never a push.
- **Both branches are protected the same way.** `check / rules check`, `compile`, `tests` and `CodeQL`
  are required, force pushes and deletion are blocked, and administrator enforcement is **on**, so the
  owner is subject to the protection rather than exempt from it. The check names are the ones the
  workflows produce, and every workflow that reports one of them runs on pull requests into both
  branches.
- **No approving review is required.** GitHub does not let anyone approve their own pull request, and
  this repository has one account, so a review requirement can never be met. It was tried on
  2026-12-02 and removed the same day: the only way to keep it was to turn administrator enforcement
  off, which made the four required checks bypassable — a worse trade than going without a review. The
  checks are the gate.
- **Administrator enforcement has one cost, and it is the point.** A merge now also needs the four
  checks to be *reported*: if Actions stops producing check suites, every pull request sits at
  "expected" and cannot be merged until it reports again. That is the protection working, and it is
  not a reason to loosen it.

---
<!-- from .rules/local/rules-docs.md -->

# Documentation pages

The core docs rule leaves the page list and the front page's size limit to this file. A page that is
added, renamed or removed is changed here in the same pull request (SCRUM-450).

| Page | What it is |
| --- | --- |
| `README.md` | The front page: what the framework is, the wiring summary, build and flash, how to read the stream, the gates and where the docs are. At most 120 lines, links to the detail rather than restating it (SCRUM-447). |
| `docs/README.md` | The index. It lists every page under `docs/` with one line each. |
| `docs/product-requirements.md` | The live requirements record. Its section titles are fixed: **Purpose**, **Hardware**, **Voltage measurement**, **Serial contract**, **Cycle timing**, **Non-blocking design**, **Retired and deferred**. A new capability joins the matching section rather than adding one. |
| `docs/bench-procedure.md` | The hardware-in-the-loop procedure: the checks no workflow can run, each with its pass criteria. |
| `docs/walkthrough.md` | Dated history of the fixes made to the timer and the framework. It is evidence, not a requirement. |
| `docs/references.md` | Flashing and serial-port commands for a workstation. |
| `docs/security.md` | The scanning and protection record: what runs, what was enabled before it, the day that was checked, and the gaps. |
| `docs/releases/0.1.0.md` | The release notes, one page per released version named for it: features, fixes, performance and rules, the artefact and the pins that rebuild it, and which parts CI verifies against which the bench procedure does (SCRUM-454). |
| `docs/releases/0.1.1.md` | The patch notes for 0.1.1: the branch-pages correction 0.1.0 could not carry, the artefact and pins unchanged, and what CI proves against what the bench proves (SCRUM-505). |
| `docs/releases/0.1.2.md` | The patch notes for 0.1.2: the pinned `jira_agent`, `tools.lock` and the `tools-pin` check, the artefact and pins unchanged, and what CI proves against what the bench proves (SCRUM-562). |

## Requirements

- The front page is a front page: it says what the project is, shows it, and links to this set. It
  does not repeat the requirements page.
- A requirement names the ticket that introduced or changed it, so the record shows why it says what
  it says.
- Every relative link and image path resolves, and no page names a file that does not exist.
- Images used by the front page or by a page under `docs/` live in `docs/assets/`, at most 500 KB and
  2000 px on the long edge, a photograph as JPEG and a diagram as PNG (SCRUM-447; the reasoning is
  in `.rules/local/rules-assets.md`).
- A hardware claim cites one of: the KiCad project (`rt-testFW.kicad_pcb`, `rt-testFW.kicad_sch`),
  the annotated board photo, or a named bench observation in `docs/bench-procedure.md` or
  `docs/walkthrough.md`.

---
<!-- from .rules/local/rules-file-sizes.md -->

# File sizes after SCRUM-448

`file_size` in `rules.json` is 400 lines. SCRUM-448 measured every file it
created and every file it touched with `wc -l`:

| File | Lines |
| --- | --- |
| `rt-testFW.ino` | 338 |
| `src/junit.cpp` | 107 |
| `src/cycle.cpp` | 96 |
| `src/cycle.h` | 66 |
| `src/junit.h` | 32 |
| `src/mmss.h` | 25 |
| `src/divider.h` | 24 |
| `src/mmss.cpp` | 18 |
| `src/divider.cpp` | 11 |

The sketch was 434 lines before the extraction and nothing is over the cap now,
so no module is split and no written exception is needed. The one file over 400
lines is the vendored `scripts/rules.py`: it is copied byte for byte from
`tcx-utilities` and never edited here, which `.rules/local/rules-toolchain.md`
explains.

Re-measure with `wc -l` before adding a module to `src/`.

---
<!-- from .rules/local/rules-licence.md -->

# The licence, and why it is MIT

The repository had no licence, and arduino-lint reported SD002 on every run until SCRUM-455 added
one. Choosing a licence is the owner's call; this page records the choice and the reasons, so the
next person does not have to guess or ask.

`LICENSE` at the repository root is the **MIT** licence, copyright 2026 Fred Ames. GitHub reports the
licence from that file, so the repository's metadata needs no other configuration.

## Why MIT

- It is the licence the Arduino ecosystem mostly uses for sketches and libraries, so it is the least
  surprising choice for a board published alongside its firmware.
- It is permissive: anyone may use, change and redistribute the sketch and the board files, which is
  the point of publishing a test bench.
- Its text is recognised by GitHub and by SPDX as `MIT`, so tooling reads it without a mapping table.
- It carries no warranty, which matters for a design that switches a 12 V horn.

## What it means in practice

- The KiCad project, the footprint library, the sketch, the scripts and the documents are all under
  the same licence; there is no second licence for the hardware files.
- A file that carries a licence header uses `SPDX-License-Identifier: MIT`; a file without one is
  covered by `LICENSE`.
- The generated `src/version.h` carries no header of its own: it is a build product, and the sketch
  that includes it is covered.
- Dependencies keep their own licences. The AVR core and TM1637 are installed at the pins in
  `sketch.yaml`, not vendored here.

## Changing it

A different licence is the owner's decision, and the change is `LICENSE` plus this page in one pull
request; nothing else in the repository names a licence. The SD002 line is removed from
`.arduino-lint-waivers` in the same pull request, because the cause is gone: a waiver records an
exception, not a permanent state.

---
<!-- from .rules/local/rules-targets.md -->

# Targets, and the Freebuff inventory this repository omits

The generated targets are `AGENTS.md`, `GEMINI.md`, `.config/antigravity/instructions.md`,
`.kiro/steering/00-project-rules.md` and `.freebuff/rules.md`.

`.freebuff/rules.md` is generated with the `rules` variant, so it carries the shared rule body and no
workflow inventory section. **That omission is deliberate.** The inventory is generated from the
`.freebuff/skills` and `.freebuff/hooks` paths named in `rules.json`, and this repository has neither:
it is a sketch and a board, with no agent skills and no post-task hooks to list. Generating the section
anyway would leave an empty Skills heading and an empty Post-task hooks heading in the one file an agent
reads first. When the repository grows either directory, add an `inventory` block to that target and the
section appears; until then the absence is the honest answer.

---
<!-- from .rules/local/rules-toolchain.md -->

# The rules toolchain

`scripts/rules.py` is vendored, not written here. It is copied byte for byte from
[`tcx-utilities`](https://github.com/amesclar/tcx-utilities) at commit
`7ed90e59cff28b3d9221b38f050c843f0edb9611` on branch `develop` — the same file that repository and
`wind-map` carry. It is roughly 400 lines of standard-library Python 3.9+, and it needs no package
installed to run.

- **Source repository:** https://github.com/amesclar/tcx-utilities, path `scripts/rules.py`
- **Commit copied from:** `7ed90e59cff28b3d9221b38f050c843f0edb9611`
- **Its own upstream:** `ai-rules`, pinned by `ref` in `rules.json`
- **The gate runs from that same tag.** `.github/workflows/rules.yml` calls
  `amesclar/ai-rules/.github/workflows/rules-check.yml` at the tag in `rules.json`, so the check and the
  rules it enforces come from one upstream release. A change to `ref` moves both in the same pull request
  (SCRUM-507).

## Never edit this file here

A fix to the generator belongs upstream, and arrives in this repository as a re-pin: a pull request
that changes only `scripts/rules.py` and names the commit it came from. Upgrading the generator is its
own pull request, separate from any rule, target or profile change, so a rules update and a toolchain
update are never reviewed as one.
