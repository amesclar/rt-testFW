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
