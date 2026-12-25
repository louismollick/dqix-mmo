import { rollGrotto, type Tables } from "@dqix/rom/treasure";
import { tierOf } from "@dqix/wire/collection";
import type { TreasureAnnouncement } from "@dqix/wire/social";

export function treasureLine(tables: Tables, { name, achievement, map }: TreasureAnnouncement) {
  const details =
    map.kind === "regular"
      ? rollGrotto(tables, map.seed, map.quality)
      : { ...map, name: tables.legacy[map.boss - 1] };
  const tier = tierOf({ ...details, kind: map.kind });
  const did =
    achievement === "both"
      ? "discovered and cleared"
      : achievement === "discovery"
        ? "discovered"
        : "is the first to clear";
  return `${name} ${did} ${details.name} Lv ${details.level}, a ${tier.name} map!`;
}
