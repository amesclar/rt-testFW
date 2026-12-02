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
