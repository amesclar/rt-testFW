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
