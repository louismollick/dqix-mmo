# Spike: DQIX Visits (co-op through Pavo) for "DQIX MMO"

Machine: M4 Pro (12 cores, 48 GB), macOS 25.6. Upstream sackchief/dqix-enhanced at 21dd0a1 (v34), own clone in `dqix-enhanced/`.
Headless build (`FRONTEND=none`, generated C at -O1 like the release build) plus `dqixcore.so`. ROM-derived files stay local.

## Setup notes

- **Native build:** extract 0.4 s, recompile 6 s, compile and link 8 s. Commands are in `build.log` and in TECHNICAL.md's headless section.
- **Upstream bug on macOS (fixed locally):** `DQIX_SESSION=local:N` hangs forever.
  - Cause: a POSIX shm object can only be `ftruncate`d once on macOS, so the second console's `air_init` fails silently. The hidden console then exits and the host spins.
  - Fix: 2 lines in `runtime/air.c` (accept an already-sized object). Real host and join sessions on a Mac would hit the same thing, since every PC opens the shm once per console.
- **Other runtime changes** (all in `runtime-changes.patch` and `spike_hooks.c`):
  - `DQIX_LOCKSTEP=1` (session.c, tests only): keeps local consoles within 4 frames of console 1. Without it, the hidden consoles can lag up to 8192 frames whenever radios are off, so a run's wall time only measured console 1.
  - Wrap hooks (wrap.txt + `runtime/spike_hooks.c`) for Q3.
- **Saves:** DQIX/editor ships `public/demoSaves/demo.sav`: Lv91 Sage, chapter 19, post-game, saved at Stornway's church.
  - `tools/savetool.py` re-seals the 3 CRC-32s. Layout from FabLrc/dq9-rust `docs/re/save.md`.
  - Edits made: map id 109 -> 50101 (R01M01, Quester's Rest 1F), party size 4 -> 1, hero name's first letter A/B/C/D.
  - The game resumes at the counter.
  - Party size 1 matters: Pavo refuses to invite with a full party, and a 4-member party can't take 3 guests.
  - Copies are in `../saves/visit-qr-party1-{A,B,C,D}.sav`. That save had never met Pavo.
  - The copies all share one player ID; Visits worked anyway.
- **Scripted input:** the host and guest scripts are `runs/host.txt` and `runs/guest.txt` (frame:keys:len). Pitfall: in zsh, `"$f:A"` is the absolute-path modifier, so build scripts with `${f}:A`.

## Q1. Cost of N consoles

All numbers are uncapped, headless, standing in the Quester's Rest lobby (3D field, NPCs). Field fps is taken over frames 3000-9000.

**Idle field, before any Visit** (local:N with lockstep):

| N   | field fps | CPU cores used | peak RSS |
| --- | --------- | -------------- | -------- |
| 1   | 256       | 1.0            | 300 MB   |
| 2   | 250       | 2.0            | 414 MB   |
| 3   | 120       | 1.9            | 524 MB   |
| 4   | 82        | 2.0            | 634 MB   |

- Each console costs about 4 ms of M4 Pro time per frame, i.e. about 24% of a core at 60 fps.
- Memory grows by about 110 MB per console.
- Upstream runs every hidden console on one thread (fibers). N=2 therefore scales perfectly, but at N=3-4 that thread is the bottleneck: 3 hidden consoles share 16.7 ms.

**During a Visit** (radios on, all consoles in the host's world):

| N   | fps | CPU cores |
| --- | --- | --------- |
| 2   | 280 | about 2   |
| 4   | 125 | 1.9       |

The pre-arrival phase (searching, bridging) is the slow part: about 76 fps average over the first 14000 frames at N=4.

**2-PC over TCP** (2 processes on this Mac): 12500 frames took 152 s, about 82 fps. That is the lockstep round trip at input delay 3, not CPU.

**Browser headroom (1.5-2x slower):**

- N=2 has plenty.
- N=4 with upstream's single hidden-console thread does not: 82 fps idle-field becomes 41-55 fps; in-Visit 125 fps becomes 62-83 fps, on a fast Mac.
- The sibling WASM spike measured JSPI at 1.36x native.
- What's needed: one Worker per console, sharing the air ring through SharedArrayBuffer (COOP/COEP). Per-console cost then stays about 250 fps native, roughly 125-185 fps in the browser, so 2-4x headroom.
- Expect about 1.3-1.9 cores and over 1 GB of memory for 4 wasm instances unless the ROM and overlay data are shared.

## Q2. Cold start of a Visit

Measured frames (60 = 1 s real time) in local:2 and local:4:

| step                                                                                                | frames     |
| --------------------------------------------------------------------------------------------------- | ---------- |
| Logos (not skippable by input; tapping early reaches the title menu at about 1150 instead of 1700)  | 1150       |
| Continue -> controllable on the field, incl. the save point's "Welcome back" lines                  | about 1200 |
| Walk to Pavo (RIGHT 50, UP, A)                                                                      | about 200  |
| Pavo's first-time intro (only if never met; one Yes/No to skip the repeat)                          | about 2350 |
| Host: Invite friends -> forced save ("commit your story to the adventure log") -> Rapportal open    | about 1250 |
| Guest: Visit another world -> forced save -> search -> "Could this be your destination?" -> connect | about 1500 |
| Arrival ("Bdenine has arrived!", party bar shows both)                                              | about 600  |

**What happened in the runs:**

- The first bridge attempt always failed ("Something hinders the bridging of the void"); the second succeeded. Arrival came at frame about 9700 from power-on.
- At N=4, guests arrived one at a time at about 9700, 10500 and 11500, each after retries; all four were together by 12500.
- Rule learned: the host must be on the field, not in a dialogue, when a guest bridges.

**Wall time, uncapped:**

- N=2: 11000 frames took 40 s.
- N=4: 14000 frames took 183 s (hidden-console thread bound).
- Real-time equivalent: about 160-210 s.

**Best case** (Pavo already met, no failed bridge, scripted): about 4700 frames, i.e. 78 s real time or about 20 s uncapped at N=2 native. Each extra guest adds about 900 frames, since arrivals are serialized.

**Automation:**

- Pure scripted input works, and is deterministic and bit-reproducible: CRCs are identical across repeated runs.
- It is brittle: dialogue timing, the flaky first bridge, and 30 Hz input.
- Production should be an input driver that reads emulated RAM (the walk flag at 0x02109DA4 and the dialogue/menu state) and presses the next button.
  - It runs inside the emulated frame, so every PC computes the same presses, and no inputs travel over the network during the scripted part.
  - That also removes the per-frame network round trip, so the whole start can run uncapped behind a loading screen.
- Calling the Pavo service directly is possible but needs more reverse engineering. A RAM-driven input bot is the cheaper path.
- Skipping the logos would need a boot patch (not tried). Logos are cheap: about 800 fps.

## Q3. Guest restrictions

The hooks are runtime wraps (wrap.txt -> `runtime/spike_hooks.c`, toggled by plain env vars so hidden consoles see them too). Every call is logged.

**1. Quests: `func_0206e31c(state, quest)`.**

- Code: `if (session active && my AID != 0 /*guest*/ && quest < 174) return 0; return 1`, i.e. guests may not use quests 0-173.
- The wiki's "from 174 on" reads the other way round.
- `func_0202c540` = in a session && `u16 @0x021015A0` != 0 (AID). It is effectively Session::IsGuest.
- Callers: the trigger-condition evaluator (main 0205ff..0206036c, quest-state conditions), `0206474c`, and ov017 `021b9e98`.
- Patch: return 1 (`SPIKE_QUEST_OPEN=1`). As a one-instruction patch: `main 0206e338 b3a00001` (movlt r0,#1).
- Result:
  - In a 2-PC TCP Visit with the hook on, all fingerprints stayed equal (105/106 "same", 0 different).
  - The guest's save is byte-identical on both PCs, has valid CRCs, and boots solo ("Welcome back, Bdenine!", play time advanced).
  - Same save as the unpatched run.
  - **But the gate was never called** in what the guest did (stand, talk near the counter), so the gameplay effect is unverified.
  - Next: extract questorder3.bin, find a giver on map 50101 (or any quest trigger in the host's world), and walk the guest to it.

**2. Vocation change cancelled for a guest (Party.md step 6, 0x02158214).**

- Step 6 is not a ban. It is set by ov003 `02154af4` (the Abbey service's per-frame tick) when ov017 `021959b4` returns true.
- `021959b4` = IsGuest && bit 0 (the host's slot) of `session+0x100E`. That bit is set by the session update when the link state reaches 0x14 (main `0202b7cc`).
- About 34 call sites across shops, church and other services use it.
- Reading: "I'm a guest and the host's link went down: tear the service down."
- Hook: `SPIKE_GUEST_ABORT=0` disables it. It never fired in my runs.
- Whether guests can change vocation is decided elsewhere, in step 0's event flags 0x799/0x796 (whose flags a guest reads is unknown).
- **Not tested in game:** it needs the party zoomed to Alltrades Abbey (field menu, Zoom, walk to the Abbot); I stopped at the time box. Disabling this check would likely make a guest's services survive a host disconnect, which is not what we want.

**3. Do guests' quest progress count?** ov017 `021c3bc8` sits inside `021c37a4`, which loops over 204 quests and sets only the "delivered" bit (`0206e2a0`, the DLC-received flag) from another console's bitmap. That is DLC availability sync, not progress. It wasn't called in my runs (no DQVC/DLC exchange). Nothing found yet that writes a guest's quest progress from the host.

**Sync, generally:** lockstep only requires every PC to run the same patched code. A wrap or patch is deterministic, so sync holds as long as everyone has the same build and flags. A mismatch would desync within 2 s, and the fingerprints catch it.

## Q4. Joining a Visit already in progress (assessment only)

- **The problem:** every PC must run every console. A late joiner's PC has no state for the consoles already running, so it needs a snapshot of them, or a replay of all inputs from session start.
  - Replay at N=4 (about 125 fps vs 60 real) catches up at roughly 1 s per 1 s of session already played. Fine for minutes, hopeless for hours.
- **What a native save state needs:**
  - Emulated memory, about 6 MB: main RAM 4 MB, VRAM 656 KB, WRAM, TCM, palette, OAM, IO.
  - Every device struct: timers, DMA, IPC FIFOs, GPU3D FIFO and matrices, sound, the wifi chip, the air ring, RTC base, input ring, the libslirp/WFC state. These are spread across about 40 runtime files as statics, so it is an audit job.
  - Each game thread's coroutine: a 2 MB native stack plus its ucontext.
- **Why the stacks are the hard part:** the stacks hold native return addresses and pointers. The binary is PIE with ASLR (arm64 macOS can't turn PIE off), so raw stack bytes are only valid in the same process image.
  - The emulated ARM stack also holds every pushed lr. An alternative is to snapshot only when every game thread is parked in the HLE'd thread switch, then resume each thread from its ARM context in the interpreter until it unwinds back into recompiled code. That needs the HLE to keep ARM contexts in OSThread, plus interpreter-to-recompiled re-entry. Several weeks of work, and risky.
- **Browser:**
  - With Asyncify, every suspended stack is plain bytes in linear memory, and function pointers are table indices. A snapshot is then linear memory plus mutable globals, captured at a frame boundary, valid for the identical .wasm.
  - With JSPI (the sibling's pick: faster, never hung), suspended stacks are engine-owned and cannot be serialized. Same problem as native.
  - Size: about 110 MB RSS per console natively, mostly zero pages; probably 5-20 MB per console compressed.
- **Cheapest path:**
  - Don't snapshot. A join triggers a re-Visit: everyone (host included) saves, all PCs restart the session with N+1 consoles from fresh saves, and the scripted cold start runs uncapped behind a loading screen. That costs about 20-40 s plus 900 frames per guest.
  - DQIX itself already supports a guest arriving at a host who has guests, so mid-Visit join is a runtime problem, not a game one.
  - A guest's progress in the host's world must reach its save first. Check whether the game saves it on return home; not verified.

## Production estimate (rough, one developer)

| piece                                                                                                                               | estimate                                             |
| ----------------------------------------------------------------------------------------------------------------------------------- | ---------------------------------------------------- |
| RAM-driven start-Visit bot (title, Continue, Pavo, invite/visit, retry the bridge), deterministic, uncapped behind a loading screen | 1-2 weeks                                            |
| Browser: one Worker per console, air ring in SharedArrayBuffer, session over WebSocket/relay (port session.c)                       | 2-4 weeks on top of the WASM port                    |
| Restriction lifts: quest gate (1 instruction) plus proper in-game verification; vocation research (Abbey test, step-0 flags)        | 1 week                                               |
| Join in progress via re-Visit                                                                                                       | 1 week once the bot exists                           |
| Join in progress via real save states                                                                                               | 3-6 weeks, and likely forces Asyncify in the browser |

Deliverables are in this folder:

- `tools/` (runners, savetool, contact sheets), `runs/` (logs, dumps, input scripts).
- `runtime-changes.patch` and `spike_hooks.c`.
- The saves in `../saves/`.
