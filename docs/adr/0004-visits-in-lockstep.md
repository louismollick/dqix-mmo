# A Visit runs every console on every PC, in lockstep

On a Visit each player's browser runs all the Party's DS consoles, one Web
Worker and wasm instance each, joined by a SharedArrayBuffer "air"
(engine/runtime/air.c). Only buttons travel: each PC sends its own console's
buttons per frame through a Visit room on the server, which relays them and
compares every PC's memory fingerprints with the server's copy's (ADR 0006).
The consoles share one copy of the ROM (rom_read).

This is how dqix-enhanced's own online play works (session.c), and it is
deterministic: fingerprints identical to the native engine's. The Visit e2e
(apps/web/e2e/visit.ts) checks the same through the real server. The other way, one console per PC with the radio's
frames sent over the internet, would need DQIX's wireless timing to survive
internet latency; nothing here has tested that.

## Consequences

- The site must be cross-origin isolated (COOP/COEP), so Clerk sign-in uses
  redirects, and the site can't be embedded by pages that aren't isolated.
- Every PC pays for every console: about a quarter of a core each at 60 fps.
- A press reaches the game a few frames later (the input delay, from the
  worst round trip), for everyone, the Host included.
- Joining a Visit in progress means restarting it with one more console:
  JSPI stacks can't be snapshotted.
