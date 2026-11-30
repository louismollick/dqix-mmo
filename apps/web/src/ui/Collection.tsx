import {
  byBest,
  CATEGORIES,
  CATEGORY_NAMES,
  type Collection,
  TITLES,
  titleName,
} from "@dqix-mmo/protocol/collection";
import type { HeroCollection } from "@dqix-mmo/protocol/heroes";
import { useEffect, useRef, useState } from "react";
import { vocationName } from "../game/vocations";
import { fetchCollection } from "../net/collection";
import type { Token } from "../net/heroes";
import { RegistryPage } from "./Registry";

const pct = (have: number, total: number) => `${Math.floor((100 * have) / total)}%`;

/**
 * A Hero's collection, read from their save on the server: each list's
 * completion, the titles (earned bright, the rest dim with what earns
 * them) and every treasure map they hold, best first, with the way to the
 * treasure-map registry (Registry.tsx). `player` is "me" for one of ours,
 * else the PlayerId from their Hero card. Escape closes the registry, then
 * the page; the keyboard is the page's while it is open.
 */
export function CollectionPage({
  token,
  player,
  hero,
  onClose,
}: {
  token: Token;
  player: string;
  hero: string;
  onClose: () => void;
}) {
  const [page, setPage] = useState<HeroCollection | null | undefined>(undefined);
  const [error, setError] = useState<string | null>(null);
  const [registry, setRegistry] = useState(false);
  const inRegistry = useRef(false);
  inRegistry.current = registry;
  useEffect(() => {
    fetchCollection(token, player, hero).then(setPage, (e: unknown) => setError(String(e)));
    // Keys are the page's while it is open, not the game's under it (game/input.ts listens after this).
    const key = (e: KeyboardEvent) => {
      e.stopImmediatePropagation();
      if (e.key !== "Escape") return;
      if (inRegistry.current) setRegistry(false);
      else onClose();
    };
    addEventListener("keydown", key, { capture: true });
    return () => removeEventListener("keydown", key, { capture: true });
  }, [player, hero]);

  if (registry) return <RegistryPage token={token} onClose={() => setRegistry(false)} />;
  return (
    <div className="collection">
      <div className="row head">
        {page ? (
          <>
            <b>{page.hero.name}</b>
            {page.collection.titles[0] && (
              <span className="title">{titleName(page.collection.titles[0])}</span>
            )}
            <span className="dim">
              {vocationName(page.hero.vocation)} Lv {page.hero.level}
            </span>
          </>
        ) : (
          <span className="dim">{page === null ? "No save yet" : error ? "" : "Loading"}</span>
        )}
        <button type="button" className="close" onClick={onClose}>
          Close
        </button>
      </div>
      {error && <p className="error">{error}</p>}
      {page && <Body c={page.collection} onRegistry={() => setRegistry(true)} />}
    </div>
  );
}

function Body({ c, onRegistry }: { c: Collection; onRegistry: () => void }) {
  const maps = [...c.maps].sort(byBest);
  const cleared = maps.filter((m) => m.state === "cleared").length;
  return (
    <>
      <table className="tallies">
        <tbody>
          {CATEGORIES.map((k) => {
            const t = c.tallies[k];
            return (
              <tr key={k} className={t.have >= t.total ? "full" : ""}>
                <td>{CATEGORY_NAMES[k]}</td>
                <td className="num">
                  {t.have} / {t.total}
                </td>
                <td className="num dim">{pct(t.have, t.total)}</td>
                <td className="wide dim">{k === "vocations" && c.mastered.map(vocationName).join(", ")}</td>
              </tr>
            );
          })}
          <tr>
            <td>Grottos cleared</td>
            <td className="num">{c.grottos.cleared}</td>
            <td />
            <td className="wide dim">{c.grottos.deepest > 0 && `deepest Lv ${c.grottos.deepest}`}</td>
          </tr>
          <tr className={c.storyCleared ? "full" : ""}>
            <td>Story</td>
            <td className="num">{c.storyCleared ? "cleared" : "not yet"}</td>
            <td />
            <td />
          </tr>
        </tbody>
      </table>

      <h2>Titles</h2>
      <ul className="titles">
        {TITLES.map((t) =>
          c.titles.includes(t.id) ? (
            <li key={t.id}>{t.name}</li>
          ) : (
            <li key={t.id} className="dim">
              {t.name} <span className="how">{t.how}</span>
            </li>
          ),
        )}
      </ul>

      <h2>
        Treasure maps{" "}
        <span className="dim">{maps.length ? `${maps.length}, ${cleared} cleared` : "none"}</span>
        <button type="button" className="link registry-link" onClick={onRegistry}>
          Registry
        </button>
      </h2>
      {maps.length > 0 && (
        <table className="maps">
          <thead>
            <tr className="dim">
              <th className="num">Lv</th>
              <th className="wide">Map</th>
              <th className="num">Spot</th>
              <th>State</th>
              <th className="by">Found by</th>
              <th className="by">Cleared by</th>
            </tr>
          </thead>
          <tbody>
            {maps.map((m, i) => (
              <tr key={i} className={m.kind}>
                <td className="num">{m.level}</td>
                <td className="wide">{m.name}</td>
                <td className="num dim">{m.location}</td>
                <td className={m.state === "cleared" ? "" : "dim"}>{m.state}</td>
                <td className="by dim">{m.discoveredBy ?? ""}</td>
                <td className="by dim">{m.clearedBy ?? ""}</td>
              </tr>
            ))}
          </tbody>
        </table>
      )}
    </>
  );
}
