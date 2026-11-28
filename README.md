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
scripts/build-engine-web.sh rom.nds # the browser engine from your ROM, into apps/web/game-build/
bun run dev                         # web on :5173, server on :8787
bun run check                       # lint, typecheck, tests
```

Until the in-browser build lands, the web app plays the engine you built
with `build-engine-web.sh`. That build is the game's code: it is gitignored
and kept out of `public/`, so it never gets committed or deployed.

## Hosting your own server

Everything is in `apps/server/wrangler.jsonc`. With a Cloudflare account:

```sh
bunx wrangler login
bun run deploy                       # builds the site, creates the Worker and Durable Objects
```

Accounts are optional. Without them anyone can join anonymously. To require
sign-in, create a free [Clerk](https://clerk.com) app, then
`bunx wrangler secret put CLERK_SECRET_KEY` (in `apps/server`) and build the
site with `VITE_CLERK_PUBLISHABLE_KEY` set.
