# AGENTS.md

How to check a change here. README "Testing" says where the tests are (each
script's header has its arguments); CONTEXT.md has the words we use; docs/adr
has the decisions.

## The ROM and saves

- The USA ROM is `rom/dqix.nds`, a base save is `rom/base.sav` and the
  Japanese language file is `rom/ja-language.txt` (docs/language-files.md
  makes it; CI's copy: `scripts/fetch-rom.sh`), in the
  main checkout's `rom/` (gitignored). From a worktree:
  `$(dirname "$(git rev-parse --path-format=absolute --git-common-dir)")/rom`.
- Make other saves from the base with `scripts/make-test-save.ts`, into a
  gitignored folder (`mkdir -p engine/build/saves` first). Never commit anything from the
  game: ROMs, saves, screenshots, anything built from them.

## Pushing

- A PR that changes `engine/`, `apps/shadow/`, `packages/protocol/` or the
  native test harness runs the engine tests that need the ROM in CI (the
  `rom` job, `.github/workflows/ci.yml`, with the ROM from a private R2
  bucket). Wait for it before a merge.
- Never push with `--no-verify`. If the pre-commit hook fails, fix the
  cause, or report that it fails and why.
- Once per clone: `bun run setup` (turns the hooks on).
- A merge to main deploys (`.github/workflows/deploy.yml`). After a change
  players can see deploys, run `apps/web/e2e/prod.ts` against the live site
  and report its last line (`OK <site>`).
- While GitHub Actions is off (`gh workflow list --all` says
  `disabled_manually`: its minutes ran out, back on Jan 1), nothing runs on
  GitHub. Before a merge, run `bun run check` yourself (CI's checks), and the
  native tests (`rom` in ci.yml) and `shadow,heroes` (below) yourself. After every merge, deploy it yourself:
  `git switch --detach origin/main && scripts/deploy-by-hand.sh`, then
  prod.ts as above.

## Changes players can see

- Run the e2e script that covers it (`apps/web/e2e/`: each script's header
  says what it covers and its arguments) through `bun e2e/run.ts <script> ...`:
  a stack of its own, never the owner's `bun run dev`.
- Take its screenshots before and after the change, and show the
  `e2e/compare.ts` sheet in your report.
- Enhanced's pictures: `bun e2e/pictures.ts` takes layout.ts's
  screenshots in main and in your tree and fails when one differs, instead
  of comparing them by eye. Show its sheet, and say which pictures differ on
  purpose.
- Browsers stay headless, the e2e scripts' and any of your own (headless
  Playwright, or the in-app preview): a window takes the owner's focus.
  `E2E_HEADED=1` or prod.ts's `--headed` only when the owner asks.
- Before a merge, the e2e scripts for what the change touches:
  `bun e2e/all.ts --only <scripts>`, and report its last line (it names
  them). A merge deploys, and only these scripts compare the page's game with
  the server's copy of it:
  - the engine, the toolchain, the page's game loop, boot or saves
    (`apps/web/src/{engine,game}`, `net/shadow.ts`, `App.tsx`,
    `ui/GameView.tsx`), the shadow (`apps/shadow`), the protocol
    (`packages/protocol`): `shadow,heroes`, which CI runs for you (`e2e`
    in ci.yml: report its result instead), and for Visits
    `visit,visit-shadow` too. CI's run is in Classic (no GPU there): for
    the title's cover, the display or Enhanced's layouts, run `heroes`
    here too, in Enhanced;
  - drawing language files (`engine/runtime/{pics,langpack}.c`):
    `language`, which CI runs too; making them (`engine/tools/lang_*.py`):
    make `rom/ja-language.txt` again (docs/language-files.md), run
    `language` with it, and upload it (`scripts/fetch-rom.sh`): CI's is
    the one uploaded last;
  - the toolchain, or how the page builds or keeps the game: `relink`;
    DQVC or Wi-Fi: `dqvc`;
  - Enhanced's rendering: `pictures.ts` (above), with `--only`/`--runs` for
    the states the change can reach, and `same-picture` (a frame drawn only
    when its picture changed);
  - anything else: the script whose header covers it.
- Nothing runs the whole suite on a schedule. Run `bun e2e/all.ts`
  yourself for a change that reaches most of the list above (an upstream
  pull, a toolchain upgrade). Before you blame a failure on main, rerun the
  script on main. A failure on main is a bug to fix or report, never
  "pre-existing".
- Run e2e on a committed tree nobody edits meanwhile: an edit reloads the
  page under test.
- Run the pre-merge `all.ts --only` once, last: on the commit you'll merge,
  after review and its fixes. Until then, run only the script that shows
  your change. Each run of it takes minutes, and other threads share the
  machine.
- A new e2e script or state names, in its comment, the bug it catches that
  no other check would.
- A change that may make the game cheaper or costlier to run:
  `bun e2e/run.ts --ref bench ...` (main's runs and the change's in turn;
  a "before" made earlier drifts) and show its bench-compare verdict.

## Bugs

- A bug fix comes with a check that would have caught it: a unit test, an
  assertion in the e2e script or native test that covers it. Show that it
  fails without the fix. Prefer that to a comment or a new line here.

## The engine is upstream's

- `engine/` is [dqix-enhanced](https://github.com/sackchief/dqix-enhanced),
  last pulled at 65fe2b5 (the `git-subtree-split:` line in `git log`). Our
  files in it:
  `git fetch https://github.com/sackchief/dqix-enhanced 65fe2b5b2693741044d84fe27a731dcd510936de && git diff --name-only 65fe2b5 HEAD:engine`.
- Put engine work in files of our own. In upstream's files, add only a
  one-line call into ours, so pulling upstream conflicts on that line alone.
  A fix that isn't about the MMO can go upstream too.
- `engine/README.md`, `ROADMAP.md` and `engine/docs/` describe upstream's
  desktop app and its releases, not this repo.
- Pulling upstream (`git subtree pull` picks a wrong base here, since a
  squash merge rewrote an old one):
  `git diff --binary <old> <new> | git apply -3 --directory=engine`, from
  their two commits; then update the commit above. Then run
  `bun e2e/run.ts shadow ... --minutes 3` once too: by default it plays 15
  seconds, too short for a mismatch that comes late.

## Rules and what enforces them

A rule an agent keeps breaking belongs in code, not here: an API that makes
the mistake impossible, a type, or a check whose error says what to do.

| Rule                                                                                          | Enforced by                                                                                                                      |
| --------------------------------------------------------------------------------------------- | -------------------------------------------------------------------------------------------------------------------------------- |
| e2e scripts and `scripts/` are typed                                                          | `apps/web/tsconfig.e2e.json` in `bun run check`                                                                                  |
| Engine C declares what other files define in their header, not with `extern` where it is used | `externs` in `scripts/check-rules.ts` (upstream's own lines: its baseline)                                                       |
| The page never runs an engine older than `engine/`'s source                                   | `engine-version` files checked by `apps/web/vite.config.ts`, which restarts on engine changes                                    |
| Engine struct offsets are read from the engine, never copied into TypeScript                  | `dqix_structs` (`web_export.c`) read by `apps/web/src/game/structs.ts`; `ghosts.test.ts` builds them from a fixture              |
| A game-memory address several files read is named once                                        | `ramAddresses` in `scripts/check-rules.ts`: `engine/runtime/dqix_ram.h`, `apps/web/src/game/ram.ts`                              |
| e2e scripts read the dev handles as typed                                                     | `window.__dqix` / `__visit` in `apps/web/src/dev.ts`; `handleCasts` in `scripts/check-rules.ts`                                  |
| A message from the shadow host the page doesn't know stops saving; a new kind must be handled | zod schemas in `packages/protocol/src/shadow.ts`, exhaustive switches, `net/shadow.test.ts`                                      |
| Every game's saves are its server copy's; pages store none                                    | `Env.SHADOW_URL`/`SHADOW_SECRET` required (`apps/server/src/env.ts`); no page save route (docs/adr/0007)                         |
| Both copies of a console boot with the same clock, side, week, language and delay             | `consoleEnv` in `packages/protocol/src/boot.ts` (boot settings always win), used by the page and the shadow host; `boot.test.ts` |
| The same source builds the same toolchain bundle (a new bundle rebuilds every player's game)  | `scripts/check-reproducible-runtime.sh` in deploy.yml; `SOURCE_DATE_EPOCH` in `scripts/web-env.sh`                               |
| e2e browsers open no window unless the owner asks                                             | `profiles()` in `apps/web/e2e/player.ts` decides headless (`E2E_HEADED`); its `more` can't set it                                |
| e2e never touches `bun run dev`                                                               | `APP` has no default (`apps/web/e2e/player.ts`); `e2e/run.ts` starts its own stack                                               |
