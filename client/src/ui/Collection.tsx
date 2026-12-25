import type { Tables } from "@dqix/rom/treasure";
import type { HeroCollection } from "@dqix/wire/collection";
import { byBest, CATEGORIES, CATEGORY_NAMES, TITLES, titleName } from "@dqix/wire/collection";
import type { CardCollection } from "@dqix/wire/social";
import { useEffect, useRef, useState } from "react";
import { vocationName } from "../game/vocations";
import { Command, Gauge, NUM, TABLE } from "./kit";
import { describe, RegistryPage } from "./Registry";

const pct = (have: number, total: number) => `${Math.floor((100 * have) / total)}%`;

/** The collection window's pages, as tabs on its top edge (the game's two-page menus' L/R pages). */
const PAGES = [
  { id: "lists", name: "Lists" },
  { id: "titles", name: "Titles" },
  { id: "maps", name: "Maps" },
  { id: "registry", name: "Registry" },
] as const;
type PageId = (typeof PAGES)[number]["id"];

/**
 * A Hero's collection, read from their save on the server, in one window
 * with a page per tab: each list's completion, the titles (earned bright,
 * the rest grey with what earns them), every treasure map they hold, best
 * first, and the treasure-map registry.
 */
export function CollectionPage({
  tables,
  hero,
  onClose,
}: {
  tables: Tables;
  hero: string | { hero: HeroCollection["hero"]; collection: CardCollection };
  onClose: () => void;
}) {
  const [loaded, setPage] = useState<HeroCollection | null>();
  const page = typeof hero === "string" ? loaded : hero;
  const [error, setError] = useState<string | null>(null);
  const [tab, setTab] = useState<PageId>("lists");
  const shared = page && !Array.isArray(page.collection.maps);
  const inRegistry = useRef(false);
  inRegistry.current = tab === "registry";
  useEffect(() => {
    if (typeof hero !== "string") return;
    const controller = new AbortController();
    fetch(`/api/heroes/${hero}/collection`, { signal: controller.signal })
      .then((response) => {
        if (!response.ok) throw new Error("Couldn’t load this collection.");
        return response.json();
      })
      .then(setPage, (e: unknown) => {
        if (!controller.signal.aborted) setError(String(e));
      });
    return () => controller.abort();
  }, [hero]);
  useEffect(() => {
    // Keys are the page's while it is open, not the game's under it (game/input.ts listens after this).
    const key = (e: KeyboardEvent) => {
      e.stopImmediatePropagation();
      if (e.key !== "Escape") return;
      e.preventDefault();
      if (inRegistry.current) setTab("lists");
      else onClose();
    };
    addEventListener("keydown", key, { capture: true });
    return () => {
      removeEventListener("keydown", key, { capture: true });
    };
  }, [onClose]);

  return (
    <div className="collection mx-auto w-full max-w-[1000px] px-2 pt-10 pb-6 sm:px-6">
      <div className={`win relative py-4 pr-3 sm:pr-6 ${tab === "registry" ? "menu-inset" : "pl-3 sm:pl-6"}`}>
        <div className="absolute -top-[19px] left-2 flex gap-1">
          {PAGES.filter((p) => !shared || p.id !== "registry").map((p) => (
            <button
              key={p.id}
              type="button"
              onClick={() => setTab(p.id)}
              className={`rounded-md border-[3px] bg-fill-solid px-2.5 text-[15px] leading-6 shadow-[0_0_0_1.5px_var(--color-rim-edge)] ${
                tab === p.id ? "on border-rim" : "border-[#8f9098] text-grey hover:text-white"
              }`}
            >
              {p.name}
            </button>
          ))}
        </div>
        <div className="head mb-3 flex flex-wrap items-baseline gap-x-3 gap-y-1">
          {page ? (
            <>
              <b className="font-serif text-[1.35em] font-bold">{page.hero.name}</b>
              {page.collection.titles[0] && (
                <span className="title font-extrabold text-title">
                  {titleName(page.collection.titles[0])}
                </span>
              )}
              <span className="font-bold">
                {vocationName(page.hero.vocation)} Lv {page.hero.level}
              </span>
            </>
          ) : (
            <span className="text-grey">{page === null ? "No save yet" : error ? "" : "Loading"}</span>
          )}
          <Command className="close ml-auto self-center" onClick={onClose}>
            Close
          </Command>
        </div>
        {error && <p className="error text-ko">{error}</p>}
        {tab === "registry" && !shared ? (
          <RegistryPage tables={tables} />
        ) : (
          page && tab !== "registry" && <Body c={page.collection} tab={tab} tables={tables} />
        )}
      </div>
    </div>
  );
}

function Body({ c, tab, tables }: { tables: Tables; c: CardCollection; tab: Exclude<PageId, "registry"> }) {
  if (tab === "titles")
    return (
      <ul className="titles columns-[2_240px] gap-6">
        {TITLES.map((t) =>
          c.titles.includes(t.id) ? (
            <li key={t.id} className="break-inside-avoid py-0.5">
              {t.name}
            </li>
          ) : (
            <li key={t.id} className="break-inside-avoid py-0.5 text-grey">
              {t.name} <span className="ml-1 text-[0.85em] font-semibold">{t.how}</span>
            </li>
          ),
        )}
      </ul>
    );
  if (tab === "maps") {
    if (!Array.isArray(c.maps))
      return (
        <p>
          {c.maps.held} maps, {c.maps.cleared} cleared
        </p>
      );
    const maps = c.maps.map((m) => describe(tables, m)).sort(byBest);
    const credits = maps.some((m) => m.discoveredBy || m.clearedBy);
    const cleared = maps.filter((m) => m.state === "cleared").length;
    return (
      <>
        <p className="mb-2 text-grey">
          {maps.length ? `${maps.length} maps, ${cleared} cleared` : "No treasure maps"}
        </p>
        {maps.length > 0 && (
          <table className={`maps ${TABLE}`}>
            <thead>
              <tr className="text-grey">
                <th className={NUM}>Lv</th>
                <th className="w-full">Map</th>
                <th className={NUM}>Spot</th>
                <th>State</th>
                {credits && (
                  <>
                    <th className="max-sm:hidden">Found by</th>
                    <th className="max-sm:hidden">Cleared by</th>
                  </>
                )}
              </tr>
            </thead>
            <tbody>
              {maps.map((m, i) => (
                <tr key={i} className={m.kind}>
                  <td className={NUM}>{m.level}</td>
                  <td className={`wide ${m.kind === "legacy" ? "text-title" : ""}`}>{m.name}</td>
                  <td className={`${NUM} text-grey`}>{m.location}</td>
                  <td className={m.state === "cleared" ? "" : "text-grey"}>{m.state}</td>
                  {credits && (
                    <>
                      <td className="whitespace-nowrap text-grey max-sm:hidden">{m.discoveredBy ?? ""}</td>
                      <td className="whitespace-nowrap text-grey max-sm:hidden">{m.clearedBy ?? ""}</td>
                    </>
                  )}
                </tr>
              ))}
            </tbody>
          </table>
        )}
      </>
    );
  }
  return (
    <table className={`tallies ${TABLE}`}>
      <tbody>
        {CATEGORIES.map((k) => {
          const t = c.tallies[k];
          const done = t.have >= t.total;
          return (
            <tr key={k}>
              <td className="whitespace-nowrap">{CATEGORY_NAMES[k]}</td>
              <td className={`${NUM} whitespace-nowrap`}>
                {t.have} / {t.total}
              </td>
              <td className="max-sm:hidden">
                <div className="w-16">
                  <Gauge now={t.have} max={t.total} tone={done ? "bg-gold" : "bg-hp"} />
                </div>
              </td>
              <td className={`${NUM} ${done ? "text-gold" : "text-grey"}`}>
                {done ? "Done" : pct(t.have, t.total)}
              </td>
              <td className="w-full text-grey">
                {k === "vocations" && c.mastered.map(vocationName).join(", ")}
              </td>
            </tr>
          );
        })}
        <tr>
          <td>Grottos cleared</td>
          <td className={NUM}>{c.grottos.cleared}</td>
          <td className="max-sm:hidden" />
          <td />
          <td className="text-grey">{c.grottos.deepest > 0 && `deepest Lv ${c.grottos.deepest}`}</td>
        </tr>
        <tr>
          <td>Story</td>
          <td className={`${NUM} ${c.storyCleared ? "text-gold" : "text-grey"}`}>
            {c.storyCleared ? "Cleared" : "Not yet"}
          </td>
          <td className="max-sm:hidden" />
          <td />
          <td />
        </tr>
      </tbody>
    </table>
  );
}
