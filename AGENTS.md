# Working on DQIX MMO

- This repository is public. Never commit or post ROMs, saves, or anything extracted from the game (art, text, tables, music, screenshots). The commit hook from `bun run setup` catches files, not copied text.
- Client code must not import from `game/` or `server/`, and its source maps stay off. Game code and tables stay on the server.
- After a C++ change, also test the checked build. It stops at memory the DS and WebAssembly read differently:

  ```sh
  bun game/tools/build.ts --checked --debug
  DQIX_BUILD="$PWD/game/build/checked" bun run check --timeout 600000
  ```
- Run `bun run check` with private inputs (see the README). Only use `bun run check --public` to skip private comparisons.
