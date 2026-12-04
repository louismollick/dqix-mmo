# 7. Every game's saves are its server copy's

## Context

ADR 0006 made the shadow optional: without SHADOW_URL the pages stored their
own saves, as before. The only deployment always runs one, so that path ran
only in local dev, and a save bug reproduced locally got fixed in code the
site never runs. Two save paths also meant two of everything around them: the
page's saver with its retries and leases, the Visit's staged save and flush,
the Visit room storing a gone player's save from the other PCs, and a branch
on "is there a shadow" in each.

## Decision

The server requires SHADOW_URL and SHADOW_SECRET, and every game, solo or on
a Visit, has its copy on the shadow host, which stores its saves. Pages
store none. `bun run dev` starts a shadow host from source (built from your
ROM in `rom/`), and e2e scripts run against a stack of their own
(`apps/web/e2e/run.ts`) with one too.

## Consequences

- Hosting the site without a shadow host is no longer possible: whoever runs
  it runs the game's code on a machine of theirs (ADR 0006's "the operator's
  call" is made: yes).
- Local dev needs the ROM in `rom/` and the shadow host's build of the game
  (a few minutes the first time, and after each engine change: restart
  `bun run dev` then).
- A game's clock is the time now (the shadow host checks it). e2e scripts
  still pin it, so their games replay alike: the page takes a pinned DQIX_RTC
  in dev, and only the e2e stack's shadow host (SHADOW_ANY_CLOCK=1) accepts it.
- Games in dev and e2e boot as in production (the shadow's wide cull among
  them), so field monsters move as they do for players.
- Server tests run against a stand-in shadow host (apps/server/src), with no
  ROM.
