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

They expect `bun run dev` on the default ports; with the site elsewhere, set
`APP=http://localhost:5180/` (and start Vite with `DQIX_API` pointing at
`wrangler dev`).

Visits (co-op in one player's world, ADR 0004) start from the URL for now:
the Host opens `/?visit=CODE&host=1&name=Ann`, friends open `/?visit=CODE`,
and the Host presses Start once everyone is listed. Each needs a save. The
end-to-end test runs one between two browser profiles: see
`apps/web/e2e/visit.ts`.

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
