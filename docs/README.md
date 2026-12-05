# Documentation

The detail the front page points at. Every page here is linked from this index, and every link and
image path resolves.

| Page | What it is |
| --- | --- |
| [product-requirements.md](product-requirements.md) | The live requirements record: purpose, hardware, voltage measurement, serial contract, cycle timing and the non-blocking constraint. A capability that arrives, changes or leaves is recorded here with its ticket. |
| [bench-procedure.md](bench-procedure.md) | The hardware-in-the-loop procedure no workflow can run: wiring, flashing, the 5 V and 9 V divider checks, and the pass criteria for each sequence. |
| [walkthrough.md](walkthrough.md) | A dated record of the fixes made to the timer and to this framework, with the observations behind them. History, not a requirement. |
| [references.md](references.md) | Commands for flashing from the command line and for serial-port permissions on Linux. |
| [security.md](security.md) | What scans this repository, what was already enabled before it did, what is deliberately not covered, and the gaps that are open today. |
| [releases/0.1.0.md](releases/0.1.0.md) | Release notes for 0.1.0: the artefact and the pins that rebuild it, what CI proves against what the bench proves, and the known gaps. |
| [releases/0.1.1.md](releases/0.1.1.md) | Release notes for 0.1.1: the patch that puts the corrected branch-pages wording in a tag, with the artefact and the pins unchanged from 0.1.0. |
| [releases/0.1.2.md](releases/0.1.2.md) | Release notes for 0.1.2: the pinned, shared Jira write path, its `tools.lock` entry and the `tools-pin` check, with the sketch, tests and pins unchanged from 0.1.1. |

The requirements are the source of truth. Where a walkthrough entry and the requirements disagree,
the requirements page wins; where a walkthrough entry records a measurement, the bench procedure
cites it.

Images referenced here and from the front page live in [`assets/`](assets/). Their size limits and
the decision about the checked-in photographs are in `.rules/local/rules-assets.md`.
