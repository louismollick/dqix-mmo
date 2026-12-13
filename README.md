# DQIX MMO

DQIX in the browser with everyone else online, built from each player's own
ROM in their tab; nothing from the ROM is uploaded.

- `engine/`: the game runtime and recompiler, from
  [dqix-enhanced](https://github.com/sackchief/dqix-enhanced) (GPL-3.0), with
  our browser and MMO changes on top.
- `apps/web/`: the website and game client (React, Vite).
- `apps/server/`: the server (a Cloudflare Worker with Durable Objects).
- `apps/shadow/`: the shadow host: the server's own copy of every game, solo
  or on a Visit, which stores its saves, on the operator's machine
  (docs/adr/0006, 0007).
- `packages/protocol/`: the messages between them.
- `CONTEXT.md`: the words we use. `docs/adr/`: decisions and why.

Not affiliated with or endorsed by the game's rights holders.

Licence: GPL-3.0-or-later.

## Developing

You need [bun](https://bun.sh), [uv](https://docs.astral.sh/uv/) and your own ROM.

```sh
bun install && bun run setup        # dependencies, and the ROM guard git hook
scripts/setup-toolchain.sh          # Python + Emscripten into .tools/
scripts/build-toolchain-bundle.sh   # the toolchain bundle, into build/toolchain/ (needs `gh` signed in)
bun run dev                         # web on :5173, server on :8787, its shadow host on :8790 (needs rom/dqix.nds: AGENTS.md)
bun run check                       # lint, typecheck, tests
```

The site builds the game in the tab from the toolchain bundle (everything
the build needs but the ROM). Rebuild the bundle after changing the runtime,
the recompiler or the flags in `scripts/web-env.sh` (the dev server refuses
an older one), and restart `bun run dev` for its shadow host.

Without accounts (no Clerk key), each tab is its own anonymous player.
`/?hero=ID` opens a Hero. A dev Visit: the Host opens
`/?visit=CODE&host=1&name=Ann&players=2`, the others `/?visit=CODE&name=Bobbo`;
each player needs a save past the point where Pavo opens the Rapportal.

`scripts/build-engine-web.sh rom.nds` builds the same engine natively with
emsdk (into `engine/build/web/`), for debugging it outside the browser.

## Testing

- `bun run check`: lint, types, unit tests. CI (`.github/workflows/ci.yml`)
  runs it and the engine tests that need no ROM.
- Native engine tests: `engine/tests/*/run.sh` and
  `engine/tests/semantics/run.py`; each header says what it checks and its
  arguments. A push that changes the engine, the shadow or the protocol runs
  the Visit and shadow tests first (`.githooks/pre-push`, AGENTS.md); run
  the others yourself.
- An engine change that should change nothing the player sees (a speed-up):
  `engine/tests/same/run.sh` plays the same game in main's build and the
  tree's and fails at the first frame whose picture or RAM differs.
- Browser tests: `cd apps/web && bun e2e/run.ts <script> [its arguments]`
  runs `e2e/<script>.ts` against a stack of its own (vite, the server, its
  shadow host) on free ports, logging to `engine/build/e2e-stack/<run>/`;
  several can run at once. It fails if the server's copy catches a game the
  script didn't cheat in. Each script's header says what it covers and its
  arguments.
  `e2e/player.ts` is their shared helper. `bun e2e/all.ts` makes the saves
  and runs every one that checks the game, three at a time by default
  (four on 12+ cores, configurable with `E2E_JOBS`),
  ending `e2e: ALL OK @ <sha>`.
- Measuring a change's cost in the browser: `bun e2e/run.ts --ref bench
  rom.nds field.sav` runs main's stack and this tree's in turn and gives
  `bench-compare.ts`'s verdict: results made at different times drift apart.
  Chrome fast-forwards between scenes and measures 300 frames each at normal
  pace. Use `--long` for the original 600-frame samples (always on iPhone).
  Compare results taken with the same window length.
- Did Enhanced's pictures change? `cd apps/web && bun e2e/pictures.ts
  rom.nds qr.sav field.sav pavo.sav` takes layout.ts's screenshots in
  origin/main's checkout and in this one and fails when a picture differs
  beyond the noise (its header says how much, and how it was measured).
  The picture comparison runs the two checkouts together. The full suite
  gives desktop and phone layouts separate stacks within its job limit.
  Set `E2E_JOBS=1` for serial runs of either command.
- To time a whole command under the benchmark lock, run it from `apps/web`
  with `bun ../../scripts/time-e2e.ts e2e/all.ts` or pass the benchmark
  command starting with `e2e/run.ts`. Discard timings marked `busy`.
- Tools that need no stack (from `apps/web`): `bun e2e/prod.ts rom.nds`
  checks the live site; `bun e2e/compare.ts <before dir> <after dir>` puts
  screenshots side by side; `bun e2e/bench-compare.ts e2e/bench/<before>.json
  e2e/bench/<after>.json` compares two `bench` results.

```sh
export DQIX_TEST_SAVE=base.sav                              # a save past Pavo's Rapportal; never in git
engine/tests/visit/run.sh rom.nds 2                         # 2 consoles of a Visit arrive
engine/tests/visit/run.sh rom.nds 4 battle,end              # a battle, then End Visit: everyone home and saved
engine/tests/visit/run.sh rom.nds 2 walk,menu,end --twice   # twice from the same start: every fingerprint must agree
engine/tests/visit/run.sh rom.nds 2 battle,end --shadow     # then the server's copy: the same fingerprints and saves
bun scripts/make-test-save.ts base.sav out.sav --place stornway-field --party 1 --player 1   # a test save
engine/tests/same/run.sh rom.nds field.sav                  # the same game as origin/main (field.sav: --place stornway-field)
```

## Hosting your own server

Everything is in `apps/server/wrangler.jsonc`. It deploys to
`dqix-mmo.louismollick.com` (`routes`): for your own, put your domain there, or
remove it and set `workers_dev` to `true` for
`dqix-mmo.<your-subdomain>.workers.dev`. With a Cloudflare account:

```sh
scripts/setup-toolchain.sh           # once
bunx wrangler login
SHADOW_SLOT= bun run deploy          # one shadow, no slots (SHADOW_SLOT=sN with slots)
cd apps/web && bun e2e/prod.ts rom.nds --site https://your-site.example/   # then check the live site
```

The Visit rooms run in a Worker of their own (`apps/server/wrangler.visits.jsonc`,
deployed first): a running Visit keeps its code across a deploy until it
ends (up to a day), where a deploy of the main Worker would end it. It has
no settings of its own: the main Worker passes it the shadow's address and
secret. On a first install, deploy the main Worker once with `VISIT_ROOM`
bound to its own class (drop `script_name` in `wrangler.jsonc`), so the
Accounts the Visit Worker binds exist; then `bun run deploy` as usual.

Accounts are optional. Without them anyone can join anonymously. To require
sign-in, create a free [Clerk](https://clerk.com) app, then
`bunx wrangler secret put CLERK_SECRET_KEY` (in `apps/server`) and build the
site with `VITE_CLERK_PUBLISHABLE_KEY` set. The ways to sign in
(Discord, Google, an emailed code) are the Clerk app's settings.

Error reports and the Send feedback button are optional too: build the site
with `VITE_POSTHOG_KEY` (a [PostHog](https://posthog.com) project's public
key, US cloud). Without it there are no error reports or Send feedback.

### Hosting the shadow

The shadow (docs/adr/0006) runs on a machine of yours: the image
`ghcr.io/louismollick/dqix-mmo-shadow` (arm64 and amd64, built by
`.github/workflows/shadow-image.yml`; `latest` is main's). It holds no game:
at its first start it builds the game from your ROM into its data folder
(`builds/<engine>`).

```sh
echo "$GITHUB_PAT" | docker login ghcr.io -u louismollick --password-stdin   # a token with read:packages (private repo)
mkdir -p ~/dqix-shadow && cp rom.nds ~/dqix-shadow/rom.nds
docker run -d --name dqix-shadow --restart unless-stopped -p 8790:8790 \
  -v ~/dqix-shadow:/data \
  -e SHADOW_API=https://your-site.example -e SHADOW_SECRET=... -e MAX_SESSIONS=30 \
  ghcr.io/louismollick/dqix-mmo-shadow:latest
curl localhost:8790/health                                                     # {"sessions":0,"visits":0,"max":30}
```

Its log (`docker logs dqix-shadow`) has one line per solo game as it ends: how
long it ran, how many saves the game wrote and the server stored, and why it
ended (`the page's socket closed (1000)` is the page leaving: a reload, a
closed tab, off to a Visit, or saving stopped; any other code, e.g. `1006` a
dropped connection or a tab the phone killed, ends as `..., and it didn't come
back` after the game waited 10 minutes for its page), and one each time a page
came back to its game after its connection dropped.

Pages connect to it directly, so put it behind HTTPS (your reverse proxy, or
a Cloudflare Tunnel) and give the server its address and the same secret:

```sh
bunx wrangler secret put SHADOW_URL      # wss://shadow.your-site.example (local dev: apps/server's dev script sets its own)
bunx wrangler secret put SHADOW_SECRET
```

The server needs both: every game's saves are its copy's (docs/adr/0007),
and no game can be saved without it. The page and the shadow must run the
same engine (a hash of `engine/`'s source): after a change to the engine,
deploy the site and pull the new image together, or games aren't checked
(and not saved) meanwhile, and Visits don't start. `.github/workflows/deploy.yml` does both on
every push to main, with the shadow in slots so no game is cut off
(`SHADOW_SLOT`); without slots, `SHADOW_URL` is the shadow itself. The host's
clock must be right too: it checks each page's clock and DQVC week against
its own. Locally, `bun run dev` runs it from source (`scripts/dev-shadow.sh`).

### Putting a save back

Each Hero keeps one older save, its backup: the first save BACKUP_EVERY_MS
(`apps/server/src/account.ts`) after the last backup moves the previous save
to backup (so after a break it can be much older). A save the game couldn't
resume (wrong size, broken checksums) is refused, so the backup is for a
stored save that is valid but wrong (a bug that cost progress). A game the shadow catches is stopped without touching
the stored save: what it played since then was never stored, and nothing
brings it back. To restore one, give the server an admin secret once (in
`apps/server`; unset, the admin routes answer 403):

```sh
bunx wrangler secret put ADMIN_SECRET
```

Then, with that secret in `ADMIN_SECRET` in your shell (`read -s
ADMIN_SECRET`) and the player's Clerk user id (Clerk dashboard, Users) or
PlayerId (an id with no Heroes lists none):

```sh
A="X-Admin-Secret: $ADMIN_SECRET"; SITE=https://dqix-mmo.louismollick.com
curl -H "$A" $SITE/api/admin/players/user_123
# {"player":"…","heroes":[{"id":"HERO","summary":{"name":"Ann","level":7,…},"updated":…,"backupAt":…,…}]}
curl -X POST -H "$A" $SITE/api/admin/players/user_123/heroes/HERO/restore   # 204; 409: no backup yet
```

The save and the backup trade places, so running it again before the player
plays on undoes it. A game or Visit still playing the Hero can't save over it
(its next save is refused); the player opens the Hero again and plays from
the restored save.

Anything older (a bad save noticed after the next rotation, a deleted Hero)
is Cloudflare's point-in-time recovery: a SQLite-backed Durable Object, as
every one here is, keeps 30 days of history. It rewinds the player's whole
Account object (all their Heroes) to a time, has no dashboard or wrangler
command, and doesn't run locally, so it takes a few lines in `Account` and a
temporary case in `admin()` (`apps/server/src/index.ts`) that calls it,
deployed for the occasion
([docs](https://developers.cloudflare.com/durable-objects/api/sqlite-storage-api/)):

```ts
async rewind(to: number): Promise<void> {
  const undo = await this.ctx.storage.onNextSessionRestoreBookmark(await this.ctx.storage.getBookmarkForTime(to));
  console.warn(`rewound to ${to}; to undo: ${undo}`); // onNextSessionRestoreBookmark(undo)
  this.ctx.abort(); // restarts the object on the old data
}
```

Have the player close the game and wait for any Visit they're on to end
first: a game or Visit that had the Hero before that time gets its lease
back, and could save over the rewind.
