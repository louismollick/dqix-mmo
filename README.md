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
