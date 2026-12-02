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
