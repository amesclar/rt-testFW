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
- **It is behind today.** `master` sits at `c3bfe15` (2025-09-09) and `develop` has moved on by 86
  files since, so `master` is the last released state and nobody should expect it to match `develop`.
  The first release after SCRUM-452 is what brings it forward; bringing it up is a release, not a
  branch-protection change.
- **The security-fix exception still applies.** A fix that must ship before the next release is cut
  from `master` as `fix/SCRUM-123-<description>`, merged into `master` through a pull request, and
  merged back into `develop` afterwards (`.rules/core/05-release.md`). It is still a pull request,
  never a push.
- **Both branches are protected the same way.** `check / rules check`, `compile`, `tests` and `CodeQL`
  are required, one approving review is required, and force pushes and deletion are blocked. The check
  names are the ones the workflows produce, and every workflow that reports one of them runs on pull
  requests into both branches.
- **The owner can override the protection, and has to be able to.** This repository belongs to a user
  account, not an organization, and GitHub accepts a bypass list only on organization repositories.
  With administrator enforcement on, the one-review requirement could never be met: GitHub does not let
  anyone approve their own pull request, and there is no second account to approve it. So
  administrator enforcement is off. The required checks still refuse a merge by default, and merging on
  green is still the rule; what is gone is the guarantee that the owner cannot override it. If a second
  maintainer ever joins, turn `enforce_admins` back on and name them as the bypass actor.
