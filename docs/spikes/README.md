# Spikes

Throwaway experiments that answered "can this work?" before we built it.
Kept for the numbers, addresses and dead ends. Paths in them point at the
machines they ran on.

- `wasm-runtime.md`: the engine in WebAssembly; why JSPI (ADR 0002).
- `browser-build.md`: building the game from the ROM inside the tab (ADR 0003).
- `first-build-time.md`: where that first build's time goes, and making it faster on desktops and phones.
- `canvassing.md`: tag mode without the radio: guest cards.
- `ghosts.md`: reading the Hero and drawing other players in the field.
- `native-visits.md`: co-op Visits natively: cost, start time, guest limits.
- `browser-visits.md`: Visits in the browser, one Worker per console.
- `ghost-looks.md`: Ghosts in their own look, via the game's own character builder (up to 3).
- `ghost-look-limits.md`: past those 3, for full parties too: what was measured, and the build area outside the DS's memory that shipped.
- `visit-ending.md`: ending a 3-4 player Visit: two wireless chip bugs, and every Guest home at once.
- `webgl2-widescreen.md`: upstream's GPU renderer on WebGL2 and Dynamic Widescreen in the browser (`?gl=1`).
- `visit-widescreen.md`: 16:9 during Visits: wide culling at one fixed side in lockstep, and captures (the one way drawing reaches the game).
- `title-save-swap.md`: a Hero's save put in the game running on the title screen, before START: the same game as booting with it.
