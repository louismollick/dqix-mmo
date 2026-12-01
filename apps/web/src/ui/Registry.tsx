import { REGISTRY_PAGE, type RegistryEntry, TIERS, type TierId } from "@dqix-mmo/protocol/registry";
import { useEffect, useState } from "react";
import type { Token } from "../net/heroes";
import { fetchRegistry } from "../net/registry";
import { Cursor, NUM, TABLE } from "./kit";

/**
 * The treasure-map registry (protocol registry.ts): every map seen in a
 * stored save, rarest first, with its first verified discoverer and its
 * verified clearers. A name with no verified discoverer is the one the
 * map itself carries, dim. Filters: tier, part of a map's or a finder's
 * name, lowest level. A page of the collection window (Collection.tsx),
 * which keeps the keyboard and goes back to its lists on Escape.
 */
export function RegistryPage({ token }: { token: Token }) {
  const [tier, setTier] = useState<TierId | undefined>(undefined);
  const [q, setQ] = useState("");
  const [min, setMin] = useState("");
  const [maps, setMaps] = useState<RegistryEntry[] | null>(null);
  const [error, setError] = useState<string | null>(null);

  useEffect(() => {
    let live = true;
    // Typing settles first; the rows shown stay until the new ones come.
    const t = setTimeout(() => {
      const level = Number(min);
      fetchRegistry(token, {
        tier,
        q: q.trim() || undefined,
        min: Number.isInteger(level) && level >= 1 && level <= 99 ? level : undefined,
      }).then(
        (m) => {
          if (!live) return;
          setMaps(m);
          setError(null);
        },
        (e: unknown) => live && setError(String(e)),
      );
    }, 250);
    return () => {
      live = false;
      clearTimeout(t);
    };
  }, [tier, q, min]);

  const field =
    "rounded-md border-2 border-rim-edge bg-black/40 px-2 py-0.5 font-bold placeholder:text-grey focus:border-rim focus:outline-none";
  return (
    <div className="registry">
      <div className="mb-2 flex flex-wrap items-center gap-x-3 gap-y-2">
        <div className="tiers flex w-full flex-wrap gap-x-3">
          {[undefined, ...TIERS.map((t) => t.id)].map((id) => (
            <button
              key={id ?? "all"}
              type="button"
              className={`flex items-center gap-0.5 ${tier === id ? `on ${TIER_TONE[id ?? "all"]}` : "text-grey hover:text-white"}`}
              title={TIERS.find((t) => t.id === id)?.how}
              onClick={() => setTier(id)}
            >
              <Cursor shown={tier === id} />
              {TIERS.find((t) => t.id === id)?.name ?? "All"}
            </button>
          ))}
        </div>
        <input
          type="search"
          placeholder="Map or Hero"
          value={q}
          onChange={(e) => setQ(e.target.value)}
          className={`min-w-0 flex-[1_1_160px] ${field}`}
        />
        <input
          type="number"
          min={1}
          max={99}
          placeholder="Lv"
          value={min}
          onChange={(e) => setMin(e.target.value)}
          className={`w-20 ${field}`}
        />
      </div>
      {error && <p className="error text-ko">{error}</p>}
      {maps && maps.length === 0 && <p className="text-grey">No maps</p>}
      {maps && maps.length > 0 && (
        <table className={`maps ${TABLE}`}>
          <thead>
            <tr className="text-grey">
              <th className={NUM}>Lv</th>
              <th className="w-full">Map</th>
              <th className="max-sm:hidden">Tier</th>
              <th>Discovered by</th>
              <th>Cleared by</th>
            </tr>
          </thead>
          <tbody>
            {maps.map((m) => (
              <tr key={m.key}>
                <td className={NUM}>{m.level}</td>
                <td className={`wide ${TIER_TONE[m.tier]}`}>{m.name}</td>
                <td className={`whitespace-nowrap max-sm:hidden ${TIER_TONE[m.tier]}`}>
                  {TIERS.find((t) => t.id === m.tier)?.name}
                </td>
                <td className="sm:whitespace-nowrap">
                  {m.discoverer ? m.discoverer.name : <span className="text-grey">{m.foundBy ?? ""}</span>}
                </td>
                <td className="sm:whitespace-nowrap">
                  {m.clearers.map((c) => c.name).join(", ")}
                  {m.clears > m.clearers.length && (
                    <span
                      className="text-grey"
                      title="More clears: unverified Heroes, or past the first five"
                    >
                      {m.clearers.length ? " " : ""}+{m.clears - m.clearers.length}
                    </span>
                  )}
                </td>
              </tr>
            ))}
          </tbody>
        </table>
      )}
      {maps && maps.length >= REGISTRY_PAGE && (
        <p className="mt-2 text-grey">First {REGISTRY_PAGE}: narrow it down</p>
      )}
    </div>
  );
}

/** Each tier's colour: the map's name and its filter alike. */
const TIER_TONE: Record<TierId | "all", string> = {
  all: "text-white",
  legendary: "text-legendary",
  rare: "text-title",
  uncommon: "text-white",
  common: "text-grey",
};
