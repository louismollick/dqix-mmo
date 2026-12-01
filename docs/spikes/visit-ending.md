# Spike: ending a Visit with 3-4 players

**Verdict:** the Guests still in the Host's world wedged once one went home,
because of two bugs in our wireless chip (ported from melonDS, which has
both) and a timing problem left after fixing them. The Visit bot now has
every Guest talk to Pavo at the same frame, and the Host goes out of range
if it isn't saved in time. A player whose game still doesn't get home is
told on the page that the Visit wasn't saved.

**Later:** the timing problem was the Guest's ARM7 reading the wifi chip
far too slowly. Fixed, and the same-frame ending and the Host's out-of-range
fallback are gone: see "The cause, found later" at the end.

Machine: M4 Pro, macOS 25.6. Saves `saves-party1/qr0..3.sav` (Adenine,
Bdenine, Cdenine, Ddenine in the Quester's Rest). Native runs: `local:N`,
`DQIX_VISIT_BOT=1 DQIX_VISIT_LEAVE=6000 DQIX_LOCKSTEP=1`. Browser runs:
`apps/web/e2e/visit.ts --end`.

## What went wrong

With 4 players, ending one Guest at a time: Ddenine (console 3) went home
fine ("Ddenine has returned home"), then the other two froze. Cdenine's
"Then I shall open the Rapportal..." stopped typing, and about 250 frames
later the Host showed "Cdenine has disappeared", "Bdenine has disappeared".

`DQIX_AIRLOG` (every console's radio, per frame window) showed the chain:

1. **The departing Guest stops answering ~55 frames before it says
   goodbye.** At f6484 Ddenine's firmware clears its AID and queues its
   deauthentication, but only sets TXREQ for it at f6540 (the firmware's
   choice, not our TX slots).
2. **Meanwhile the Host retries every CMD to it**, so 2-3 CMD+ACK pairs
   (530 bytes each) a frame reach the other Guests instead of one. Their
   CMD has a client mask without them.
3. **Those CMDs filled the other Guests' RX rings.** Their firmware drains
   the ring (two entries) only after an exchange it was polled in, about
   3 ms after the ACK. Unpolled retries added entries it never took out.
4. **The ring then overflowed into unread data.** A 516-byte CMD landed in
   exactly 516 free bytes (write 0x189C to 0x1AA0, read cursor 0x1AA0). Our
   chip checked "full" only between halfwords, never on the last one, so
   the write cursor caught up with the read cursor: "empty" to the
   firmware. The next frame overwrote unread entries, and the firmware's RX
   parser went off into garbage (read cursor 0x0004, then 0xFFFF, 0x5A5A,
   3529 cursor writes in 55 frames). From then on it armed no MP replies:
   only empty ones went out, and the Host dropped those Guests.

## Fixes in the chip (`engine/runtime/wifi.c`)

- **RX ring:** a frame is stored only if its header, data and padding fit
  with the write cursor staying behind the read cursor (GBATEK: the
  hardware writes "without exceeding READCSR"). melonDS has the same check
  as ours, with a TODO.
- **CMDs that don't poll this client aren't stored.** GBATEK doesn't say.
  The evidence: the firmware still reacts to such a CMD as it goes by (it
  re-arms its reply at the CMD's end even when it isn't stored), and it
  never drains entries for exchanges it wasn't in. Real DS multiplayer
  would lose its link on any lost reply if the hardware stored them.
  With this, no ring overflows in any run.

Also checked and left alone: GBATEK says REPLY1 always moves to REPLY2 on
a CMD (a conditional move was tried and reverted). An RXBUF-full statistics
counter (IRQ 4 at 0x80) was tried. The firmware got the interrupt but still
didn't drain, so it was dropped.

## What still went wrong, and the bot's answer (`engine/runtime/visit_bot.c`)

Even without overflows, a Guest still talking to Pavo while another one's
link dropped often wedged (its game stopped handing data to the radio, or
it stood frozen in place). One at a time, 3 browser runs of 4 players
saved 4, 3 and 2 of them. That timing comes from how fast the firmware gets
the CPU after an interrupt (see 3 above), which wasn't worth chasing further.

- **Every Guest talks to Pavo at the same frame**, so they say Yes to
  "return to your own world" together. The End Visit input carries the
  frame (`VISIT_LEAVE_BIT | frame`, 600 frames ahead). The PC that ends the
  Visit picks it and the others copy it, so it's the same frame on every
  PC. Natively, with all Guests at one frame, 3 and 4 players always got
  home. In the browser each console sees End Visit a few frames apart (the
  network), so without the shared frame they don't line up.
- **The Host goes out of range** (`wifi_out_of_range`, both directions, at
  the same frame on every PC) if it hasn't saved 1500 frames after the end
  began. Its Guests are home by then. It is usually closing its Rapportal,
  which doesn't need the radio, so this fires in normal runs too and does
  no harm. It is there for a case seen in the browser: a Guest's departure
  that never reached the Host's game, so its party stayed at 2 and Pavo
  wouldn't close the Rapportal. Out of range, its game drops whoever it
  still counts. Sending it out of range as soon as its party was 1 was
  tried: in the browser that came before its Guests had finished leaving,
  and cut them off.
- **At Pavo, the bot taps Up before A.** In one 3-player run the Host,
  standing on its spot since the Visit began, pressed A at Pavo for
  minutes without a word from him: it wasn't facing him.
- **The frame End Visit arrives on presses no buttons.** The bits under
  `VISIT_LEAVE_BIT` are the frame now, and handing them to the game as
  that frame's buttons opened the Host's records menu in one run, stalling
  its ending.

Tried and dropped: ending with the Host out of range right away, so the
Guests' games handle a lost Host. With 4 players natively they all went
home ("A communication error has occurred.") and saved, but with 2 and 3
players, and in the browser, the Guests never noticed the loss.

## Evidence that the saves hold what was earned

`DQIX_POKE=2,5800,020f6d48,99999` gives Cdenine 99999 gold mid-Visit
(GameState at 0x020F33D8 in the USA build, gold at +0x3970). After End
Visit at f6000, native 4 players: every save is sealed, play time went from
98:32:44 to 98:34:43-45 (past the save the game makes when entering), and
Cdenine's save has 99999 gold in both slots, the others 38754. In the
browser, `e2e/party.ts` checks the same through play time: each kept save
has more than the one written when entering the Visit.

## The bridge retry

`DQIX_AIR_DEAF=1,3460,3700` (2 players) makes the Guest deaf while it
bridges. Its screen shows "Something hinders the bridging of the void
between this world and that of Adenine.", the game searches again, the bot
picks Adenine's world again, and the Guest arrives at f4553 instead of
f3904. The Visit then ends and saves normally. Native only: in the browser
a test switch would have to reach every PC's copy of that console.

## Numbers (browser, `visit.ts --end`, final code)

| players | runs | everyone home and saved, after End Visit |
| ------- | ---- | ---------------------------------------- |
| 2       | 1    | 18 s                                     |
| 3       | 2    | 22 s, 24 s                               |
| 4       | 4    | 40 s, 41 s, 39 s, 39 s                   |

The 2-player run and three of the 4-player ones came before the last
change (Up before talking to Pavo, above).

`e2e/party.ts` (2 players, Start Visit from the Party), twice, the second
on the final code: everyone in after 22 s, home and saved 18 s after End
Visit.

## Left open

- Why the firmware wedges when another Guest's link drops mid-handshake
  (the 3 ms drain delay). The aligned ending avoids it, it doesn't fix it.
- Why a Guest's departure sometimes doesn't reach the Host's game (the
  Host's out-of-range fallback covers it, untested since the frame fix).

## One Guest leaving while the others stay (later spike)

Asked again: could one Guest go home while the Host and the other Guests
play on? Natively, with only that Guest's ending (the others standing still,
out of dialogue): 0 of 5 runs with 3 players and 0 of 2 with 4 kept the
staying Guests; the leaver always got home and saved. From the radio trace
(3 players, Guest 2 leaving): Guest 2 stops answering 13 frames before its
goodbye; the Host's retries reach Guest 1 only as acknowledgements, and its
firmware re-queues its last reply on each; right after the goodbye the Host
polls Guest 1 twice within 3.4 ms, while its firmware needs about 8 ms to
ready the next reply, so both get an empty one, and it never queues a reply
again. A Host waiting 8 ms before each new poll got 2 of 4 runs through with
3 players, but other leave timings then fail differently (the leaver goes
quiet much earlier and the Host's own game stops sending). Closing that is
about how fast the recompiled processors answer interrupts, not wifi.c, so
the ending stays all-or-nothing.

## The cause, found later

The Guest's radio was slow, not the radio itself. A DS's ARM7 firmware copies
each frame it receives out of the wifi chip's memory 2 bytes at a time. Every
ARM7 read of the wifi chip used to count as a status poll (`io7.c`,
`time_poll`): every 4th one handed the ARM9 the rest of the scanline. Copying
one exchange (the Host's CMD and its ACK, about 290 reads) took about 70
scanlines, 4.6 ms, where a DS takes about 0.1 ms. So a Guest was late with
every reply, and the Host's two quick polls right after another Guest's
goodbye both found it unready (the 8 ms above). Now a wifi access costs the
ARM7 8 cycles (16 for 32 bits), like any instruction, and the ARM7 hands over
when its cycle budget runs out.

Native runs after the fix (test saves from DQIX/editor's demo save):

- **One Guest goes home, the others play on** (their party right on every
  console) and end later: 6 of 6 with everyone saved. 3 players: Guest 2 at
  +0, +200, +1500, Guest 1 at +900; 4 players: Guest 3 at +0, Guest 2 at +600.
- **4 players, Guest 1 home first**, the other two later: 600 frames apart,
  1 of 1; together or 20 frames apart, 0 of 2 (see "Still open").
- **End Visit as the app does it** (back to the Quester's Rest, then the
  end), 3 and 4 players: 2 of 2. Before: 3 players 0 of 1, the Guests never
  saved.
- **`end` straight away**, 3 players, and **`battle,end`**, 4 players: 2 of 2.
  Before: 3 players, the Host never saved.
- **2 players `--twice` and `battle,end --shadow`**: every fingerprint the
  same (130 and 158), and the server's copy's saves the same.
- **In the browser** (`e2e/visit.ts --end`): 3 players, everyone home and
  saved 31 s after End Visit; 4 players, 46 s. `e2e/dqvc.ts` (the game's own
  Wi-Fi): connected, this week's stock, a purchase.

Arrival is the same frames or within 3 frames, and a 3-player run takes about
40% of the wall time it did.

What that let go:

- **Every Guest talking to Pavo on the same frame.** Guests now go home
  whenever they get to Pavo; End Visit's input is the bit alone, without a
  frame under it.
- **The Host going out of range** 1500 frames into the ending. Natively it
  never helped: the Host's game kept counting the Guest it had missed.
- **The host's longer post-beacon window** (24 ms more, for 3-4 players to
  get together). Every run above passed without it, with the same arrival
  frames.

Still open then: with 4 players, once Guest 1 has gone home alone, the Host's
game could miss one of the other two going home when they left close together
(3 or 20 frames apart: missed; 600: fine). Its party then stayed at 2 and it
never saved. See the next section.

## Two Guests leaving close together: the game's own bug

Not the radio this time. The Host's game keeps, per association id (AID), the
player slot it holds (`net` = 0x020FEFEC, slots at +0x1038). Once a frame
(func_0202b2f0) the Host gives every AID that is linked over the radio but
holds no slot the first free slot: that is how a Guest joins. Its party is
counted again (func_ov017_02191234: one member per slot whose AID is
present) only when a player comes or goes.

A Guest going home says goodbye in its game data; the Host frees its slot
(func_0202c21c) and counts its party. The Guest's own game drops the radio
link (WM_EndMP, WM_Disconnect) about 70 frames later, after its exit. In
between, the join step gives it a slot again. Traced in the repro (Host's
slot table, then its party count):

- f11041: Guest 2 (AID 3) leaves, party 3 -> 2.
- f11042: AID 3 is still linked, so it takes slot 1 (Guest 1's, free).
- f11043: Guest 3 (AID 2) leaves, party counted with AID 3 back in it: 2.
- f11110, f11122: the two links drop and their slots are freed for good,
  with no recount. The party stays at 2.

With one Guest leaving, or two whose goodbyes land on the same frame (the
3 and 4 player End Visit runs: both slots freed at f7019, the re-joins at
f7020 and f7022 counted by nothing), it does no harm. So it was never about
Guest 1 leaving first, only about two goodbyes on different frames less than
about 70 frames apart (Yes to Pavo 25 and 51 frames apart failed, 102 passed).

A DS does the same. The Host's radio bitmap (0x021015AA) changes only on
connect and disconnect, the Host never asks for a disconnect, and each Guest's
deauthentication goes out the frame its game asks for it (Guest 2's) or 12
frames later (Guest 3's). So the fix is to the game, through `wrap.txt`
(`runtime/visit_net.c`): the join step skips an AID the game freed while its
link was up, until that link drops. The slot freed at a goodbye stays free.

Native runs, without the fix -> with it:

- **4 players, Guest 1 home first**, the other two together and 1, 10, 20,
  40, 100 and 600 frames apart: before, together, 20 and 40 failed, 100 and
  600 passed (1 and 10 not run); with it, 7 of 7.
- **Guests ending 20 frames apart, nobody gone before**: 3 players (Yes 26
  frames apart), failed -> passes; 4 players, Guest 1 first and Guests 2 and
  3 together (Yes 25 frames apart), failed -> passes. 1 frame apart, they
  reach Pavo on the same frame and pass either way.
- **A Guest that can't bridge at first** (`DQIX_AIR_DEAF=1,3460,3700`, 2
  players): it tries again, arrives, and both save.
- **End Visit as the app does it**, 3 and 4 players; **one Guest goes home,
  the others end later** (4 players: Guest 3 first or Guest 2 first; 3
  players: Guest 2 first); **`battle,end`**, 4 players: all pass with it.
- **2 players `battle,end --twice`**: 158 fingerprints the same, 0 different.
