import { rollGrotto, type Tables } from "@dqix/rom/treasure";
import {
  REGISTRY_PAGE,
  type RegistryRow,
  TIERS,
  type TierId,
  type TreasureMap,
  tierOf,
} from "@dqix/wire/collection";
import { useEffect, useMemo, useState } from "react";
import { NUM, TABLE } from "./kit";
import { Sword } from "./Sword";

export function describe(tables: Tables, map: TreasureMap) {
  if (map.seed !== null && map.quality !== null)
    return { ...map, ...rollGrotto(tables, map.seed, map.quality) };
  return { ...map, name: tables.legacy[map.boss - 1] ?? "" };
}

export function RegistryPage({ tables }: { tables: Tables }) {
  const [tier, setTier] = useState<TierId | undefined>(undefined);
  const [q, setQ] = useState("");
  const [min, setMin] = useState("");
  const [rows, setRows] = useState<RegistryRow[] | null>(null);
  const [error, setError] = useState<string | null>(null);

  useEffect(() => {
    const controller = new AbortController();
    fetch("/api/registry", { signal: controller.signal })
      .then((response) => {
        if (!response.ok) throw new Error("Couldn’t load the Registry.");
        return response.json();
      })
      .then(setRows, (e: unknown) => {
        if (!controller.signal.aborted) setError(String(e));
      });
    return () => controller.abort();
  }, []);
  const ordered = useMemo(
    () =>
      rows
        ?.map((row) => {
          const map = describe(tables, row.map);
          const tier = tierOf(map);
          return { ...row, name: map.name, level: map.level, tier: tier.id, rank: TIERS.indexOf(tier) };
        })
        .sort((a, b) => a.rank - b.rank || b.level - a.level),
    [rows, tables],
  );
  const query = q.trim().toLowerCase();
  const maps = ordered
    ?.filter(
      (m) =>
        (!tier || m.tier === tier) &&
        m.level >= (Number(min) || 0) &&
        [m.name, m.discoverer, m.map.discoveredBy].some((s) => s?.toLowerCase().includes(query)),
    )
    .slice(0, REGISTRY_PAGE);

  const field =
    "rounded-md border-2 border-rim-edge bg-black/40 px-2 py-0.5 font-bold placeholder:text-grey focus:border-rim focus:outline-none";
  return (
    <div className="registry">
      <div className="mb-2 flex flex-wrap items-center gap-x-3 gap-y-2">
        <div className="tiers choices w-full max-sm:text-[12px] max-sm:gap-x-[1.95em]">
          {[undefined, ...TIERS.map((t) => t.id)].map((id) => (
            <button
              key={id ?? "all"}
              type="button"
              className={`choice ${tier === id ? `on ${TIER_TONE[id ?? "all"]}` : "text-grey hover:text-white"}`}
              title={TIERS.find((t) => t.id === id)?.how}
              onClick={() => setTier(id)}
            >
              {tier === id && <Sword menu />}
              {TIERS.find((t) => t.id === id)?.name ?? "All"}
            </button>
          ))}
        </div>
        <input
          type="search"
          placeholder="Map or Hero"
          value={q}
          onChange={(e) => setQ(e.target.value)}
          className={`typing min-w-0 flex-[1_1_160px] ${field}`}
        />
        <input
          type="number"
          min={1}
          max={99}
          placeholder="Lv"
          value={min}
          onChange={(e) => setMin(e.target.value)}
          className={`typing w-20 ${field}`}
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
                  {m.discoverer ? (
                    m.discoverer
                  ) : (
                    <span className="text-grey">{m.map.discoveredBy ?? ""}</span>
                  )}
                </td>
                <td className="sm:whitespace-nowrap">
                  {m.clearers.join(", ")}
                  {m.clears > m.clearers.length && (
                    <span className="text-grey" title="More clears, past the first five">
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
