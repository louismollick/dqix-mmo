# DQIX MMO

Play DQIX in your browser with everyone else online. You bring your own ROM;
the game is built from it on your machine, and nothing from the game is ever
uploaded or stored here.

- `engine/`: the game runtime and recompiler, from
  [dqix-enhanced](https://github.com/sackchief/dqix-enhanced) (GPL-3.0), with
  our browser and MMO changes on top.
- `apps/web/`: the website and game client (React, Vite).
- `apps/server/`: the server (a Cloudflare Worker with Durable Objects).
- `packages/protocol/`: the messages between them.
- `CONTEXT.md`: the words we use. `docs/adr/`: decisions and why.

Not affiliated with or endorsed by the game's rights holders.

Licence: GPL-3.0-or-later.

## Status

Works end to end in Chrome (tested with two to four browser profiles against
the local server; never deployed yet):

- Drop your USA ROM: your tab builds the game (about 20 s once, then cached).
- Enhanced by default: upstream's GPU renderer on WebGL2 (sharp 3D at the
  window's resolution, HD text) with its Dynamic Widescreen: the field and
  battles fill a 16:9 or wider window, the game's windows move clear of the
  map, the battle panels sit bottom left; the mouse touches them where they
  show. The switch in the bottom right corner gives Classic, the DS's own
  picture. Without WebGL2, or when the GPU drops the page, the game goes on
  in Classic.
- Ghosts: other players on your Map walk in your game with a nameplate; the
  3 nearest wear their own look.
- Map chat, Party chat, whispers, Hero cards, Parties of up to 4.
- Canvassing: everyone in the Quester's Rest swaps guest cards and treasure maps.
- Visits: the Party leader starts one, members accept, the game's own co-op
  starts by itself, End Visit takes everyone home with what they earned.
  In 16:9 too: every console counts the same wide view as in view.

Known limits:

- USA ROM only; desktop Chrome/Edge (JSPI); Firefox 153+ and Safari 27 untested.
- Own looks only for as many Ghosts as your party leaves character slots free
  (a full party of 4 sees everyone in the Hero's look).
- End Visit waits for every player to walk back to the Quester's Rest 1F; one
  who never does holds the others.
- No Ghosts during a Visit; joining a Visit already running means starting a new one.
- Upstream's widescreen still shows the second DS screen small in a corner
  (map, party), and our panels sit over the game's; menu pages of their own
  are 4:3. Phones: Enhanced's 3D is capped at 4x, not yet tried on a device.

## Developing

You need [bun](https://bun.sh), [uv](https://docs.astral.sh/uv/) and your own ROM.

```sh
bun install && bun run setup        # dependencies, and the ROM guard git hook
scripts/setup-toolchain.sh          # Python + Emscripten into .tools/
scripts/build-toolchain-bundle.sh   # the toolchain bundle, into build/toolchain/
bun run dev                         # web on :5173, server on :8787
bun run check                       # lint, typecheck, tests
```

Open the site and drop your ROM: the game is built in the tab (Pyodide runs
the recompiler, Clang and LLD compiled to WebAssembly compile and link it)
and kept in the browser's storage, so later visits start right away. The
toolchain bundle is everything that build needs except the ROM: no game code,
so it can be hosted. Rebuild it after changing the runtime, the recompiler or
the flags in `scripts/web-env.sh`, and restart `bun run dev`: the site then
builds the game again.

End to end, two browser profiles play against the local server (needs your
ROM and two saves standing in the Quester's Rest; see each script's header):

```sh
cd apps/web
bun e2e/ghosts.ts rom.nds a.sav b.sav     # each sees the other's Ghost walk, in its own look
bun e2e/canvass.ts rom.nds a.sav b.sav    # each canvasses the other
bun e2e/party.ts rom.nds a.sav b.sav      # A invites B, Party chat, a whisper
```

Screenshots of every screen (field, X menu, Equip, dialogue, battle, a
cutscene) in Enhanced at 1920x1080, 1280x720 and an iPhone's size, into
`e2e/layout-*.png` (gitignored); see its header for the saves it needs:

```sh
bun e2e/layout.ts rom.nds qr.sav field.sav pavo.sav [--browser webkit]
```

They expect `bun run dev` on the default ports; with the site elsewhere, set
`APP=http://localhost:5180/` (and start Vite with `DQIX_API` pointing at
`wrangler dev`).

Visits (co-op in one player's world, ADR 0004) start from the Party's
Start Visit: each member is asked, and those who join go to the Visit's own
page (`/?visit=CODE&name=Bobbo`); only the Party's members get into its
Visit room, its leader as the Host. Without accounts, a dev Visit works from
the URL alone: the Host opens `/?visit=CODE&host=1&name=Ann&players=2`,
friends open `/?visit=CODE&name=Bobbo`. Nobody presses anything in the
game: the Visit bot (`engine/runtime/visit_bot.c`) in every console walks
each Hero to Pavo and brings the Guests over behind a loading screen. End
Visit asks everyone back to the Quester's Rest 1F, then sends them home and
saves everyone; a player's save changes only once their game is home and
saved (one whose game doesn't get home in time is told so, and keeps the
save from before the Visit). Each player needs a save past the point where
Pavo opens the Rapportal. The end-to-end test runs one between 2 to 4
browser profiles (`apps/web/e2e/visit.ts`); `party.ts` starts one from the
Party's Start Visit and ends it:

```sh
bun e2e/visit.ts rom.nds host.sav guest.sav [guest.sav ...] [--end]
```

Natively, `DQIX_SESSION=local:N DQIX_VISIT_BOT=1` runs the same bot in N
consoles on one PC (`DQIX_BOTLOG=1` prints what it does, `DQIX_VISIT_LEAVE=frame`
ends the Visit then). For tests: `DQIX_AIR_DEAF=console,from,to` makes a
console deaf to the others (a Guest's bridge fails), `DQIX_POKE=console,frame,address,value`
writes RAM (e.g. a Guest's gold at `020f6d48`), `DQIX_AIRLOG=from,to` traces
every console's radio. See `docs/spikes/visit-ending.md`.

`scripts/build-engine-web.sh rom.nds` builds the same engine natively with
emsdk (into `engine/build/web/`, gitignored), for debugging the engine
outside the browser.

## Hosting your own server

Everything is in `apps/server/wrangler.jsonc`. With a Cloudflare account:

```sh
scripts/setup-toolchain.sh           # once
bunx wrangler login
bun run deploy                       # toolchain bundle to R2, then the site, the Worker and Durable Objects
```

Accounts are optional. Without them anyone can join anonymously. To require
sign-in, create a free [Clerk](https://clerk.com) app, then
`bunx wrangler secret put CLERK_SECRET_KEY` (in `apps/server`) and build the
site with `VITE_CLERK_PUBLISHABLE_KEY` set.
