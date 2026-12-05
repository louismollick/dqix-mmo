# DQIX MMO

Play DQIX in your browser with everyone else online. You bring your own ROM;
the game is built from it on your machine, and nothing from your ROM is ever
uploaded or stored here.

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

## Status

Works end to end in Chrome (tested with two to four browser profiles against
the local server, and deployed from main, `.github/workflows/deploy.yml`):

- The first visit's page (apps/web/src/ui/RomPicker.tsx) says what we added,
  with three screenshots, shows who's playing right now (when anyone is),
  and takes the USA ROM (choose it, or drop it on): your tab builds the game
  (about 16 s on a desktop, once, then cached;
  docs/spikes/first-build-time.md). Then the game's own title screen runs
  from your ROM (ui/GameView.tsx), with sign-in over it (with accounts),
  then your Heroes over it.
- Your Heroes live on the server, up to 4 per account: pick one (or start a
  new one in one click, download one), and its save goes into that running
  game as if it had been on the card all along, so nothing reloads. The page
  then presses through the game's own title for you, under black (A: its
  menu's Continue, or a quick save's messages; Create for a New Hero), so
  you land in the field or in character creation, never on its menu
  (ui/GameView.tsx, game/title.ts). The same from `/?hero=ID`. It saves on the server as the game saves, so any device
  continues it. Every Hero starts as a new game: no .sav can be brought in,
  and a Hero that never saved is the New Hero slot (never a second one). One
  device plays a Hero at a time: the one that opened it last. The list shows
  each Hero as last seen playing, in their outfit: the page takes a picture
  of them (from the engine's own idea of where they stand, ghost.c
  g_hero_box) once they can walk, then after a save at most every 2 minutes.
- Auto-save: the game's own Quick Save, made by the engine without its menu
  on every new map, after every battle and every 5 minutes while you're free
  to walk (engine/runtime/autosave.c), from the prologue on. The title
  resumes it as the original does ("Load quick save data"). Starting or
  joining a Visit makes one first, so nothing since the last save is lost; a
  Visit needs a church save (none in the prologue).
- Fast text: every message shows 8 times faster than on the DS
  (one line in engine/patches.txt, so the shadow runs it too).
- Enhanced by default: upstream's GPU renderer on WebGL2 (sharp 3D at the
  window's resolution, HD text) with its Dynamic Widescreen: the field and
  battles fill a 16:9 or wider window, the game's windows move clear of our
  HUD; the mouse touches them where they show. The Controls panel (? or the
  chat box's ? button) has the display setting: Classic is the DS's own
  picture. Without WebGL2, or when the GPU
  drops the page, the game goes on in Classic.
- Our HUD instead of the second DS screen, in the game's own look (its
  windows, its HD text fonts, its hand cursor; Tailwind, apps/web/src/ui/kit.tsx):
  the party's Status window top left (HP, MP, level from the game; in
  battles the cursor on the one choosing commands, the game's command
  window docked bottom centre) and asks waiting for an answer top centre;
  a minimap (the game's own map round the Hero, a dot for everyone on
  your Map; N hides it) and who's here top right, under the game's own place
  name plate; chat bottom left. It makes way while someone talks, in
  cutscenes and on the game's menu screens, and never covers one of the
  game's windows (in Classic: the DS pictures).
- One screen, like a desktop game: the second DS screen is never shown
  whole. Two-page menus (Equip, Attributes, records, an item's list and its
  card, the quest list, treasure maps, the canvass map pick, the story so
  far, character creation) show both pages side by side in one panel over
  the dimmed world; the mouse touches the right page. Cutscenes fill the
  window with the scene; a movie or a 2D story screen shows its own screen
  alone (both stacked if it spans both; the opening movie, never the
  title's START beside it);
  fades keep the layout before them. A new character's name is typed on the
  keyboard.
- Ghosts: other players on your Map walk in your game with a nameplate, each
  in their Hero's own gear, whatever the size of your party (each look is
  built a second or so after they arrive; until then they show as your Hero).
- Map chat, whispers, Hero cards (Visit, Invite, Whisper).
- Canvassing: everyone in the Quester's Rest swaps guest cards and treasure maps.
- DQVC: Sellma's shop at the Quester's Rest, over the game's own Wi-Fi to the
  server built into the engine (engine/runtime/wfc.c). Its stock changes every
  Friday at 08:00 UTC, as the original's did, and the week is the server's
  (packages/protocol/src/dqvc.ts), so everyone shops in the same sale; the Hero
  list says when it changes. Only DQVC: the downloadable quests and news are
  Nintendo's files, which the site doesn't serve.
- Visits: on someone's Hero card, Visit asks to visit their world and
  Invite asks them to yours, as in the original's "Visit another world" and
  "Invite friends from other worlds"; a yes takes both to the Host's waiting
  room, where more can be let in until the Host presses Start. The game's
  own co-op then starts by itself, and End the party's Visit takes everyone
  home with what they earned.
  The Host keeps the companions the Guests leave room for (Guests come
  alone, as in the original). When the Host was in a town or a field,
  everyone meets on the Host's spot; afterwards each player is back on
  their own spot from before the Visit (as a quick save), except a Host
  whose story moved on during it, and from a grotto. Someone who asks once
  it plays: the Host can still let them in ("Allow Cid into your world?"),
  and the Visit restarts with them (everyone ends, stores, and goes straight
  on to the new one, about 35 s with 2 players).
  A player whose tab closes or stalls once the Visit has started doesn't end
  it: the others' PCs play that console home and store its save for that
  player's Hero (who sees "Your Visit is still saving" if they reload
  meanwhile). A Guest can also leave alone (Leave the Visit): back to the
  Quester's Rest 1F, then home through Pavo and saved (about 45 s, at the
  DS's pace), while the others play on; the Host leaves by ending it.
  In 16:9 too: every console counts the same wide view as in view. A Visit
  has the same HUD and one-screen rule, from the player's own console: the
  party's cards, the minimap with a dot for each other player, Visit chat.
- The Shadow (when the server has one, docs/adr/0006): while a Hero is played
  solo, the server's own copy of the game runs the same session from the
  page's journal (each frame's buttons and touch, the Ghosts, quick saves and
  guest cards), and the Hero's saves are the ones that copy writes. A Visit
  too: the server's copy runs every console of it from the buttons the Visit
  room relays, and stores each player's save once they're home. A game whose
  memory stops matching it (a cheat: a save editor, a memory edit) is caught
  within seconds: the page says so, and the Hero goes back to its last
  checked save (on a Visit, the others play on and take that player's
  console home). Each Hero's save says where it came from (the Hero list's
  `source`: shadow, or page on a server without one). The deployed server
  always has a shadow, so every save there is the server's copy's.

Known limits:

- USA ROM only; desktop Chrome/Edge (JSPI); Firefox 153+ and Safari 27 untested.
- End Visit takes every player back to the Quester's Rest 1F once they're
  out of battles and menus; one who never is holds the others.
- No Ghosts during a Visit; joining a Visit already running restarts it (a
  full ending, then a full start).
- A game keeps the DQVC week it started with: one played across Friday's
  restock gets the new stock once it's reloaded (a Visit: once it starts again).
- Phones: Enhanced's 3D is capped at 4x, not yet tried on a device.
- A shadowed game's widescreen counts a 16:9 view as in view, as a Visit's;
  its saves stop if the shadow host is down or full, or the connection to it
  drops (a reload goes on from the last stored save). A Visit doesn't start
  when the shadow host is down, full or on another engine, and one whose
  shadow stops ends.
  A tab hidden for 10 minutes or more may be let go when the shadow host is
  full (its page then says it lost the connection).
- The HUD is part of the one-screen plan's design, not all of it yet: no
  orders on the battle cards ("Follow Orders"), the gold is still the game's
  own window (in the X menu), no Battle tab in the chat (battle messages are
  3D text). Character creation's choices are the game's own pages in the
  panel (only the name is typed).
- Not yet checked against the one-screen rule (not reached in tests): shops,
  the bank, Alltrades Abbey's vocation change, grottoes, a level up, a party
  wipe-out, DQVC's list, the ending, a movie over both screens. (The church
  and DQVC's own screen follow it.)

## Developing

You need [bun](https://bun.sh), [uv](https://docs.astral.sh/uv/) and your own ROM.

```sh
bun install && bun run setup        # dependencies, and the ROM guard git hook
scripts/setup-toolchain.sh          # Python + Emscripten into .tools/
scripts/build-toolchain-bundle.sh   # the toolchain bundle, into build/toolchain/ (needs `gh` signed in)
bun run dev                         # web on :5173, server on :8787, its shadow host on :8790 (needs rom/dqix.nds: AGENTS.md)
bun run check                       # lint, typecheck, tests
```

Open the site and drop your ROM: the game is built in the tab (Pyodide runs
the recompiler, Clang and LLD compiled to WebAssembly compile and link it)
and kept in the browser's storage, so later visits start right away. The
toolchain bundle is everything that build needs except the ROM: no game code,
so it can be hosted. Its clang.wasm is ours, built for speed by
`scripts/build-clang-wasi.sh` and downloaded from this repo's release. Rebuild it after changing the runtime, the recompiler or
the flags in `scripts/web-env.sh` (the dev server refuses an older one and
restarts on its own), and restart `bun run dev` for its shadow host: the site
then builds the game again.

Without accounts (no Clerk key), each tab is its own anonymous player, and
its Heroes on the local server last as long as the tab. `/?hero=ID` opens a
Hero directly.

Visits (co-op in one player's world, ADR 0004) start from an ask answered
yes: both go to the Visit's own page (`/?visit=CODE&name=Bobbo&hero=ID`); only
the players let in get into its Visit room, the one whose world it is as the
Host, who presses Start. Without accounts, a dev Visit works from
the URL alone: the Host opens `/?visit=CODE&host=1&name=Ann&players=2`,
friends open `/?visit=CODE&name=Bobbo` (each picks a Hero first). Nobody presses anything in the
game: the Visit bot (`engine/runtime/visit_bot.c`) in every console walks
each Hero to Pavo and brings the Guests over behind a loading screen. Ending
the Visit takes everyone back to the Quester's Rest 1F (each once they're out of
battles and menus), then sends them home and
saves everyone; a player's save changes only once their game is home and
saved (one whose game doesn't get home in time is told so, and keeps the
save from before the Visit). Each player needs a save past the point where
Pavo opens the Rapportal.

`scripts/build-engine-web.sh rom.nds` builds the same engine natively with
emsdk (into `engine/build/web/`, gitignored), for debugging the engine
outside the browser.

## Testing

| Changed                                                | Run                                                       | Takes   |
| ------------------------------------------------------ | --------------------------------------------------------- | ------- |
| the engine: runtime, recompiler, Visit bot             | `engine/tests/visit/run.sh` (native, headless)            | 15-40 s |
| auto-save                                              | `engine/tests/autosave/run.sh rom.nds field.sav`          | 30 s    |
| the journal, the shadow                                | `engine/tests/shadow/run.sh rom.nds field.sav`            | 40 s    |
| a Visit's shadow (`DQIX_SESSION=shadow:N`)             | `engine/tests/visit/run.sh rom.nds 2 battle,end --shadow` | 45 s    |
| the site's wiring: pages, server, a Worker per console | `apps/web/e2e/*.ts` (browser profiles)                    | 10-40 s |
| anything                                               | `bun run check` (lint, types, unit tests)                 |         |

Your ROM and a base save go in `rom/` at the main checkout's top (gitignored,
and worktrees use the same one): `rom/dqix.nds`, the USA ROM, and
`rom/base.sav`, a save past Pavo's Rapportal (DQIX/editor's demo save does).
With them, `git push` runs the native tests first when the push changes the
engine, the shadow, the protocol or the harness (`.githooks/pre-push`, about
2 minutes; `bun run setup` once per clone turns the hooks on), so nothing
from the game leaves this machine. CI runs what needs no ROM: `bun run
check`, the recompiler's semantic test and the relay's TLS test; a push to
main deploys only once they pass.

Test engine changes natively: the native harness runs N consoles of a Visit
headless and uncapped on this PC (`DQIX_SESSION=local:N`, one thread per
console, the Visit bot in each), from test saves it makes out of one base
save. It checks that every Guest arrived, plays a scenario on every console
from the same frame, and with `end` that End Visit saved everyone. It builds
`engine/build/native/` first (make -j6; gitignored, it is the game's code).

```sh
export DQIX_TEST_SAVE=base.sav                     # your save past Pavo's Rapportal; never in git
engine/tests/visit/run.sh rom.nds 2                # 2 consoles arrive: about 17 s
engine/tests/visit/run.sh rom.nds 4                # 4 consoles: about 24 s
engine/tests/visit/run.sh rom.nds 2 battle         # the Host fights on a field in the Visit: about 26 s
engine/tests/visit/run.sh rom.nds 4 battle,end     # then End Visit: everyone home and saved, about 51 s
engine/tests/visit/run.sh rom.nds 2 walk,menu,end --twice   # twice from the same start: every fingerprint must agree
engine/tests/visit/run.sh rom.nds 2 battle,end --shadow     # then the server's copy of it: the same fingerprints and saves
```

Scenarios are `walk`, `menu`, `battle` and `end`, one after the other, or
steps in `DQIX_VISIT_TEST`'s syntax (`engine/runtime/visit_test.c`, e.g.
`"0:RIGHT:60@1;100:battle@0"`). `--twice` runs it again and compares every
fingerprint (main RAM, every 120 frames, every console): what lockstep
needs from every PC. `--ref hashes.txt` compares with an earlier run, and
`--after N` keeps it running so `e2e/visit.ts --native` can compare the
browser with it (they agree). Every console culls at the app's 16:9 wide
side, 43 (`--wide S` for another, 0 for the DS's own view). Times are on an M4 Pro; see
`scripts/visit-test.ts` for the rest.

`scripts/make-test-save.ts` writes the test saves (the place, party size,
Hero name and player ID, both slots sealed); keep them out of git too:

```sh
bun scripts/make-test-save.ts base.sav out.sav --place stornway-field --party 1 --player 1
```

The browser tests play against a stack of their own, never `bun run dev`'s:
`bun e2e/run.ts <script> [its arguments]` starts `vite`, the server and its
shadow host on other ports, runs the script and stops them (`APP=URL bun
e2e/<script>.ts` uses a stack already running). They need your ROM and saves
standing in the Quester's Rest; see each script's header. Each player is a
new anonymous account whose Hero the script makes from its save:

```sh
cd apps/web   # each line: bun e2e/run.ts <script> ..., e.g. bun e2e/run.ts heroes rom.nds a.sav
bun e2e/run.ts build-time rom.nds [--phone]   # the first visit's build, timed phase by phase, and its peak memory
bun e2e/run.ts heroes rom.nds a.sav           # the Hero list: a Hero with a save, play it, a reload goes back in
bun e2e/run.ts ghosts rom.nds a.sav b.sav [c.sav [d.sav]]   # each sees the others' Ghosts walk, in their own looks (any party size)
bun e2e/run.ts canvass rom.nds a.sav b.sav    # each canvasses the other
bun e2e/run.ts dqvc rom.nds qr-adenine.sav    # Sellma, Connect, this week's stock, a purchase (and the shadow follows it)
bun e2e/run.ts collection rom.nds a.sav b.sav # A's title on the Hero list, nameplate and card; its Progress page
bun e2e/run.ts invite rom.nds a.sav b.sav      # A invites B from the nameplate, a whisper; the Host's Start, Visit chat, End
bun e2e/run.ts invite rom.nds a.sav b.sav --restart   # a third player asks mid-Visit, A allows: both go straight on to the new one
bun e2e/run.ts invite rom.nds a.sav b.sav --crash     # B's tab closes mid-Visit: A's PC plays B home and stores B's save
bun e2e/run.ts visit rom.nds host.sav guest.sav [guest.sav ...] [--end]   # a Visit of 2 to 4
bun e2e/run.ts visit rom.nds host.sav guest.sav --hud   # a Visit's HUD and layout: the field, the X menu, a battle
bun e2e/run.ts visit-shadow rom.nds host.sav guest.sav  # a Visit on the server's copy: the Guest's loot saved by it; a cheat caught
bun e2e/run.ts layout rom.nds qr.sav field.sav pavo.sav [--browser webkit] # every screen in Enhanced, desktop and phone sizes
bun e2e/run.ts controls rom.nds save.sav      # keyboard and controller: walking, menus, the Controls panel
bun e2e/run.ts touch rom.nds save.sav         # a phone's on-screen buttons
bun e2e/run.ts language rom.nds save.sav <language file> <out dir> <input> <frame,...>   # a language file drawn over the game
bun e2e/run.ts registry rom.nds a.sav b.sav   # the treasure-map registry: who found a grotto first
bun e2e/run.ts shadow rom.nds a.sav [b.sav]   # solo games on the server's copy; a cheat caught
bun e2e/run.ts first-frame rom.nds [--hero]   # a returning player's cold start to the first frame
bun e2e/run.ts bench rom.nds field.sav [--display classic] [--size phone] [--label before]   # how much of the computer the game takes
```

`e2e/bench.ts` measures the game's cost in a real Chrome window on the real
GPU (`--headless` for software GL), the same game frame by frame every run:
a save in the field (`make-test-save.ts --place stornway-field`), the pinned
clock and a fixed script, 600 engine frames each standing in the field, in
the X menu, walking a square and in a battle, then cold starts
(`e2e/first-frame.ts`). It runs a profiled run, then 5 measured ones (each a
fresh Chrome; `--runs n`), and prints each measure's median, min..max and
spread: the main thread's busy share and its time per frame (in the
engine's wasm, the page's own frame work, other tasks), frame pacing
against the DS's 59.83 fps, CPU and memory of Chrome's renderer, GPU and
browser processes, energy impact, the GPU's busy share, the JS heap and
wasm memory, and each scenario's functions by self time. It writes
`e2e/bench/<date>-<commit>-<display>-<size>.json` (gitignored; a folder of
the same name holds each scenario's DS screens and `.cpuprofile` for
DevTools). To compare a change, run it before and after on the same machine
with little else running, then:

```sh
bun e2e/bench-compare.ts e2e/bench/<before>.json e2e/bench/<after>.json [--all]
```

It flags a measure as worse or better only when every run of one side is
beyond every run of the other and the medians differ by more than 1% and
the measure's floor, and says when the two ran differently (machine,
Chrome, GL renderer, save, display rate). Two results of the same commit
show how noisy this machine is: on an M4 Pro with other programs at a load
of 5 to 10, their medians agreed within 2.5% and nothing was flagged, while
0.25 ms more page work per frame (about 6% of the main thread's) was. Cold
start compiles the game's wasm on several cores, so it shifts with the
machine's load (up to 30% between two such results): compare it on a quiet
machine.

`e2e/layout.ts` saves a screenshot of every kind of screen (field, menus,
two-page menus, dialogue, battle, cutscenes, the inn's night, a new game
from the opening movie to the Observatory, its name typed) at 1920x1080 and
an iPhone's size into `e2e/layout-*.png` (gitignored), and checks for each
what the window shows (the engine's layout mode: the second DS screen only
in a two-page panel or a movie over both) and that no part of the HUD
covers one of the game's windows; at 1280x720 it checks the display
setting (Classic and back) and a lost WebGL context. The game runs unpaced and stops at
each frame a screenshot needs (`?fast`, dev only). `--runs equip,items`
runs some; `--classic-crc` writes every frame's checksum in Classic, to
compare with a native software build (`DQIX_CRC`). A change players can see:
screenshots before and after it, side by side with what differs in red,
`bun e2e/compare.ts <before dir> <after dir>` (its header says how). An
engine change reaches the dev server's page through the toolchain bundle:
`scripts/build-toolchain-bundle.sh`, then restart `vite` (it reads the
bundle's version once).

Each player's browser profile is kept in `~/.cache/dqix-mmo-e2e/` (outside the repo: it holds the ROM), so the
game is built in the tab once (`FRESH=1` starts them empty, `E2E_CORES=n`
caps each tab's build at n compilers). `PREBUILT=1` skips that build (rebuild it with `scripts/build-engine-web.sh` after engine changes, or the e2es test old code): the
Vite dev server (never a production build) serves the engine
`scripts/build-engine-web.sh` made, the same engine. `BOOTSKIP=1` runs
power-on to the title's menu unseen and unpaced (`DQIX_BOOTSKIP`). With the
site elsewhere, set `APP=http://localhost:5180/` (and start Vite with
`DQIX_API` pointing at `wrangler dev`).

`e2e/visit.ts` with 2 players went from 84 s (fresh profiles, each tab
building the game) to 36 s (`PREBUILT=1`, or a profile's second run), 28 s
with `--fast`; `e2e/canvass.ts` from 32 s to 12 s with `BOOTSKIP=1`.

Natively, `DQIX_SESSION=local:N DQIX_VISIT_BOT=1` runs the same bot in N
consoles on one PC (`DQIX_BOTLOG=1` prints what it does, `DQIX_VISIT_LEAVE=frame`
ends the Visit then). For tests: `DQIX_AIR_DEAF=console,from,to` makes a
console deaf to the others (a Guest's bridge fails), `DQIX_POKE=console,frame,address,value`
writes RAM (e.g. a Guest's gold at `020f6d48`), `DQIX_AIRLOG=from,to` traces
every console's radio. See `docs/spikes/visit-ending.md`.

## Hosting your own server

Everything is in `apps/server/wrangler.jsonc`. It deploys to
`dqix-mmo.louismollick.com` (`routes`): for your own, put your domain there, or
remove it and set `workers_dev` to `true` for
`dqix-mmo.<your-subdomain>.workers.dev`. With a Cloudflare account:

```sh
scripts/setup-toolchain.sh           # once
bunx wrangler login
bun run deploy                       # toolchain bundle to R2, then the site, the Workers and Durable Objects
```

After a deploy, check the live site as a player would (signed out, your ROM,
a browser profile of its own; it writes nothing to the server): the first
visit builds or relinks the game, a reload runs it again, and both must
draw moving frames with no page or WebGL error.

```sh
cd apps/web && bun e2e/prod.ts rom.nds [--site URL] [--headed] [--fresh]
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
key, US cloud). Without it the site sends nothing anywhere.

### Hosting the shadow

The shadow (docs/adr/0006) runs on a machine of yours: the image
`ghcr.io/louismollick/dqix-mmo-shadow` (arm64 and amd64, built by
`.github/workflows/shadow-image.yml`; `latest` is main's). It holds no game:
at its first start it builds the game from your ROM (about 30 s on 12 cores,
a few minutes on 2) into its data folder (`builds/<engine>`). Each solo player online takes about
5% of an ARM VPS core and 10 MB; a Visit takes that for each of its players
(`MAX_SESSIONS` counts consoles), and the game's library on disk for each
console besides the Host's while it plays (about 50 MB each).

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
ended (`the page's socket closed (1001)` is a reload or a closed tab, `1006` a
dropped connection).

Pages connect to it directly, so put it behind HTTPS (your reverse proxy, or
a Cloudflare Tunnel) and give the server its address and the same secret:

```sh
bunx wrangler secret put SHADOW_URL      # wss://shadow.your-site.example (local dev: apps/server's dev script sets its own)
bunx wrangler secret put SHADOW_SECRET
```

The server needs both: every game's saves are its copy's (docs/adr/0007),
and no game can be saved without it. The page and the shadow must run the same engine (a
hash of `engine/`'s source): after a change to the engine, deploy the site and
pull the new image together, or games aren't checked (and not saved)
meanwhile, and Visits don't start. `.github/workflows/deploy.yml` does both on
every push to main, without kicking anyone: on the operator's server the
shadow runs in slots (`SLOT=s1`..`s4`, each behind `/<slot>/`), the new image
starts in a free one while the old keeps serving, the Worker goes out naming
it (`SHADOW_SLOT`, so `SHADOW_URL/<slot>` and tickets for that slot only), and
the older slots drain: they serve the games on them until those end, then
exit (SIGTERM). Without a slot (local dev, a single host), `SHADOW_URL` is the
shadow itself. The
host's clock must be right too: it checks each page's clock and DQVC week
against its own. The Visit rooms connect to it too (the slot of the site version that
opened them, with the secret). Locally, `bun run dev` runs it from source (`scripts/dev-shadow.sh`).

### Putting a save back

Each Hero keeps one older save, its backup: the first save after an hour
moves the one it replaces there, so while the Hero is played the backup is
up to about an hour older than its save (after a break, as old as the save
before it). A save the game couldn't resume (wrong size, broken checksums) is
refused, so the backup is for a stored save that is valid but wrong (a bug
that cost progress). A game the shadow catches is stopped without touching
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
