# Spike: Canvassing without the radio (DQIX MMO)

Verdict: it works. A tag exchange's result is one 232-byte guest record. You can build it from another player's save and inject it into the local game, either into the save file before boot or straight into RAM while the game runs. The game then treats it as a canvassed guest: they show up in the guestbook, stand in the lounge, say their message and hand over their treasure map. Nothing per-console blocks this. The things to handle are save CRCs (only when you edit the save file), unique player IDs (the game dedupes on them), and slot/capacity bookkeeping.

All work is in this folder. Build: `build.sh` (headless native, about 2 min). Runner: `run.sh`. Save tools: `tools/edit.mjs` and `tools/inspect.mjs` (CLIs over the DQIX/editor SaveManager, run with bun). Frames: `frames/`. Local runtime patches: `local-patches.diff`.

## 1. What a tag exchange transfers, and where it lands

**On the air** there are two things:

- A compact profile, about 40 bytes: name, 6-byte player ID, title, message. This drives the "Herbalist Bobbo" banner on the canvassing screen (receiver heap, 0x0238962C in our run).
- The full 232-byte guest record (receiver heap, 0x023897EC in our run, run-specific). It is byte-identical to the saved guest format, except that bytes 11-16 are filled in on commit.

**The guest record** is 232 bytes. Layout from DQIX/editor `src/game/layout.js`, all confirmed in-game:

| off     | what                                                                                                                             |
| ------- | -------------------------------------------------------------------------------------------------------------------------------- |
| 0       | name, 10 bytes, DQIX charset (A=0x12, a=0x2c, 0=0x08)                                                                            |
| 11      | bit 7 = holding a treasure map; low 7 bits = check-in year - 2000                                                                |
| 12      | low nibble vocation, high nibble location (2 = lounge level 1, 3-6 = upper floors, 9/10 = royal suites)                          |
| 13-14   | u16: level (7 bits), check-in month (4 bits), check-in day (5 bits)                                                              |
| 15-16   | render style (10 bits); u32@16 >> 2 = canvass order index (0 = empty slot)                                                       |
| 20      | player ID, 48 bits. This is the guest's identity, used for dedupe.                                                               |
| 26-53   | equipment, face, hairstyle, gender/colours, hair colour, body w/h                                                                |
| 56-75   | playtime, multiplayer time, victories, alchemy, accolades, quests, grottos, guests canvassed, completion percentages (bitfields) |
| 76-79   | top title, revocations, colour                                                                                                   |
| 80-107  | the shared treasure map: a 28-byte grotto record, same as the player's own map list                                              |
| 108-115 | birthday, speech style, age, title/origin                                                                                        |
| 116-172 | message, 57 bytes                                                                                                                |

**Where it lives:**

- Save slot (two 32 KB slots, each with 3 CRC32s): guest table at offset 16200, 30 slots x 232. Current guests u32 at 23160, total canvassed u32 at 23164, guests-canvassed stat byte at 16041. Player's own ID at 11520. Map list count at 24204, maps at 24206 (28 bytes each, max 99).
- RAM (USA): the live guest table is at **0x020FBC30**, same 30x232 layout as the save. Counters are at 0x020FD764 and 0x020FD768, the stat byte at 0x020FA929, and the map list count at 0x020F98CC (maps from 0x020F98CE). There is also a flat serialized copy of the save slot at 0x021462B8 (save offset + 0x021462B8, CRCs included), which the game rebuilds when it saves.

**Code paths.** Found with DQIX_WATCH in a real 2-console tag exchange (`DQIX_SESSION=local:2`).

- During canvassing, received records stay in the heap buffer. The guest table is not touched.
- The commit happens on "Back to Quester's Rest" (frame 12857 in our run): `func_ov003_0216fb6c` (overlay 3, Erinn's counter) -> `func_02098630` -> `func_02098a84` -> `func_02098834`, which copies the record byte by byte into the first free slot. It sets the check-in date from the RTC (bytes 11/13/14), the location floor (12), the order index (16) and the render style (15).
- Map handover is not at tag time. Erinn says "I've shown the guest you canvassed into the lounge. Why don't you go and say hello?" When you talk to the guest, they say their name, age and origin, then their message ("Hello from the MMO"), then "Adenine receives a map leading to the Baramos's Map Lv. 1 from Bobbo." The 28 bytes at +80 are appended to the hero's map list (71 -> 72), the guest's holding bit (byte 11 bit 7) is cleared, and byte 15 bit 0 is set (greeted). I didn't pin down the function that appends the map: the watch missed it because it's a memcpy fast path.
- Sender side: Erinn only lets you share a cleared map ("Once you've completed a grotto..."). The copy sent on the wire has its state reset from cleared to undiscovered (byte 80: 0x14 -> 0x11, i.e. kind = legacy, state = undiscovered), so the receiver gets a fresh map.

## 2. Injection: worked (native, headless)

Saves used: DQIX/editor's public demo save (USA, hero Adenine Lv91, 71 maps), with the save point moved to Quester's Rest (loc 50101 = lobby, 50102 = lounge). Save B ("Bobbo") is the same save with a new name, player ID 0badc0ffee01, hair colour and message. Copies are in `../saves/` (see README.txt there).

- **Save-file injection** (`tools/edit.mjs A.sav out.sav --import card.hex`, card from `--export-self` on save B, i.e. the editor's exportSelfAsGuest). On boot, Bobbo is in Erinn's guestbook (`frames/guestbook-bobbo.png`) and standing in Lounge 1 (`frames/guest-in-lounge.png`). Talking to him shows his battle records, then "Hello from the MMO" (`frames/guest-message.png`), then the map handover (`frames/map-received.png`). RAM confirms the map list grew 71 -> 72 with Bobbo's map in the new slot.
- **The game's own committed record**, captured from the real tag exchange and written verbatim (`--raw 0 cards/bobbo-committed.bin`), behaves the same.
- **Runtime injection, no save edit.** I added a test-only `DQIX_POKE=frame:addr:file` and poked the record plus counters into RAM at 0x020FBC30 mid-game while standing in the lobby. Bobbo shows up in the guestbook right away (`frames/runtime-poke-guestbook.png`). Not tested: whether the lounge NPCs refresh without a room reload. They are almost certainly built when the room loads, so inject before the player enters the lounge.
- **Oracle**, real tag mode over the emulated air (`frames/oracle-tag-bobbo.png`): Erinn > Canvass > tutorial > pick a map to share > save > "Go get 'em!" > A. The two consoles find each other about 4,500 frames (~75 s) later.

**The editor's card vs. the game's own bytes.** The editor-built card differs from what the game itself sends in 14 bytes:

- live stats: playtime minutes and completion percentages
- the guests-canvassed bits (the editor writes +1, the game writes 0)
- the revocation byte
- bytes 48-49, 59 bit 7, 111/112/115 (age/title flags)
- map state: the editor keeps 0x14 (cleared); the game sends 0x11 (undiscovered)

None of these stopped the guest, the message or the map from working. Production should at least copy the game's map-state reset.

## 3. What could stop it

- **Checksums.** Each save slot has three standard CRC32s: A over 20..36 stored at 16, C over 40..132 stored at 36, and B over 136..28644 stored at 132. The guest table sits inside B. The game checks them on load. A bad CRC shows "This adventure log is corrupted" and the game falls back to the backup slot (tested). `edit.mjs` recomputes all three. RAM injection skips this entirely, because the game computes the CRCs itself when it saves.
- **Per-console IDs.** Not involved. Guest identity is the save's 48-bit player ID (save 11520, made at new game). The two consoles had different MACs, and that didn't matter. The ID does matter for dedupe: two saves with the same ID would never count as new guests for each other. The server must make sure every player's ID is unique, and re-roll any it sees twice.
- **Duplicates.** Tagging Bobbo again while he's already a guest ended with "Oh dear! You didn't manage to canvass any new guests". The counter stayed at 0 and his existing record was not refreshed. This is one run, but it's consistent with the editor's isPlayerIdValid check. The injector should skip (or deliberately replace) a slot with the same ID.
- **Limits.**
  - 30 table slots.
  - 6 guests per lounge floor; overflow bumps guests to the next floor. Floors available depend on inn level (save 23172).
  - Royal suites (locations 9/10) are fixed.
  - Map list caps at 99.
  - No daily limit seen. I didn't test a full inn.
- **Dates.** The check-in date comes from the RTC. A card with a future date (the editor used the host's date, 2026) still worked.

## Production estimate (rough, one dev)

- **Card builder: 2-3 days.** Each client builds its card when it enters the Quester's Rest and broadcasts it as JSON/base64. Port exportSelfAsGuest plus the game's tweaks: reset map state to undiscovered, zero the guests-canvassed bits, only allow a cleared map. Read from the live RAM GameState rather than the save, so it's current. The "map to share" pick replaces Erinn's prompt, or reuse the profile's chosen map.
- **Injector in the runtime (C): 2-4 days.** Hook the canvass UX: Erinn's "Canvass for guests" or simply entering the lobby. For each present player whose ID isn't already in the table, write the record into a free slot at 0x020FBC30. Set check-in date, location (floor fill rule), order index and render style; bump the two counters and the stat byte. Do this before the lounge loads. Optional: show the "People canvassed: N" result via Erinn's line. Saving is then the game's own job (CRCs handled).
- **Server: 1 day.** Track who is in the Quester's Rest and relay their cards. No lockstep, so it scales to dozens of players. Each card is 232 bytes.
- **Edge cases and tests: 2-3 days.** Full inn, royal suites, re-canvassing someone (refresh their record or skip), USA-only addresses (EU needs the region shift tools/region.py already does).

Total: about 1.5-2 weeks. The risky unknowns are gone: format, location, game acceptance and map delivery are all proven.

## Notes for other spikes

- On macOS, `local:N` sessions fail ("hidden console without a session") because a POSIX shm object can only be `ftruncate`d once. The fix is in `local-patches.diff` (air.c). Build `dqixcore.so` with `make ... CORE=build/dqixcore.so CORE_LDFLAGS=-lpthread core`, and the second console then runs in-process (about 2x realtime for 2 consoles headless).
- Headless input: Erinn's menus need taps of 5 frames or more, spaced by about 150-200 frames. Some text boxes ("receives a map", "go say hello") need B or a touch to close.
