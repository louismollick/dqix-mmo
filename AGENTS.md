# AGENTS.md

How to check a change here. README "Testing" has every command; CONTEXT.md
has the words we use.

## The ROM and saves

- The USA ROM is `rom/dqix.nds` and a base save is `rom/base.sav`, in the
  main checkout's `rom/` (gitignored). From a worktree:
  `$(dirname "$(git rev-parse --path-format=absolute --git-common-dir)")/rom`.
- Make other saves from the base with `scripts/make-test-save.ts`, into a
  gitignored folder (`engine/build/saves/`). Never commit anything from the
  game: ROMs, saves, screenshots, anything built from them.

## Pushing

- `git push` runs the native engine tests when the push changes `engine/`,
  `apps/shadow/`, `packages/protocol/` or the harness (`.githooks/pre-push`).
  It takes about 2 minutes: give the push a 10-minute timeout.
- Never push with `--no-verify`. If the hook fails, fix the cause, or report
  that it fails and why.
- When the hook ran the tests, put its last line (`native: ALL OK @ <sha>`)
  in the PR description.
- Once per clone: `bun run setup` (turns the hooks on).

## Changes players can see

- Run the e2e script that covers it (README "Testing", `apps/web/e2e/`),
  against `bun run dev`. An engine change needs
  `scripts/build-toolchain-bundle.sh` and `vite` restarted first.
- Take its screenshots before and after the change, and show the
  `e2e/compare.ts` sheet in your report.

## Bugs

- A bug fix comes with a check that would have caught it: a unit test, an
  assertion in the e2e script or native test that covers it. Show that it
  fails without the fix. Prefer that to a comment or a new line here.
