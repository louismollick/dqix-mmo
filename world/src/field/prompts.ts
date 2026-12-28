import { atan2, mul, normalize, type Point, Q, scale } from "@dqix/rom/contact";
import { signed } from "@dqix/rom/walk";
import type { Hero } from "../hero.ts";
import type { Container } from "./loot.ts";
import { looted } from "./loot.ts";
import { contains, reduce, type Zone } from "./map.ts";

type Facing = Point & { yaw: number };
function angle(from: Facing, to: Point) {
  const d = normalize(to.x - from.x, to.y - from.y, to.z - from.z);
  return signed(reduce(atan2(d.x, d.z)) - from.yaw);
}

// The nearest facing wins before the lid state is tested. An open chest
// can therefore obscure a closed chest rather than passing the prompt on.
export function chestPrompt(hero: Hero, loot: Container[], at: Facing) {
  let best = 12868,
    chosen: Container | undefined;
  for (const c of loot) {
    if (c.kind !== "chest" && c.kind !== "blue") continue;
    const { x, y, z } = c.point,
      dx = x - at.x,
      dz = z - at.z;
    if (Math.abs(y - at.y) > Q || mul(dx, dx) + mul(dz, dz) > 6144) continue;
    const diff = Math.abs(angle(at, { x, y: 0, z }));
    if (diff >= best) continue;
    best = diff;
    chosen = c;
  }
  if (!chosen || looted(hero, chosen)) return;
  const offset = Math.abs(angle(at, chosen.point));
  if (offset < 3217) return { container: chosen, offset };
}
export function breakablePrompt(loot: Container[], broken: number[], at: Facing) {
  let best = 3217,
    chosen: Container | undefined;
  const p = { ...at };
  for (const c of loot) {
    if ((c.kind !== "pot" && c.kind !== "barrel") || broken.includes(c.id)) continue;
    const { x, y, z } = c.point,
      dx = p.x - x,
      dz = p.z - z;
    if (Math.abs(y - p.y) >= Q) continue;
    const d = Math.round(Math.hypot(dx, dz));
    if (d >= 5120) continue;
    if (d < Q) {
      const push = scale(normalize(dx, 0, dz), Q);
      p.x = x + push.x;
      p.z = z + push.z;
    }
    const diff = Math.abs(angle(p, { x, y: 0, z }));
    if (diff >= best) continue;
    best = diff;
    chosen = c;
  }
  if (chosen) return { container: chosen, offset: best };
}
export function furniture(zone: Zone, at: Facing) {
  const cupboard = zone.features.findLast((f) => f.kind === 5 && contains(f, at));
  // Cupboards submit a signed angle and books retain the default offset.
  // Later prompts win ties, so a book can replace only an exactly rearward one.
  const offset = cupboard ? angle(at, cupboard.center) : 12868;
  if (cupboard && offset < 12868) return { feature: cupboard, offset };
  let best = 8365,
    choice = cupboard;
  for (let i = zone.features.length - 1; i >= 0; i--) {
    const f = zone.features[i];
    if (f?.kind !== 8 || !contains(f, at)) continue;
    const diff = Math.abs(signed(f.facing - at.yaw));
    if (diff < best) {
      best = diff;
      choice = f;
    }
  }
  if (choice) return { feature: choice, offset };
}
