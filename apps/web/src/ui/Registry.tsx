import { REGISTRY_PAGE, type RegistryEntry, TIERS, type TierId } from "@dqix-mmo/protocol/registry";
import { useEffect, useState } from "react";
import type { Token } from "../net/heroes";
import { fetchRegistry } from "../net/registry";

/**
 * The treasure-map registry (protocol registry.ts): every map seen in a
 * stored save, rarest first, with its first verified discoverer and its
 * verified clearers. A name with no verified discoverer is the one the
 * map itself carries, dim. Filters: tier, part of a map's or a finder's
 * name, lowest level. Opened from a collection page (Collection.tsx),
 * which keeps the keyboard and closes it on Escape.
 */
export function RegistryPage({ token, onClose }: { token: Token; onClose: () => void }) {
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

  return (
    <div className="collection registry">
      <div className="row head">
        <b>Treasure map registry</b>
        <button type="button" className="close" onClick={onClose}>
          Back
        </button>
      </div>
      <div className="filters">
        <div className="tiers">
          {[undefined, ...TIERS.map((t) => t.id)].map((id) => (
            <button
              key={id ?? "all"}
              type="button"
              className={`link ${id ?? ""} ${tier === id ? "on" : ""}`}
              title={TIERS.find((t) => t.id === id)?.how}
              onClick={() => setTier(id)}
            >
              {TIERS.find((t) => t.id === id)?.name ?? "All"}
            </button>
          ))}
        </div>
        <input type="search" placeholder="Map or Hero" value={q} onChange={(e) => setQ(e.target.value)} />
        <input
          className="lv"
          type="number"
          min={1}
          max={99}
          placeholder="Lv"
          value={min}
          onChange={(e) => setMin(e.target.value)}
        />
      </div>
      {error && <p className="error">{error}</p>}
      {maps && maps.length === 0 && <p className="dim">No maps</p>}
      {maps && maps.length > 0 && (
        <table className="maps">
          <thead>
            <tr className="dim">
              <th className="num">Lv</th>
              <th className="wide">Map</th>
              <th className="tier">Tier</th>
              <th>Discovered by</th>
              <th>Cleared by</th>
            </tr>
          </thead>
          <tbody>
            {maps.map((m) => (
              <tr key={m.key}>
                <td className="num">{m.level}</td>
                <td className={`wide ${m.tier}`}>{m.name}</td>
                <td className={`tier ${m.tier}`}>{TIERS.find((t) => t.id === m.tier)?.name}</td>
                <td className="who">
                  {m.discoverer ? m.discoverer.name : <span className="dim">{m.foundBy ?? ""}</span>}
                </td>
                <td className="who">
                  {m.clearers.map((c) => c.name).join(", ")}
                  {m.clears > m.clearers.length && (
                    <span className="dim" title="More clears: unverified Heroes, or past the first five">
                      {m.clearers.length ? " " : ""}+{m.clears - m.clearers.length}
                    </span>
                  )}
                </td>
              </tr>
            ))}
          </tbody>
        </table>
      )}
      {maps && maps.length >= REGISTRY_PAGE && <p className="dim">First {REGISTRY_PAGE}: narrow it down</p>}
    </div>
  );
}
