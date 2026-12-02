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
