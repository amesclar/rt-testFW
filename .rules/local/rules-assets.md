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
