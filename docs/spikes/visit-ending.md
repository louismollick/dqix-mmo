# Spike: ending a Visit with 3-4 players

**Verdict:** the Guests still in the Host's world wedged once one went home,
because of two bugs in our wireless chip (ported from melonDS, which has
both) and a timing problem left after fixing them. The Visit bot now has
every Guest talk to Pavo at the same frame, and the Host goes out of range
if it isn't saved in time. A player whose game still doesn't get home is
told on the page that the Visit wasn't saved.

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
