# DQIX MMO

A development build of an online DQIX. Bun runs the C++ game on the server. A browser worker draws the game and reads the player's own USA ROM. The player can close the page and return to the same Hero. Solo play also requires a connection.

This is an unofficial fan project with no connection to the game's makers. It contains no ROM, save, artwork or music. You need your own copy of the game.

**Keep local builds on loopback.** The client build excludes game code. The server names models, animations, textures, tiles and letters by their place in the ROM and the browser reads them from the player's copy. When the server cannot name something, it can look outdated or stay hidden, the game continues and `missingArt` in the metrics counts it. The recorded story has no such miss. Untested screens still can. The game links with checks for missing calls and unknown table entries. Replaced and unused callbacks are listed in `game/build/cleared-pointers.txt`. The regression suite covers selected routes through the ending and some postgame systems. It does not cover every story branch or side quest. Keep all accounts, saves and databases separate from the live service.

## Run locally

Use Bun 1.4.5, Python 3 and the LLVM and Binaryen tools from Emscripten. Set `LLVM_BIN` to the directory containing `clang`, `wasm-ld` and `wasm-opt`. Run from the repository root.

```sh
bun install --frozen-lockfile
bun run setup
bun game/tools/build.ts --debug
bun run --cwd client build
```

The operator supplies a local USA ROM for the server's data tables. Use a fresh database for testing. The server upgrades version 1 and 2 databases to version 3 on open. A local copy of the landing illustration is optional. Set `DQIX_ILLUSTRATION` to its absolute path to serve it at runtime.

```sh
umask 077
mkdir -p local
export DQIX_ROM="$PWD/rom/dqix.nds"
export DQIX_DB="$PWD/local/preview.sqlite"
bun server/src/provision.ts
bun server/src/main.ts
```

Provisioning prints a private sign-in code. Run it once per test account, optionally passing a local 64 KiB save path as its only argument. Keep the code out of logs. Open http://127.0.0.1:8080, select a matching ROM or zip and enter the code. The browser validates the file locally and keeps it in origin-private storage when available. If private browsing blocks storage, select the unzipped ROM again after a reload to resume your Hero. Clearing site data removes the local ROM and sign-in cookie. The server keeps the Heroes.

To enable DQVC, set `DQIX_SHOP` to an external JSON file with 52 weekly sales, starting on the Friday of 16 July 2010 at 08:00 UTC. Each sale contains at least six distinct `[item ID, quantity, price]` rows. Keep this numeric schedule outside Git. Changing it changes the checkpoint version. Without a schedule, the preview has no daily refresh.

For the optional Japanese reader, set `DQIX_DICTIONARIES` to a directory outside the checkout. Place Yomitan-format releases of Jitendex, English KANJIDIC, JPDB v2.2 kana frequency and JPDB Kanji there as `0.zip` through `3.zip`, in that order. The server requires sign-in for these four downloads. Review the dictionary terms before offering them to other people.

## Server releases

For local development with no external origin the server accepts preview codes. To test external sign-in, use a separate OpenID Connect client and a fresh database. Set `DQIX_DB` explicitly. The server refuses to share a database between preview codes and external sign-in. Configure `DQIX_ORIGIN` as the exact HTTPS origin without a trailing slash. Set `OIDC_ISSUER`, `OIDC_CLIENT_ID` and `OIDC_CLIENT_SECRET` on the server. Register the origin followed by `/api/callback` as the redirect URL. The client must support the authorization code flow with PKCE and signed ID tokens. Only the issuer and subject identify an account. Preview codes are disabled in this mode. Keep callback query strings out of proxy logs. Never point a test release at existing accounts or data.

For a production Clerk instance with a hosted account portal, set `CLERK_PUBLISHABLE_KEY` in place of the three OIDC settings. The instance must use `clerk.` and `accounts.` subdomains of the site. For embedded sign-in, set `VITE_CLERK_PUBLISHABLE_KEY` to the same public key when building the client. Never put a secret key in the browser build. Without the build setting the client uses the hosted portal. The server verifies the signed session against the configured issuer and site before opening a game session. The database starts empty. No accounts or Heroes are imported.

The server listens on loopback by default. For a private container network only, setting `DQIX_PROXY_SECRET` with external sign-in enables binding to all interfaces and requires that secret in the proxy header on every request. Use a random 32-byte secret shared only with the HTTPS proxy. Publish no container ports. The Cloudflare Worker in `scripts/edge.js` needs the same secret, `DQIX_ORIGIN`, and an HTTPS `DQIX_UPSTREAM` without a trailing slash. Route that upstream path to the container, stripping the path prefix. Keep any preview behind a separate access gate.

By default there is no server-wide player cap. To limit concurrent Heroes, set `DQIX_SEATS` to an integer of at least 4. Each Visit still holds up to four Heroes. A Visit with one connected Hero still needs space for all its members. An empty Visit takes no running seats. Check `GET /healthz` for HTTP 204 and set `DQIX_METRICS=1` for aggregate server logs every 30 seconds. Watch tick rate, memory, database and WAL sizes, missing images and stopped sessions.

Run `bun run check` after building the debug game and world rules and setting the [world recordings](#world-comparisons) and other private inputs below. It checks every recording before starting. Use `bun run check --public` to skip private comparisons. Before staging, run `bun run check:deploy` on a clean checkout. It rebuilds the debug game and world rules, verifies the story baseline, runs every test file across three processes with zero skips and writes `game/build/checked-release`. Staging requires the same clean Git tree, game files, compiled world rules and dispatch table. Rebuild the client with the release key before staging.

For a new recording, use a new versioned directory, point its environment variable there and update the digest reported by `bun server/test/inputs.ts` in that file.

Set `LLVM_BIN`, `DQIX_ROM`, `DQIX_BASE_SAVE`, `DQIX_PARTY_SAVES`, `DQIX_QUESTS`, `DQIX_CARTRIDGE`, `DQIX_ORIGINAL_RULES`, `DQIX_MOVIE_INPUT`, `DQIX_MOVIE_SCREENS`, `DQIX_HARVEST_DIR` and `DQIX_STORY_SAVES`. Keep the second US recording’s selected cartridge pairs at `$DQIX_CARTRIDGE/../second-movie/selected` and the [story baseline](#story-baseline) beside the story library.

After building, run `scripts/stage-release.sh /absolute/path/to/new-release` from the repository root. It copies the private runtime and browser build without the ROM, accounts or configuration. Keep the release outside Git. On a Docker host with a separate local ROM, run `DQIX_ROM=/absolute/path/to/game.nds sh /absolute/path/to/new-release/rehearse.sh`. This starts a disposable release with a blank database, one CPU, 2400 MiB of memory and no network access. It signs in a temporary account, checks health, takes a backup and restarts on a restored copy. It verifies the original session before exiting. It never replaces a running service.

### Private room server

Use a fresh private address and database. The room server refuses accounts from the existing server, even when both use external sign-in. Keep the existing service and its database separate. The usual staging command without the flag still builds the original server.

```sh
bun run check:deploy
bun run --cwd client build
sh scripts/stage-release.sh --rooms /absolute/path/to/new-release
```

On a memory-limited build host set `DQIX_DEPLOY_SERIAL=1` to run the same checks sequentially.

This stages the compiled world rules and their dispatch table alongside the server and client. The room server reads quest data and message controls directly from the operator's ROM at startup. No trial recordings are needed on the server.

On the Docker host with the private ROM available, run the isolated rehearsal from the staged directory.

```sh
export DQIX_ROM=/absolute/path/to/game.nds
sh rehearse.sh
```

The rehearsal signs in with a temporary signing key, creates two Heroes and takes an online backup. It kills the process while both Heroes are connected and takes a second backup. Each backup restores into a fresh directory. The rehearsal compares both rooms, portable saves and receipts on inspection copies, then starts each untouched restore. The same session must reconnect, defend in the waiting battle and advance the held story page. It runs offline, so verify your provider's actual callback on the private address separately.

For the private service, set the HTTPS origin and one sign-in provider as above. Keep the access gate in front of it. Run from the staged directory with Bun and a dedicated private directory for storage.

```sh
unset DQIX_DB
export DQIX_PLAY_DB=/private/rooms/rooms.sqlite
bun server/src/next/main.ts
```

To back up and test a restore, keep DQIX_ROM set and use two new directories.

```sh
bun server/tools/backup.ts "$DQIX_PLAY_DB" /private/backups/new
bun server/tools/backup.ts /private/backups/new/preview.sqlite /private/restores/test
```

Use the same release to recover active rooms. After stopping the private process, set DQIX_PLAY_DB to the restored file in the new directory and restart it. Never overwrite an open database. A local checkout with preview codes requires an explicit `--preview` and a separate preview database.

## Local browser checks

Build the game and client first. Set `DQIX_ROM` and `DQIX_PARTY_SAVES` to absolute paths outside Git. These checks use the single-Hero church saves from the multiplayer tests. Put `f0.sav` and `f1.sav` together in Western Stornway with different names and access to Visits. Use `t0.sav` for a Hero in Stornway town with room to walk left. The capacity test also uses `f2.sav` and `f3.sav` with three or more players.

```sh
e2e/node_modules/.bin/playwright-core install chromium webkit
bun run e2e
E2E_BROWSER=webkit bun run e2e
# Build the world rules and exercise the room server on loopback.
bun run --cwd world rules
E2E_SERVER=next bun run e2e
```

Each scenario runs a separate loopback server and temporary database. The cases cover creation, solo combat, recovery, chat, a two-player Visit and phone controls. Set `DQIX_QUESTS` to include the touch check for finishing and closing the last page of a conversation. Add `DQIX_BASE_SAVE` for the spell and damage check. Set `DQIX_STORY_SAVES` for the healer greeting. The room server reads quest orders and message controls from the ROM without a trial directory. Both engines check that a damaged packet reconnects only the affected player. Recovery kills the server with a menu open, then tests the downloaded save in a second account. Set `E2E_SHOTS` to a private directory outside the checkout for local inspection. WebKit and phone-sized windows are useful compatibility checks. Test on hardware before drawing conclusions about phone performance.

The field stream starts with the place, party, visible actors and movement state. After that the server sends changes. The browser builds the field, other Heroes, prompts and minimap from those facts and the local ROM. Native screens such as battles use drawing changes on the same connection. Reconnecting starts with a complete picture.

Each solo game or Visit commits before sending pictures or rewards. A failed write stops only that game or group. SQLite uses WAL with `synchronous=NORMAL`. After a process crash the server replays inputs through the last committed frame. A power cut can lose recent commits while leaving the database consistent.

### Online checks without a browser

Set `DQIX_ROM`, `DQIX_BASE_SAVE`, `DQIX_QUESTS`, `DQIX_CARTRIDGE`, `DQIX_MOVIE_INPUT` and `DQIX_PARTY_SAVES` for the short run in `bun run check`. It runs the client worker with a simulated clock and WebSocket against a solo game in memory. It checks decisions and screen modes. Keep using browser journeys for pixels, audio and shared play.

```sh
bun e2e/online/run.ts
bun e2e/online/run.ts --wide
bun e2e/online/run.ts --wide --seeds 32
bun e2e/online/run.ts --network
bun e2e/online/run.ts --story
bun e2e/online/run.ts --story --frame 105439
bun e2e/online/run.ts --route companion --rtt 112
bun e2e/online/run.ts --seeds 200 --rtt 112 --jitter 12
bun e2e/online/run.ts --seed 13778 --jitter 0
```

The default compares scripted routes against a copy playing with buttons, then tries three random sequences. `--wide` adds longer routes including bank transfers, alchemy, Zoom and grotto battles through level-up and defeat. `--seeds` runs only random sequences. With `--wide` they cycle through 16 decisions in the longer routes. Otherwise in each ten, six start on the field and one each in a shop, in dialogue, in a solo battle and in a battle with a companion. Round trip and jitter are milliseconds, with jitter applied independently each way. A failure prints the seed and a reduced sequence. Each pair of numbers gives the ticks held and ticks released before the next press.

`--network` checks a five-second delay spike, silent sockets, waking from sleep, two reconnects with a lost receipt, a restart between purchase and publication and a lost battle order at 112 ms round trip. It also checks that a minute of silence during character creation preserves the draft. The socket tests cover takeover in a second tab.

With `DQIX_STORY_SAVES` and `DQIX_MOVIE_INPUT` set, `--story` tries X and two seeded sequences per Quick Save. It looks for dialogue and an exit in eight directions and along the recorded walk, then replays the shortest successful approaches it found through the worker. Use `--part 0/4` through `--part 3/4` in separate processes to split the library. Reproduce a failure with `--frame` and the original frame number. Narrow it to `--route field`, `--route events`, or one printed route name or seed.

- `talk` means dialogue after A, which may include checking an object. `trigger` means dialogue while walking. `interact` is an A attempt when no dialogue was found.
- `exit` means a map change, including stairs. `walk` is a fallback walk. Field routes finish by checking X, or the cursor if the story led into battle (`/battle`).
- `scene-…` and `battle` mark separate sessions started inside an event or at a battle prompt. Each segment follows the recorded controls up to the next Quick Save. It samples each map and event ID pair once and the first battle prompt, with the approach probes as a fallback. Only events and battles actually reached count. Use `--frame 0` for the opening before the first save.

For Visits, set `DQIX_ROM` and `DQIX_PARTY_SAVES` with the field saves above. Pass the number of seats (2 to 4), initial seed and number of group ticks. Add `shop` for two Heroes buying from the same merchant. The guest reconnects after payment but before receiving the receipt and retries the same action ID.

```sh
bun server/test/visits.ts 4 4000 432000
bun server/test/visits.ts 3 77 1600 shop
```

The driver uses the server's action handlers and Visit transaction with an in-memory database. Round trips range from 0 to 220 ms by seat. The seed advances every 3,600 ticks without resetting the Visit. Halfway through, the server reopens the group and compares every seat byte for byte. The log gives cumulative activity, RSS in MiB and mean milliseconds per tick including recovery. Each interval reports the slowest regular and scheduled checkpoint steps separately, how many steps exceeded one frame and how long recovery took. Every 36,000 ticks it also samples RSS after a forced collection. To reproduce a failure, repeat the full command with the original seed. When the failure replays from the last quiet field, the driver removes groups of optional actions and prints the remaining ticks, seats and presses. Automatic replies continue throughout.

### World comparisons

Build the debug game and the world rules before running the comparisons. Set `DQIX_ROM` and `DQIX_JUDGE` (the private original-judge directory with its `rerun` script). Keep the recordings outside the checkout.

```sh
export DQIX_FIXTURES="$HOME/.local/share/dqix-mmo-next/fixtures"
export DQIX_BATTLE_TRIAL="$DQIX_FIXTURES/battle-2"
export DQIX_STORY_TRIAL="$DQIX_FIXTURES/story"
export DQIX_JOINED_TRIAL="$DQIX_FIXTURES/joined"
export DQIX_REVIEW_TRIAL="$DQIX_FIXTURES/joined-review-3"
export DQIX_GROTTO="$DQIX_FIXTURES/grotto"
bun game/tools/build.ts --debug
bun run --cwd world rules
bun run --cwd world deep
```

Keep the split quest runs beside `DQIX_JOINED_TRIAL` in `joined-runs-1`. Reproduce them with `bun world/tools/joined/quests.ts /private/new-directory` using the two joined trials above. Keep the battle and chapter runs in sibling directories `joined-battles-3` and `joined-chapter-2`. From the private audit directory use `python3 /path/to/world/tools/joined/battles.py /private/new-directory /private/start-cards /private/field-frames`. Generate the field frames with `bun world/tools/joined/record.ts INPUT.json /private/field-frames/NAME.json --field` per solo run. Run `chapter.py` with a different output directory and the starting cards only. Only the comparison reads observations.

The deep runner uses the cartridge, original-rules, story-saves, second-movie/saves and player-saves directories under `DQIX_FIXTURES`. It runs the comparison kit and world tests and fails if inputs are missing. `scripts/check-deploy.sh` builds the world rules first and requires the trial variables above.

### Replay and save checks

Set `DQIX_ORIGINAL_RULES` to the private recording directory (locally `~/.cache/dqix-mmo-next/original-rules`). With the debug build, `DQIX_ROM` and `DQIX_BASE_SAVE`, run `bun test server/test/rules.test.ts` to compare enemy setup, combat turns, action runners and field calls with saved results. The recordings contain trusted inputs, RAM snapshots and expected changes. Keep them outside Git. No emulator is needed.

Set `DQIX_ROM` and `DQIX_QUESTS` to run `bun test server/test/quests.test.ts`. Each of the 14 quest types has a private directory with a starting save (`start.sav`), controls (`route.json`) and numbered Quick Saves from the original game (`1.sav` onwards). Absent directories show as skipped tests. Keep all of these files outside Git.

Each route starts with an accepted quest and can start partway through a count. The test plays the qualifying action, hands in the quest and starts a fresh game instance from the resulting save. It checks progress and rewards at each save. Travel between objectives can be shortened by moving the Hero, and battles use fixed random seeds. These routes sample each type, leaving individual quests and other ways to complete them untested.

For the opening, set `DQIX_MOVIE_INPUT` to the unzipped English USA DSM from [TASVideos submission 5777S](https://tasvideos.org/5777S) outside the checkout. Run `bun test server/test/replay.test.ts` with `DQIX_ROM` set. This checks power-on, a suspended battle against continuous play and a branch from the first controllable field. Build both variants first to test transferring a portable Quick Save between them. Exact checkpoints are specific to one build.

To collect the story, use Docker with the `node:24` image and set `DESMUME_SOURCE` to the original DeSmuME 0.9.11 source tar.gz. The scripts check the input hashes and build an offline interpreter inside the container. Use absolute paths and fresh private directories outside Git. Keep every output private, including traces and hashes.

```sh
umask 077
root=$(mktemp -d)
export DQIX_HARVEST_DIR="$root/original" DQIX_STORY_SAVES="$root/library"
scripts/replay-reference.sh "$DQIX_HARVEST_DIR"
bun server/test/library.ts "$DQIX_HARVEST_DIR" "$DQIX_STORY_SAVES"
scripts/check-reference.sh "$DQIX_HARVEST_DIR" "$DQIX_STORY_SAVES" 18548 105439 161600
bun test --timeout 600000 server/test
```

The interpreter formats an empty save chip before movie playback. It retains the default firmware bytes beyond the lengths written by the Windows frontend. Both details affect the recorded timing. Each frame in `state.tsv` follows exactly one input row, starting at 1. `scenes.tsv` indexes changes in map, event, battle and story, including scenes too short for a portable save. Replay a segment with `scripts/replay-reference.sh "$root/segment" 31000 "$DQIX_HARVEST_DIR/0018548.dst"`. The first observation is frame 18549. Use resumed segments for diagnosis only. The library needs one uninterrupted run from frame 1 because the capture schedule restarts on resume.

`library.tsv` records each accepted field save or rejection. An emulator checkpoint preserves the entire machine. A Quick Save preserves gameplay progress and reloads the field. The collector uses the game’s isolated save writer, checks the party, position, flags, inventory, clock and other records, then saves again. Only use trusted local captures. The independent check above boots the listed saves in the original emulator and compares gameplay fields against the original RAM. To check every accepted save, replace the frame arguments with `$(awk '$5=="saved"{print $1}' "$DQIX_STORY_SAVES/library.tsv")`.

### Story baseline

Keep `$DQIX_STORY_SAVES/../ground-5/story.json` private. It records the reference commit, SHA-256 hashes of the debug build and test fixtures, and the expected results for every Quick Save and the lounge. The lounge uses `1.sav` and `2.sav` from `DQIX_PARTY_SAVES`.

Run `bun run story:check` with the deploy fixtures. To split the run, pass a part such as `0/4` through `3/4`. To replay against the checked build, keep the pinned debug build in place and run `DQIX_BUILD="$PWD/game/build/checked" bun run story:check`.

For a new version, copy the previous baseline into a new sibling directory and update `storyFile` in `server/test/inputs.ts`. After rebuilding, pin the new file’s SHA-256 there.

To replace the reference, use a clean commit and unset `DQIX_BUILD`. Run `bun run story:rebuild` to compile the debug build and print every change. It keeps the old file until each change has a reason. Make a private JSON object mapping each exact output line containing `->` to its explanation, then run `bun run story:rebuild /private/reasons.json`. Keys include both hashes so a later change needs a fresh review. For each save, row 0 is the input, rows 1 through 360 are movie ticks, row 361 is the export or busy result, rows 362 through 481 are menu ticks and row 482 is the final card.

The comparison decodes each packet as the browser does and hashes the polygons, meshes, materials, lights and named textures that reach the renderer. They must match the frozen build in content and order.

Each scenario tries up to 360 subsequent movie inputs, restores its starting point and opens and closes the menu. It compares decoded pictures, gameplay state and exports, reporting the original capture and first differing server tick. The server has its own timing. The movie can miss a dialogue prompt there even when the cartridge replay completes. The boss tests use recorded approaches and adapt commands to the actual battle, then verify the database, restart and fresh import. Set `DQIX_STORY_SAVES` only for a complete library. Missing boss fixtures then fail the tests.

### Performance

Run benchmarks separately on an otherwise idle machine.

```sh
bun e2e/performance.ts 0
bun e2e/performance.ts 80
bun e2e/performance.ts 40 160
bun e2e/performance.ts 112 walk
bun e2e/performance.ts 0 curves
bun e2e/performance.ts 112 curves
bun e2e/performance.ts 112 buttons
bun e2e/performance.ts 112 refusal
bun e2e/capacity.ts 4 600
scripts/bench-load.sh crowd 20 120 --mixed
scripts/bench-load.sh --disk crowd 20 7200 --mixed --ticks
scripts/bench-load.sh --large crowd 50 7200 --mixed --ticks
scripts/bench-load.sh --large crowd 100 7200 --mixed --ticks
scripts/bench-load.sh crowd 20 7200 --mixed --ticks --validate
```

The `walk` run measures scenery displacement in a strip of the presented Chromium canvas. It reports starts, the longest gap per open walk, braking, reversals, holds through the last moving picture, backward travel and pushes against the town gateposts. The `refusal` run replaces the direction with neutral input in the test socket. It measures how far the client went and the time from receipt to the last visible correction. The `curves` run records per-frame horizontal and vertical displacement and changes in the pixels over the Hero’s head during starts, releases, reversals, diagonals and A/B presses. The last two columns retain the narrow strip estimate for comparison when a moving actor obscures the ground. Compare with the same run on loopback. The `buttons` run repeats A and B twenty times each. Missing braking responses count as failures in the percentile and appear as null when they reach it. All four runs use a jitter profile at 112 ms (including rare 400 ms samples). Use 40 and 160 for fixed delays.

The Chromium benchmark samples the game canvas during field play, walking, menus, a map change and a battle. One argument adds a fixed round-trip delay in milliseconds to game messages. Two values alternate every second while preserving message order. Compare starts that require a turn with starts facing the right way. The area around the Hero can change with a turn or the background. Read scenery motion, corrections and minimap changes separately. The wall probe samples at four-pixel intervals. Menu results separate the first opening from repeat openings, cursor changes and closing. A missed first attempt gives a null first opening time even when a retry succeeds. Check missed taps and corrections alongside latency. Capture adds overhead. Packet loss and physical display latency are outside this measurement.

The capacity test takes a positive player count, sample length in seconds and optionally a machine price in USD per hour. It runs separate Heroes on the same server through local WebSockets, with no browser. Compare the slowest player's update rate with the target and check server CPU and peak sampled memory. It reports payload rates before WebSocket compression and samples memory and database files every 15 seconds. The price per player assumes constant occupancy and excludes bandwidth and storage.

For larger loads, `scripts/bench-load.sh` runs the built server and loopback clients in a network-isolated Docker container with one CPU, 2,650 MiB of memory and a disposable database on temporary storage. Only the test copy assigns reproducible autosave and checkpoint timing to each seat. Pass a scene, player count and sample length in seconds. Use `--large` before the scene for a 6 GiB container. Add `--disk` after that option to use a private directory on the host filesystem for the database. The default container uses memory-backed storage. Local runs always use the host temporary directory. The test accepts up to 100 players in one crowd. The `split` scene requires an even count and puts half the players on each of two maps using `t0.sav` and `0.sav`. Use `solo` for separate town games without online visibility, `crowd` for everyone in the same town, `field` for outdoor movement or `party` for groups of four. Every second player, or group in `party`, starts one tick later, because the game does most of its work on alternate ticks and real players do not all join on the same one. Players alternate directions. Outdoor encounters can interrupt walking. Use `--mixed` to cycle through five appearances. Fixed town runs check the expected actor count. For a separate correctness run add `--validate` to a fixed crowd or split run. This decodes two viewers per map, checks appearances, frame numbers and input acknowledgements, then hides, reconnects and reveals a player. It waits for the readers and gives no capacity measurement.

By default the clients send commands over WebSockets for the requested number of seconds. With `--ticks`, the last number sets the exact number of game ticks per Hero after 480 warm-up ticks. The test queues staggered direction changes every 24 ticks at the server and measures the compressed responses over real sockets. Use 7,200 ticks to include two periodic checkpoints. Compare runs with the same mode, player count, appearances and number of visible players per picture.

Read `minHz` as the slowest Hero’s committed frames per second over the run, with a target near 59.83. Check `slowestWindow` for stalls. It counts the fewest commits by any player in a complete one-second interval from the start, including empty intervals. Subsecond runs have no such interval. `downKiB` samples compressed WebSocket bytes per viewer per second, including framing. Slow simulation also sends fewer pictures. At full speed, `simulatedKiB` shows nearest-rank percentiles across viewers and `meanKiB` gives the average per viewer for estimating total traffic. On eight connections, p50 is the fourth lowest rate and p95 is the highest. Use `cpuUsPerPlayerTick` for CPU per committed tick and `gapMs` and `checkpointTickMs` for delays. Check `commitGapMs` for each Hero’s time between successful commits, including absent seats in a Visit. Check that the run produced the expected number of pictures and no missing art. `minGhosts`, `maxGhosts` and `ghostsPerPicture` report the minimum, maximum and mean number of remote actors per picture, including unchanged poses. CPU and memory include the socket readers. The run excludes browser rendering, TLS and production disk costs.

## Play

Use WASD or the arrows to walk, Enter to confirm, Escape to go back and Tab for the menu. N toggles the minimap. The touch stick and a standard gamepad’s left stick steer in 128 directions at full speed. In menus they work like the D-pad. Open Controls with **?** or the on-screen button for the full button list and battery saver. The saver limits the browser to 30 presentations per second. Simulation stays at full speed. The chosen native language applies when a game first boots. Changing it leaves running Heroes and reconnects in their original language.

The browser can draw a walk ahead of the server. It reads collision meshes from the local ROM and replays buttons and stick angles from each committed pose. The camera, minimap and visible party follow the preview. Other moving actors are blended over about 25 ms. The preview uses the ROM’s collision grid, including rotated grotto tiles and stairs. Unsupported geometry and repeated disagreements with the server turn off the preview until a map change. The preview pauses for menus and scene changes.

For an English game, load a local language file under Controls and re-enter the game. Recognised labels and complete dialogue pages use that file. Unrecognised text stays in English. For Japanese, install the four dictionaries under Controls, then open the book. Lookups and recent dialogue stay in the browser. The reader releases your controls while the online game continues. To add cards to a local AnkiConnect instance, import your Yomitan settings and choose Add to Anki on a word. A card template may include a screenshot of the current page. Remote Anki servers and external audio sources are disabled.

The browser opens the field menu and handles navigation locally. The server validates choices against the current Hero and saves each result with its action ID. A disconnect closes the field menu. Ordinary shops handle browsing, comparisons and quantity changes locally, including during Visits. A purchase commits after the final recipient or equipment choice. Reconnecting returns to the merchant’s first menu. Special exchanges and discount shops use the original controls. Visits keep advancing while a menu is open. Pages such as treasure maps, teleport destinations and battle records still run in the game. In Equip and Attributes, M or Y changes character and Q/E or the shoulder buttons rotate the portrait. You can also click the portrait to turn it. In Attributes, confirm changes category and left/right turn pages. In the equipment grid, press V or Select to sort. In the bag, M or Y also opens sorting.

In battle, choose commands and targets for your party in the browser. Confirming the last choice sends the round. Reconnecting discards unfinished choices. Equipment, tactics, line-up and examination still use the original battle menus. In a Visit, each player submits their own commands and can cancel while waiting for the others.

Character creation runs in the browser. On phones, use the stick and A to choose letters. Press B to erase or select OK and press A to finish. A mouse can click choices and letters directly. Only the final confirmation submits the Hero. Disconnecting before confirmation discards the draft.

During ordinary conversations, press confirm to finish the current line, then press again to advance. The browser can show the next page immediately when its words are already known. Scripted pauses, sounds and choices still wait for the game.

A new Hero can skip the opening dialogue and scenes before and after the first battle. You can also skip the first offering at the tree and the first solo descent to Angel Falls once you confirm each choice in the game. Press Tab, use the menu button or click Skip to bring up the confirmation. The battle itself stays playable. The server runs the story events and commits the jump only when it reaches the battle or returns control at the expected destination.

Press T for chat. Nearby lists other Heroes on the map. The field shows up to 19 nearby Heroes from other worlds. A Hero already in view has an advantage of about one body width at the cutoff. Companions and Visit members keep their own places. Select a visible Hero’s name or your own party portrait for a Hero card. Progress shows the last complete save. Other Heroes’ cards show map totals only. Your own card includes individual maps and the Registry. Cards close when the Hero leaves the map or becomes hidden. Friends and Privacy let you exchange codes, restrict visibility, mute, block and report. Reports stay in the local database. Whisper with `/w Name message`. Use `/invite Name` or `/visit Name` to request a Visit. For this build, both Heroes need a church save, access to Pavo in Stornway, the same chapter and control in the field. The host needs a free party slot. Disconnecting keeps the seat. Use Leave visit or End visit in the field to return home. In ordinary field battles and legacy map boss fights with all visiting Heroes together and no companions, once everyone online has chosen, you may continue one turn without the offline Heroes. A guest who takes over cannot donate the host’s experience. Offline Heroes keep their battle rewards. Use Continue again if a guest disconnects while reading the results. The game advances passive results for an absent guest so the host can end the Visit. The host can also end a Visit during an offline guest’s field conversation if the guest’s personal progress matches their last complete snapshot. This closes the conversation without choosing an answer. Other battles and prompts can still require everyone to reconnect. DS Wi-Fi setup and adventure log uploads are unavailable. With a private stock schedule, Sellma opens the shop directly. As in the original, new stock arrives every day at 08:00 UTC, each player gets their own items and the sale’s theme changes on Fridays. The six items a day cover the whole sale within its week, so individual items can differ from the old draw. Visits use the host’s shop until everyone goes home.

At the Quester’s Rest, two solo Heroes in the same room automatically exchange guest cards when both can move, see and hear each other. Check the guestbook at Erinn’s desk. A card can include the first cleared treasure map and a greeting. Birth date, age and home region stay private. The server filters greetings like chat, but disguised personal details can still get through. Cards stay in the recipient’s save. A full guestbook keeps all 30 guests until you make room. Sending a guest home stops that Hero from checking back in automatically.

The server checkpoints every session for exact reconnects. **Download** exports a separate game save. Solo play makes a Quick Save in the first controllable field for a new Hero and about once per minute of play thereafter. After a menu action, it tries again within 60 ticks and retries while the game cannot save. It keeps the church log intact. Menus, battles, Visits and temporarily separated party members can delay the next export, so the file can predate the online position. Collection and the Adventure log title also use this save. Rare and Legendary first discoveries and clears appear in chat when saved, subject to privacy settings. The Adventure log keeps the last field portrait in the current browser only.

### Something looks wrong

Tap the flag beside Heroes to send the game canvas and device details to this server. Each report freezes the latest committed checkpoint and inputs for the Hero or entire Visit. The server keeps the newest 100 in `$DQIX_DB.moments/` beside the database. Keep that directory private and persistent. Uploads are limited to one JPEG per account per minute, 2 MiB and 1,600 pixels per side.

On an isolated local copy with the matching build, ROM and Playwright Chromium, set `DQIX_DB` and `DQIX_ROM`. Run `bun e2e/moments.ts` to list reports and `bun e2e/moments.ts TIME` with a listed millisecond timestamp. It writes the captured JPEG, replay packet and rendered PNG alongside the copy. The server frame can be later than the tap. Browser-only choices and overlays may appear only in the capture.

### Backups and rollback

Use a private directory on reliable storage. A backup can run while the server is online. Each command requires a new destination directory.

```sh
bun server/tools/backup.ts "$DQIX_DB" /private/backups/new
bun server/tools/backup.ts /private/backups/new/preview.sqlite /private/restores/test
```

The backup includes committed WAL changes. Both commands check database integrity, checkpoints and Visit membership. Protect the copy as account data and test it on an isolated host. Never replace a running database or copy an open SQLite file by itself.

### Changing server builds

Stop the server and take a backup first. This build upgrades the database to version 3 for action receipts. Earlier releases refuse to open it. To roll back, restore the backup before restarting that release. Stop with SIGTERM to checkpoint active games. A server update can resume a compatible checkpoint with no later frames or input journal. Startup discards incompatible checkpoints and journals. If one seat is incompatible, the whole Visit ends, including absent members. Each affected Hero resumes from the latest valid Quick Save or church log. Unsaved progress is lost, which can include a long battle or Visit. Until a new Hero has a portable save, the server replays its accepted creation choices in the original language. A Hero still choosing starts over.

See [game terms](CONTEXT.md), [development checks](AGENTS.md) and [decisions](docs/adr).

## License

The server, client, packages, `game/host` and `game/tools` are [GPL-3.0-or-later](LICENSE), as the Yomitan packages in the reader require. The movie code tables follow the MIT-licensed [mobiclip](packages/movie/LICENSE-MOBICLIP) crate.

`game/src`, `game/include` and `game/config` come from a public decompilation. [game/UPSTREAM](game/UPSTREAM) records the revision and [game/LICENSE](game/LICENSE) is the notice its authors ship. That notice covers their work. It cannot grant rights to the original game, which belong to its owners.
