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
