# DQIX MMO

A development build of an online DQIX. Bun runs the C++ game on the server. A browser worker draws the game and reads the player's own USA ROM. The player can close the page and return to the same Hero. Solo play also requires a connection.

This is an unofficial fan project with no connection to the game's makers. It contains no ROM, save, artwork or music. You need your own copy of the game.

**Keep this build on loopback.** The client build excludes game code. The browser rebuilds tiles, palettes, textures and meshes from local files and drawing commands. An unrecognized image stops the session. Untested screens can still trigger this, and other display commands and text still need review. The game links with checks for missing calls and unknown table entries. Replaced and unused callbacks are listed in `game/build/cleared-pointers.txt`. Story and postgame compatibility remain unverified. Keep all accounts, saves and databases separate from the live service.

## Run locally

Use Bun 1.4.5, Python 3 and the LLVM and Binaryen tools from Emscripten. Set `LLVM_BIN` to the directory containing `clang`, `wasm-ld` and `wasm-opt`. Run from the repository root.

```sh
bun install --frozen-lockfile
bun run setup
bun game/tools/build.ts --debug
bun run --cwd client build
```

The operator supplies a local USA ROM for the server's data tables. Choose a new database for each incompatible build. A local copy of the landing illustration is optional. Set `DQIX_ILLUSTRATION` to its absolute path to serve it at runtime.

```sh
umask 077
mkdir -p local
export DQIX_ROM="$PWD/rom/dqix.nds"
export DQIX_DB="$PWD/local/preview.sqlite"
bun server/src/provision.ts
bun server/src/main.ts
```

Provisioning prints a private sign-in code. Run it once per test account, optionally passing a local 64 KiB save path as its only argument. Keep the code out of logs. Open http://127.0.0.1:8080, select a matching ROM or zip and enter the code. The browser validates the file locally and keeps it in origin-private storage when available. If private browsing blocks storage, select the unzipped ROM again after a reload to resume your Hero. Clearing site data removes the local ROM and sign-in cookie. The server keeps the Heroes.

To enable DQVC, set `DQIX_SHOP` to an external JSON file with 52 weekly sales, starting on the Friday of 16 July 2010 at 08:00 UTC. Each sale contains at least six distinct `[item ID, quantity, price]` rows. Keep this numeric schedule outside Git. Changing it changes the checkpoint version. Without a schedule, the preview has no weekly refresh.

For the optional Japanese reader, set `DQIX_DICTIONARIES` to a directory outside the checkout. Place Yomitan-format releases of Jitendex, English KANJIDIC, JPDB v2.2 kana frequency and JPDB Kanji there as `0.zip` through `3.zip`, in that order. The server requires sign-in for these four downloads. Review the dictionary terms before offering them to other people.

## Local browser checks

Build the game and client first. Set `DQIX_ROM` and `DQIX_PARTY_SAVES` to absolute paths outside Git. These checks use the single-Hero church saves from the multiplayer tests. Put `f0.sav` and `f1.sav` together in Western Stornway with different names and access to Visits. Use `t0.sav` for a Hero in Stornway town with room to walk left. The capacity test also uses `f2.sav` and `f3.sav` with three or more players.

```sh
e2e/node_modules/.bin/playwright-core install chromium webkit
bun run e2e
E2E_BROWSER=webkit bun run e2e
```

Each scenario runs a separate loopback server and temporary database. The six cases cover creation, solo combat, recovery, chat, a two-player Visit and phone controls. Recovery kills the server with a menu open, then tests the downloaded save in a second account. Set `E2E_SHOTS` to a private directory outside the checkout for local inspection. WebKit and phone-sized windows are useful compatibility checks. Test on hardware before drawing conclusions about phone performance.

Run benchmarks separately on an otherwise idle machine.

```sh
bun e2e/performance.ts 0
bun e2e/performance.ts 80
bun e2e/capacity.ts 4 75
```

The Chromium benchmark samples the game canvas during field play, walking, menus and a battle. The argument adds fixed round-trip delay in milliseconds to game messages. Key timings end at the first animation frame observing a changed minimap or the menu border appearing or disappearing in the captured picture. Capture adds overhead. Network jitter, packet loss and physical display latency are outside this measurement.

The capacity test takes a player count (1 to 8), sample length in seconds and optionally a machine price in USD per hour. It runs separate Heroes on the same server through local WebSockets, with no browser. Compare the slowest player's update rate with the target and check server CPU and peak sampled memory. On Linux, `ps` rounds cumulative CPU time to whole seconds, so use longer samples. The price per player assumes constant occupancy and excludes bandwidth and storage.

## Play

Use WASD or the arrows to walk, Enter to confirm, Escape to go back and Tab for the menu. N toggles the minimap. The game also accepts a standard gamepad and has touch controls. Open Controls with **?** or the on-screen button for the full button list, Enhanced or Classic display and battery saver. The saver limits the browser to 30 presentations per second. Simulation stays at full speed. The chosen native language applies when a game first boots. Changing it leaves running Heroes and reconnects in their original language.

For an English game, load a local language file under Controls and re-enter the game. Recognised labels and complete dialogue pages use that file. Unrecognised text stays in English. For Japanese, install the four dictionaries under Controls, then open the book in Enhanced display. Lookups and recent dialogue stay in the browser. The reader releases your controls while the online game continues. To add cards to a local AnkiConnect instance, import your Yomitan settings and choose Add to Anki on a word. A card template may include a screenshot of the current page. Remote Anki servers and external audio sources are disabled.

A new Hero can skip the opening dialogue and scenes before and after the first battle. You can also skip the first offering at the tree and the first solo descent to Angel Falls once you confirm each choice in the game. Press Tab, use the menu button or click Skip to bring up the confirmation. The battle itself stays playable. The server runs the story events and commits the jump only when it reaches the battle or returns control at the expected destination.

Press T for chat. Nearby lists other Heroes on the map. Ghosts show them in the field. Select a visible Hero’s name or your own party portrait for a Hero card. Progress shows the last complete save. Other Heroes’ cards show map totals only. Your own card includes individual maps and the Registry. Cards close when the Hero leaves the map or becomes hidden. Friends and Privacy let you exchange codes, restrict visibility, mute, block and report. Reports stay in the local database. Whisper with `/w Name message`. Use `/invite Name` or `/visit Name` to request a Visit. For this build, both Heroes need a church save, access to Pavo in Stornway, the same chapter and control in the field. The host needs a free party slot. Disconnecting keeps the seat. Use Leave visit or End visit in the field to return home. In ordinary field battles with all visiting Heroes together and no companions, once everyone online has chosen, you may continue one turn without the offline Heroes. They stay in the fight and see their own results on return. Other battles and prompts can still require everyone to reconnect. DS Wi-Fi setup and adventure log uploads are unavailable. With a private stock schedule, Sellma opens the shop directly. The server rotates six entries from the weekly sale, so individual items can differ from the old draw. Visits use the host’s shop until everyone goes home.

At the Quester’s Rest, two solo Heroes in the same room automatically exchange guest cards when both can move, see and hear each other. Check the guestbook at Erinn’s desk. A card can include the first cleared treasure map and a greeting. Birth date, age and home region stay private. The server filters greetings like chat, but disguised personal details can still get through. Cards stay in the recipient’s save. A full guestbook keeps all 30 guests until you make room. Sending a guest home stops that Hero from checking back in automatically.

The server checkpoints every session for exact reconnects. **Download** exports a separate game save. Solo play makes a Quick Save in the first controllable field for a new Hero and about once per minute of play thereafter. It keeps the church log intact. Menus, battles, Visits and temporarily separated party members can delay the next export, so the file can predate the online position. Collection and the Adventure log title also use this save. Rare and Legendary first discoveries and clears appear in chat when saved, subject to privacy settings. The Adventure log keeps the last field portrait in the current browser only. Keep both the database and matching server build when preserving a session. An incompatible checkpoint refuses to open.

### Changing server builds

Keep the old build, its configuration and its database together. Stop the preview and keep it stopped while making both copies. Use a new directory for each command. On the old build, with its original ROM and shop settings, run

```sh
bun server/tools/upgrade.ts prepare "$DQIX_DB" local/staged
```

Preparation replays each active checkpoint up to its last committed input and writes a fresh Quick Save. If a Hero is in a Visit, a menu, a battle or another unsafe state, return to the original build and let the player finish and reach a controllable field. Restart preparation after stopping the server again. Never serve the staging database.

On the replacement build, with its intended settings, run

```sh
bun server/tools/upgrade.ts finish local/staged/pending.sqlite local/next
```

The new build boots every transferred Hero and checks the map, position, party, story flags, equipment, items and gold. On success, use `local/next/preview.sqlite` as `DQIX_DB`. Heroes resume from the field with the language selected at their next boot. On failure keep using the old database and build. Never run both copies as active servers.

See [game terms](CONTEXT.md), [development checks](AGENTS.md) and [decisions](docs/adr).

## License

The server, client, packages, `game/host` and `game/tools` are [GPL-3.0-or-later](LICENSE), as the Yomitan packages in the reader require. The movie code tables follow the MIT-licensed [mobiclip](packages/movie/LICENSE-MOBICLIP) crate.

`game/src`, `game/include` and `game/config` come from a public decompilation. [game/UPSTREAM](game/UPSTREAM) records the revision and [game/LICENSE](game/LICENSE) is the notice its authors ship. That notice covers their work. It cannot grant rights to the original game, which belong to its owners.
