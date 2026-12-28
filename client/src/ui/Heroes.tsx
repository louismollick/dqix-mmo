import type { Tables } from "@dqix/rom/treasure";
import { type TitleId, titleName } from "@dqix/wire/collection";
import { useEffect, useLayoutEffect, useRef, useState } from "react";
import { vocationName } from "../game/vocations";
import { preference, remember } from "../preferences";
import { CollectionPage } from "./Collection.tsx";
import { Menu, type MenuItem, NameTab, TitleWindow } from "./kit";

/** "3 min ago", "2 h ago", "5 d ago". */
function ago(ms: number): string {
  const s = (Date.now() - ms) / 1000;
  if (s < 60) return "just now";
  if (s < 3600) return `${Math.floor(s / 60)} min ago`;
  if (s < 86400) return `${Math.floor(s / 3600)} h ago`;
  return `${Math.floor(s / 86400)} d ago`;
}

type HeroRow = {
  id: string;
  updated: number;
  downloadable: boolean;
  title: TitleId | null;
  summary: { name: string; level: number; vocation: number } | null;
};
class SessionEnded extends Error {}
async function request(path = "", method = "GET") {
  const response = await fetch(`/api/heroes${path}`, { method });
  if (response.status === 401) throw new SessionEnded();
  if (!response.ok) throw new Error(await response.text());
  return response;
}
async function createHero(): Promise<{ id: string }> {
  return (await request("", "POST")).json();
}

export function Heroes({
  play,
  tables,
  expired,
}: {
  expired: () => void;
  play: (id: string) => void;
  tables: Tables | undefined;
}) {
  // A response from a previous login must never dismiss a new session.
  const active = useRef(false);
  useLayoutEffect(() => {
    active.current = true;
    return () => {
      active.current = false;
    };
  }, []);
  const [restock, setRestock] = useState("");
  const [collection, showCollection] = useState<string>();
  const [heroes, setHeroes] = useState<HeroRow[] | null>(null);
  const [failed, setFailed] = useState(false);
  const [error, setError] = useState<string | null>(null);
  const [busy, setBusy] = useState(false);
  /** The Hero whose commands show (null: the one played last). */
  const [selected, setSelected] = useState<string | null>(null);
  /** The Hero being asked about deleting. */
  const [deleting, setDeleting] = useState<string | null>(null);

  async function listHeroes(): Promise<HeroRow[]> {
    const response = await request();
    const next = Number(response.headers.get("X-Dqvc-Restock"));
    setRestock(
      next
        ? new Date(next).toLocaleString(undefined, { weekday: "short", hour: "numeric", minute: "2-digit" })
        : "",
    );
    return response.json();
  }

  /** (a retry keeps the error window up until the list comes) */
  const load = () => {
    setError(null);
    return listHeroes().then(
      (h) => {
        setFailed(false);
        setHeroes(h);
      },
      (e: unknown) => {
        if (e instanceof SessionEnded && active.current) return expired();
        setFailed(true);
        setError(e instanceof Error ? e.message : String(e));
      },
    );
  };
  useEffect(() => {
    void load();
  }, []);

  /** Runs `f`; what went wrong shows under the list. */
  const act = async (f: () => Promise<unknown>, changesList = false) => {
    setBusy(true);
    setError(null);
    try {
      await f();
    } catch (e) {
      if (e instanceof SessionEnded && active.current) return expired();
      if (changesList && active.current) {
        // The server may have committed even if the reply was lost.
        setDeleting(null);
        await load();
      }
      setError(e instanceof Error ? e.message : String(e));
    } finally {
      setBusy(false);
    }
  };

  const saved = heroes ?? [];
  const newSlot = heroes !== null && heroes.length < 4;
  const last = saved.reduce<HeroRow | undefined>(
    (a, h) => ((h.updated ?? 0) > (a?.updated ?? 0) ? h : a),
    undefined,
  );
  const sel = saved.find((h) => h.id === selected) ?? last;

  const download = (h: HeroRow) =>
    act(async () => {
      const save = await (await request(`/${h.id}/save`)).arrayBuffer();
      if (!active.current) return;
      if (!save) throw new Error(`${h.summary?.name ?? "This Hero"} has no save yet`);
      const a = document.createElement("a");
      a.href = URL.createObjectURL(new Blob([save]));
      a.download = `${h.summary?.name ?? "hero"}.sav`;
      a.click();
      setTimeout(() => URL.revokeObjectURL(a.href), 60_000);
    });
  const remove = (h: HeroRow) =>
    act(async () => {
      await request(`/${h.id}`, "DELETE");
      if (!active.current) return;
      remember(`portrait:${h.id}`, null);
      setDeleting(null);
      setHeroes(await listHeroes());
    }, true);
  const newHero = () =>
    act(async () => {
      const hero = await createHero();
      if (active.current) play(hero.id);
    }, true);

  // Nothing over the title until the list comes, then the window fades in at its size (it once showed
  // empty, then grew when the list came: on a phone the whole window jumped).
  if (collection && tables)
    return (
      <div className="fixed inset-0 overflow-y-auto overscroll-contain bg-black/90">
        <CollectionPage tables={tables} hero={collection} onClose={() => showCollection(undefined)} />
      </div>
    );
  if (!heroes && !failed) return <TitleWindow>{null}</TitleWindow>;
  return (
    <TitleWindow>
      <div className="heroes grid w-[min(520px,100%)] gap-3 transition-opacity duration-200 starting:opacity-0">
        <div
          className={`win relative mt-[19px] bg-fill-solid! pr-2 pt-4 pb-2 ${failed ? "menu-inset" : "pl-2"}`}
        >
          <NameTab>Adventure log</NameTab>
          {failed ? (
            <div className="pr-1.5 pb-1">
              <p className="error mb-1 font-serif font-medium text-ko">Couldn't load your Heroes.</p>
              <Menu items={[{ label: "Try again", onClick: load }]} />
            </div>
          ) : (
            <>
              {saved.map((h) => {
                const on = h.id === sel?.id;
                const s = h.summary;
                const items: MenuItem[] = [
                  { label: "Play", onClick: () => play(h.id), disabled: busy },
                  {
                    label: "Collection",
                    onClick: () => showCollection(h.id),
                    disabled: busy || !h.downloadable || !tables,
                  },
                  { label: "Download", onClick: () => void download(h), disabled: busy || !h.downloadable },
                  { label: "Delete", onClick: () => setDeleting(h.id), disabled: busy },
                ];
                const pick = {
                  onClick: () => {
                    setSelected(h.id);
                    setDeleting(null);
                  },
                  onDoubleClick: () => !busy && play(h.id),
                };
                return (
                  <div
                    key={h.id}
                    className={`hero-row flex gap-3 rounded-md p-1.5 ${on ? "on bg-white/6" : ""}`}
                  >
                    <button type="button" tabIndex={-1} aria-hidden className="shrink-0 self-start" {...pick}>
                      <HeroFigure on={on} portrait={preference(`portrait:${h.id}`)} />
                    </button>
                    <div className="min-w-0 flex-1">
                      <button type="button" className="block w-full text-left" {...pick}>
                        <span className="flex flex-wrap items-baseline gap-x-2">
                          <span className="font-serif text-[17px] font-bold">
                            {s?.name ?? "New adventure"}
                          </span>
                          {h.title && <span className="text-[13px] text-title">{titleName(h.title)}</span>}
                        </span>
                        <span className="block text-grey">
                          {s && `Lv ${s.level} ${vocationName(s.vocation)} · `}saved {ago(h.updated ?? 0)}
                        </span>
                      </button>
                      {on &&
                        (deleting === h.id ? (
                          <div className="mt-1">
                            <p className="font-serif font-medium">
                              Remove {s?.name ?? "this adventure"} from your Hero list?
                            </p>
                            <Menu
                              className="sword-space mt-1"
                              row
                              items={[
                                { label: "No", onClick: () => setDeleting(null), disabled: busy },
                                { label: "Yes", onClick: () => void remove(h), disabled: busy },
                              ]}
                            />
                          </div>
                        ) : (
                          <Menu row className="sword-space mt-1" items={items} />
                        ))}
                    </div>
                  </div>
                );
              })}
              {newSlot && (
                <button
                  type="button"
                  disabled={busy}
                  className="new-hero flex w-full items-center gap-3 rounded-md p-1.5 text-left hover:text-gold disabled:text-grey"
                  onClick={() => void newHero()}
                >
                  <HeroFigure unknown />
                  <span className="font-serif text-[17px] font-bold">New Hero</span>
                </button>
              )}
            </>
          )}
          {error && !failed && <p className="error px-1.5 pt-1 text-ko">{error}</p>}
        </div>
        {restock && (
          <div className="text-center text-[13px] text-[#d9dbe2] drop-shadow-md">DQVC restocks {restock}</div>
        )}
      </div>
    </TitleWindow>
  );
}

/** Our own pixel Hero, standing (no art from the game), as the FileIcon's on the landing page. */
const FIGURE = [
  "......k..k......",
  ".....kkkkkk.....",
  "....kkkkkkkk....",
  "...kkkkkkkkkk...",
  "....kkkkkkkk....",
  "....kkkkkkkk....",
  ".....kkkkkk.....",
  "......kkkk......",
  "....kkkkkkkk....",
  "..kkkkkkkkkkkk..",
  ".kkkkkkkkkkkkkk.",
  ".kk.kkkkkkkk.kk.",
  ".kk.kkkkkkkk.kk.",
  ".kk.kkkkkkkk.kk.",
  ".kk.kkkkkkkk.kk.",
  "....kkkkkkkk....",
  "....kkk..kkk....",
  "....kkk..kkk....",
  "....kkk..kkk....",
  "...kkkk..kkkk...",
];

/**
 * A Hero's picture in the list, in a small frame (gold when picked): the
 * Hero as last seen playing (their portrait: GameView takes it), else our
 * pixel figure, with a "?" over it for a Hero not made yet.
 */
function HeroFigure({
  on = false,
  unknown = false,
  portrait = null,
}: {
  on?: boolean;
  unknown?: boolean;
  portrait?: string | null;
}) {
  return (
    <span
      className={`relative flex aspect-[3/4] w-14 items-end justify-center overflow-hidden rounded-[5px] bg-[radial-gradient(ellipse_at_50%_40%,#1c2348,#07091a_78%)] ${
        on
          ? "shadow-[0_0_0_2px_var(--color-gold),0_0_0_3.5px_#4a2e04]"
          : "shadow-[0_0_0_2px_rgb(226_226_230/.45),0_0_0_3.5px_var(--color-rim-edge)]"
      }`}
    >
      {portrait ? (
        <img src={portrait} alt="" className="portrait absolute inset-0 h-full w-full object-cover" />
      ) : (
        <svg aria-hidden viewBox={`0 0 16 ${FIGURE.length}`} shapeRendering="crispEdges" className="w-[70%]">
          {FIGURE.flatMap((row, y) =>
            [...row].map((c, x) =>
              c === "k" ? (
                <rect
                  key={`${x},${y}`}
                  x={x}
                  y={y}
                  width="1.02"
                  height="1.02"
                  fill={unknown ? "#2e3768" : "#4b568f"}
                />
              ) : null,
            ),
          )}
        </svg>
      )}
      {unknown && (
        <b className="absolute top-0.5 left-1/2 -translate-x-1/2 font-pixel text-[22px] leading-none text-gold [text-shadow:1.5px_0_0_#3b2412,-1.5px_0_0_#3b2412,0_1.5px_0_#3b2412,0_-1.5px_0_#3b2412,2px_2px_0_#3b2412]">
          ?
        </b>
      )}
    </span>
  );
}
