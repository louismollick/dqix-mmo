# Working on DQIX MMO

- This repository is public. Never commit or post ROMs, saves, or anything extracted from the game (art, text, tables, music, screenshots). The commit hook from `bun run setup` catches files, not copied text.
- Client code must not import from `game/` or `server/`, and its source maps stay off. Game code and tables stay on the server.
- After a C++ change, also test the checked build. It stops at memory the DS and WebAssembly read differently:

  ```sh
  bun game/tools/build.ts --checked --debug
  DQIX_BUILD="$PWD/game/build/checked" bun test --timeout 600000
  ```
- Tests skip silently when their private fixtures (`DQIX_*`, see the README) are missing. Check the skipped count.
