# The server runs its own copy of every solo game, and keeps only its saves

ADR 0001 left the server trusting every client, so nothing a player owned
could be traded. To check a game we run it a second time: while a Hero is
played solo, a shadow host on the operator's machine (apps/shadow) runs the
same session from the same save, and the Hero's saves are the ones that copy
writes. The page sends what the game took from outside each frame, its
journal (engine/runtime/journal.c), never its saves.

The journal carries the frame's buttons and touch as the game read them, the
Ghost table the page writes, quick saves asked for and guest cards handed in,
and every 120 frames a fingerprint of main RAM. What it can't carry is fixed
for both copies at the start: the clock (checked against the server's), the
wide culling side (a Visit's, 43), and DQVC's week (the server's calendar,
checked the same way) for the built-in Wi-Fi both run. If a fingerprint differs, the player's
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
  acceptable is the operator's call; without SHADOW_URL nothing changes.
- Each solo player online costs a share of a CPU core on the shadow host
  (MAX_SESSIONS). The host being down means solo games aren't saved.
- Visits aren't shadowed yet: every PC already checks every console's
  fingerprints, and their pages store their own saves, but only under a
  lease the Visit room vouched for (and the shadow can't write under it: one
  writer). Each stored save says where it came from (HeroRow.source) and
  which session wrote it; HeroRow.verified holds while every save the Hero
  ever had came from the shadow (a new game played only shadowed). An
  import, a Visit or a page's own save ends it for good.
- Guest cards come from other players' pages (Canvassing), and the shadow
  takes them as the page did. The Map room keeps a card's treasure map only
  when the sender's stored save holds it, cleared (the treasure-map
  registry, apps/server/src/registry.ts), so a map made up in a page doesn't
  reach anyone else; one made up in an imported save still can. A page can
  also hand its own game a made-up card (the journal carries it, and the
  shadow takes it): forged cards count as guests canvassed, and a forged map
  can land in that player's own verified save. The registry credits a
  discovery only when the Hero's verified saves held the map nameless first
  (as a grotto boss hands it out), and the engine takes no shared map
  without its finder's and clearer's names (canvass.c map_ok: only cleared
  maps are shared), so no card, forged or not, earns credit. A forged map is
  still listed and its clears count. Taking only cards the room relayed
  would close that; it is left for later.
- The page picks its clock's zone (within the server's time, any offset
  of up to 14 hours): a player can choose the time of day at each start.
- A dropped connection (a laptop asleep, a network change) ends the session:
  nothing more is saved until the page reloads, from the last stored save.
  Reattaching a page to its running session is left for later.
- The page and the shadow must run the same engine: the page's build sends
  its version (a hash of the engine's source), and another one isn't checked
  (an error, never a catch). Deploy the site and update the image together.
- The shadow can't follow a sound capture (it decodes no sound): a game
  that starts one ends its session with an error. None happened in the
  scenes tested (the title, fields, battles, menus, Ghosts); a scene that
  does would show up as that error, never as a catch.
- A difference before any fingerprint agreed is reported as a game the
  shadow can't follow, not a cheat; the host refuses to start with any ROM
  but the one players must have.
- Anything the page can do to the game must go through the journal, or the
  honest player is caught. The e2e (apps/web/e2e/shadow.ts) and the native
  test (engine/tests/shadow/run.sh) play with Ghosts, menus and battles.
- Bots and RNG manipulation are real play: they replay fine.
- The built-in Wi-Fi (DQVC) runs inside both copies, sealed: only the server
  built into the engine, the virtual router's DHCP and ARP, all in game time.
  It must compute the same in the page's WebAssembly and the shadow's native
  build: libslirp once didn't (its IP header overlay assumed 8-byte
  pointers), so every connection was caught. e2e/dqvc.ts connects and buys
  with the shadow on.
