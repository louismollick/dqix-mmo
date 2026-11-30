# Build on the dqix-enhanced recomp, with other players as Ghosts

Each player runs the whole original game (sackchief/dqix-enhanced, a static
recompilation built from their own ROM) as their Home World, and the MMO is a
layer around it: other players on the same Map are drawn as Ghosts, and a
Party plays together through DQIX's own co-op (a Visit to the Host's world).

We chose this over a reimplementation (dq9-rust style, where a server owns one
truly shared world) because the recomp runs all of DQIX today, while a
reimplementation means rewriting ~12k game functions before the full game is
playable.

## Consequences

- Story progress is personal, like PokeMMO. Guests on a Visit don't advance
  their own story; their Hero keeps what it earns.
- The server never runs the game (it can't legally hold ROM-derived code), so
  clients are trusted: no item trading or marketplace. (Changed by ADR 0006:
  an operator may run a shadow of every solo game, built from their own ROM.)
- Ghosts are drawn by the engine, outside the game's own object list, so
  there is no player cap per Map beyond what the network and GPU allow.
