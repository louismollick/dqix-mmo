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
  clients are trusted: no item trading or marketplace. (Changed by ADRs 0006
  and 0007: the server runs a copy of every game, solo and Visits, built from
  its operator's ROM, and stores only that copy's saves.)
- Players on a Map are split into Channels (LIMITS.channelSize); each game
  draws only the nearest few (ghost.h GHOST_MAX).
