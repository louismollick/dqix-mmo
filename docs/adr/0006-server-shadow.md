# The server runs its own copy of every game, and keeps only its saves

ADR 0001 left the server trusting every client, so nothing a player owned
could be traded. To check a game we run it a second time: while a Hero is
played solo, a shadow host on the operator's machine (apps/shadow) runs the
same session from the same save, and the Hero's saves are the ones that copy
writes. The page sends what the game took from outside each frame, its
journal (engine/runtime/journal.c), never its saves.

A Visit needs no journal: its consoles already take nothing from outside but
the buttons the Visit room relays (ADR 0004). So the room itself opens the
shadow host's Visit socket, starts every console from its Hero's save as the
server has it (the pages boot the same bytes), and passes it every
console's buttons as it relays them; a gone player's console gets the words
the PCs still there fill in. The shadow host runs the Visit's consoles in one
process, as the native harness does (DQIX_SESSION=shadow:N, session.c), and
stores each player's save once their console is home at the Visit's end,
after the companion cut every PC also makes at boot, and its restore
(packages/protocol visit-save.ts). It sends the room every console's
fingerprints, and the room compares each PC's with those instead of with
each other's: a PC whose own console differs is caught. Its lease is void,
as a solo game's, and it is gone from the Visit: the others play its console
home, and the server's copy stores nothing for it.

The journal carries everything the page does to the game (journal.c lists
it), and every 120 frames a fingerprint of main RAM. What it can't carry is
fixed for both copies at the start: the clock (checked against the
server's), the wide culling side (a Visit's, 43), DQVC's week (the server's calendar,
checked the same way) for the built-in Wi-Fi both run, and the game's
language (its memory differs by language; a Visit's consoles each run in
their player's). A solo game boots on
the title screen before its Hero is picked, and their save goes into it
before the title's menu reads the card (until then its memory is the same
whatever card it booted with; ui/GameView.tsx HOLD_AT holds it there), so
the server's copy, which boots with that save, takes a clock started up to 15
minutes ago (TITLE_WAIT_S), DQVC's week from then, and a journal that
brings all those frames at once (its pace counted from that boot). Past
that the page starts the game again with the Hero. A new Hero's game boots
from the card as the game sets it up (save.ts emptyCard), in both copies. If a fingerprint differs, the player's
game computed something the game wouldn't have: the shadow tells the server,
which voids the lease, so nothing after the last stored save counts. The
cheat is never saved; that is the rollback. The fingerprints only make it
quick and visible: since the saves are the shadow's own, a game that faked
them (running an honest copy beside a cheating one) still saves nothing but
what its inputs made.

The shadow draws no picture and makes no sound (DQIX_SHADOW): only what the
game itself computes, checked equal to a full copy. With direct RAM access in
the generated code and coroutine switches without system calls, one copy
runs about 26 times real time on an ARM VPS core (Neoverse N1), and 30 copies
kept real time on 2 cores with about 8 MB of memory each. The image carries
no game code: it builds the game from the operator's ROM at its first start,
as each player's browser does.

We chose this over checking what clients report against public tables (an
"item ledger"): the client is open source, so its claims can be forged, and
edits the ledger doesn't watch still turn into real loot. A copy of the game
catches every change the inputs don't explain without any rule about the game.

## Consequences

- The server runs game code, on a machine its operator controls and built
  from their own ROM (ADR 0001 kept it off the server). Whether that is
  acceptable is the operator's call. (Superseded by ADR 0007: every game has
  its server copy, and the server requires SHADOW_URL.)
- Each solo player online costs a share of a CPU core on the shadow host
  (MAX_SESSIONS), and a Visit one per player. The host being down means solo
  games aren't saved and Visits don't start; a Visit whose server copy stops
  ends.
- Each stored save says where it came from (HeroRow.source) and which
  session wrote it. Every Hero starts as a new game: a save can't be
  brought in. Every save is the shadow's, Visits included (ADR 0007).
- A Visit's shadow runs every console besides the first from its own copy
  of the game's library (dqixcore.so, as the native harness): the shadow's
  build compiles everything position-independent on Linux, and each Visit
  copies the library once per Guest while it plays.
- A gone player's console is played home with the words the first PC still
  there sends, which can only be the markers that send it home (never
  buttons): a modified page could send others first. That only changes how
  the gone player's console gets home (the game still computes it), and the
  PCs that disagree end the Visit without anyone caught: a PC is caught only
  when its own console differs while it agrees about every gone one.
- One writer per lease: the lease a Visit starts with takes only that
  Visit's tickets (the room's), so the solo ticket its page also got can't
  start a session or store a save under it.
- Guest cards come from other players' pages (Canvassing), and the shadow
  takes them as the page did. The Map room keeps a card's treasure map only
  when the sender's stored save holds it, cleared (the treasure-map
  registry, apps/server/src/registry.ts), so a map made up in a page doesn't
  reach anyone else. A page can also hand its own game a made-up card (the journal carries it, and the
  shadow takes it): forged cards count as guests canvassed, and a forged map
  can land in that player's own save. The registry credits a
  discovery only when the Hero's saves held the map nameless first
  (as a grotto boss hands it out), and the engine takes no shared map
  without its finder's and clearer's names (canvass.c map_ok: only cleared
  maps are shared), so no card, forged or not, earns credit. A forged map is
  still listed and its clears count. Taking only cards the room relayed
  would close that; it is left for later.
- The page picks its clock's zone (within the server's time, any offset
  of up to 14 hours): a player can choose the time of day at each start.
- A dropped connection (a phone's tab suspended, a laptop asleep, a network
  change) doesn't end the session at once: the server's copy waits 10
  minutes (RESUME_MS) for the page to come back to it, and the page sends
  again the journal the server's copy hadn't said it has. Past that it ends,
  and nothing more is saved until the page reloads, from the last stored
  save. A page that leaves (a reload, a closed tab, off to a Visit) closes
  its socket with 1000 on `pagehide`, and its session ends at once; one that
  never could (a tab the phone killed while suspended) holds its share of
  the host for those minutes, running and storing what came as before.
- The page and the shadow must run the same engine: the page's build sends
  its version (a hash of the engine's source), and another one isn't checked
  (the page is told it's outdated and reloads, never a catch). Deploy the site
  and update the image together: the deployed server runs each shadow version
  in a slot of its own, and each version of the site names its slot, so a
  deploy starts the new one beside the old, which drains (README "Hosting the
  shadow").
- The shadow can't follow a sound capture (it decodes no sound): a game
  that starts one ends its session with an error. None happened in the
  scenes tested (the title, fields, battles, menus, Ghosts); a scene that
  does would show up as that error, never as a catch.
- A difference before any fingerprint agreed is reported as a game the
  shadow can't follow, not a cheat; the host refuses to start with any ROM
  but the one players must have.
- Anything the page can do to the game must go through the journal, or the
  honest player is caught. The e2e (apps/web/e2e/shadow.ts) and the native
  test (engine/tests/shadow/run.sh) play with Ghosts, menus and battles. On a
  Visit, anything a page does to a console must go through its buttons:
  test hooks (DQIX_VISIT_TEST, DQIX_POKE, a dev Visit without the bot) make
  a page differ from the server's copy. The Visit e2e
  (apps/web/e2e/visit-shadow.ts) and the native harness's --shadow play a
  Visit with battles and End Visit.
- Bots and RNG manipulation are real play: they replay fine.
- A journal may run ahead of real time only by a little (journal.c
  AHEAD_SLACK, plus the clock's slack), so a page can't play faster than
  the game is played. A new Hero's first session gets 10 more minutes
  (OPENING_SKIP_S): the page skips the opening's scenes by running them
  unpaced, unseen and silent, as the shadow runs every frame (the same
  frames and buttons, so it replays fine). Only a session that starts with
  no save stored gets it, so it can't be had again once the Hero has saved.
- The built-in Wi-Fi (DQVC) runs inside both copies, sealed: only the server
  built into the engine, the virtual router's DHCP and ARP, all in game time.
  It must compute the same in the page's WebAssembly and the shadow's native
  build: libslirp once didn't (its IP header overlay assumed 8-byte
  pointers), so every connection was caught. e2e/dqvc.ts connects and buys.
