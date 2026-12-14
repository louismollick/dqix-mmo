import { titleName } from "@dqix-mmo/protocol/collection";
import { dqvcRestock, dqvcWeek } from "@dqix-mmo/protocol/dqvc";
import { type HeroRow, MAX_HEROES } from "@dqix-mmo/protocol/heroes";
import { useEffect, useState } from "react";
import { vocationName } from "../game/vocations";
import { createHero, deleteHero, downloadSave, listHeroes, type Token } from "../net/heroes";
import { canSendFeedback } from "../report";
import { Feedback } from "./Feedback";
import { Menu, type MenuItem, NameTab, OVER_GAME, TitleWindow } from "./kit";

/** "3 min ago", "2 h ago", "5 d ago". */
function ago(ms: number): string {
  const s = (Date.now() - ms) / 1000;
  if (s < 60) return "just now";
  if (s < 3600) return `${Math.floor(s / 60)} min ago`;
  if (s < 86400) return `${Math.floor(s / 3600)} h ago`;
  return `${Math.floor(s / 86400)} d ago`;
}

/**
 * The account's Heroes, over the game's title screen (GameView), like the
 * game's adventure logs: a row each, with its commands (Play, Download,
 * Delete) under the picked one, the one played last picked at first; a
 * double click plays a Hero. New Hero starts a new game at once; a Hero that
 * never saved stays that slot, so there is never more than one (the server
 * gives it back rather than making another). `play` puts the Hero's save in
 * the running game (rejects with why it couldn't).
 */
export function Heroes({ token, play }: { token: Token; play: (id: string) => Promise<void> }) {
  const [heroes, setHeroes] = useState<HeroRow[] | null>(null);
  const [failed, setFailed] = useState(false);
  const [error, setError] = useState<string | null>(null);
  const [busy, setBusy] = useState(false);
  /** The Hero whose commands show (null: the one played last). */
  const [selected, setSelected] = useState<string | null>(null);
  /** The Hero being asked about deleting. */
  const [deleting, setDeleting] = useState<string | null>(null);

  /** (a retry keeps the error window up until the list comes) */
  const load = () => {
    listHeroes(token).then(
      (h) => {
        setFailed(false);
        setHeroes(h);
      },
      (e: unknown) => {
        setFailed(true);
        setError(e instanceof Error ? e.message : String(e));
      },
    );
  };
  useEffect(load, []);

  /** Runs `f`; what went wrong shows under the list. */
  const act = async (f: () => Promise<unknown>) => {
    setBusy(true);
    setError(null);
    try {
      await f();
    } catch (e) {
      setError(e instanceof Error ? e.message : String(e));
    } finally {
      setBusy(false);
    }
  };

  const saved = heroes?.filter((h) => h.updated !== null) ?? [];
  /** A Hero that never saved is the New Hero slot (the server gives it back rather than making another). */
  const newSlot = heroes !== null && (saved.length < heroes.length || heroes.length < MAX_HEROES);
  const last = saved.reduce<HeroRow | undefined>(
    (a, h) => ((h.updated ?? 0) > (a?.updated ?? 0) ? h : a),
    undefined,
  );
  const sel = saved.find((h) => h.id === selected) ?? last;

  const download = (h: HeroRow) =>
    act(async () => {
      const save = await downloadSave(token, h.id);
      if (!save) throw new Error(`${h.summary?.name ?? "This Hero"} has no save yet`);
      const a = document.createElement("a");
      a.href = URL.createObjectURL(new Blob([save]));
      a.download = `${h.summary?.name ?? "hero"}.sav`;
      a.click();
      setTimeout(() => URL.revokeObjectURL(a.href), 60_000);
    });
  const remove = (h: HeroRow) =>
    act(async () => {
      await deleteHero(token, h.id);
      setDeleting(null);
      setHeroes(await listHeroes(token));
    });
  const newHero = () => act(async () => play((await createHero(token)).id));

  // Nothing over the title until the list comes, then the window fades in at its size (it once showed
  // empty, then grew when the list came: on a phone the whole window jumped).
  if (!heroes && !failed) return <TitleWindow turned>{null}</TitleWindow>;
  return (
    <TitleWindow turned>
      <div className="heroes grid w-[min(520px,100%)] gap-3 transition-opacity duration-200 starting:opacity-0">
        <div className="win relative mt-[19px] bg-fill-solid! px-2 pt-4 pb-2">
          <NameTab>Adventure log</NameTab>
          {failed ? (
            <div className="px-1.5 pb-1">
              <p className="error mb-1 font-serif font-medium text-ko">Couldn't load your Heroes.</p>
              <Menu items={[{ label: "Try again", onClick: load }]} />
            </div>
          ) : (
            <>
              {saved.map((h) => {
                const on = h.id === sel?.id;
                const s = h.summary;
                const title = h.collection?.titles[0];
                const items: MenuItem[] = [
                  { label: "Play", onClick: () => void act(() => play(h.id)), disabled: busy },
                  { label: "Download", onClick: () => void download(h), disabled: busy },
                  { label: "Delete", onClick: () => setDeleting(h.id), disabled: busy },
                ];
                const pick = {
                  onClick: () => {
                    setSelected(h.id);
                    setDeleting(null);
                  },
                  onDoubleClick: () => !busy && void act(() => play(h.id)),
                };
                return (
                  <div
                    key={h.id}
                    className={`hero-row flex gap-3 rounded-md p-1.5 ${on ? "on bg-white/6" : ""}`}
                  >
                    <button type="button" tabIndex={-1} aria-hidden className="shrink-0 self-start" {...pick}>
                      <HeroFigure on={on} portrait={h.portrait} />
                    </button>
                    <div className="min-w-0 flex-1">
                      <button type="button" className="block w-full text-left" {...pick}>
                        <span className="flex flex-wrap items-baseline gap-x-2">
                          <span className="font-serif text-[17px] font-bold">{s?.name ?? "Hero"}</span>
                          {title && <span className="title text-[13px] text-title">{titleName(title)}</span>}
                        </span>
                        <span className="block text-grey">
                          {s && `Lv ${s.level} ${vocationName(s.vocation)} · `}saved {ago(h.updated ?? 0)}
                        </span>
                      </button>
                      {on &&
                        (deleting === h.id ? (
                          <div className="mt-1">
                            <p className="font-serif font-medium">Delete {s?.name} and its save for good?</p>
                            <Menu
                              row
                              items={[
                                { label: "No", onClick: () => setDeleting(null), disabled: busy },
                                { label: "Yes", onClick: () => void remove(h), disabled: busy },
                              ]}
                            />
                          </div>
                        ) : (
                          <Menu row className="mt-1" items={items} />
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
        <div className={`flex flex-wrap items-center justify-center gap-x-2 text-[13px] ${OVER_GAME}`}>
          <span className="text-[#d9dbe2]">DQVC restocks {restock()}</span>
          {canSendFeedback && (
            <>
              <span className="opacity-60">·</span>
              <Feedback />
            </>
          )}
        </div>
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

/** When DQVC's stock changes next (protocol dqvc.ts: the same moment for everyone), e.g. "Fri 3:00 AM". */
const restock = () =>
  new Date(dqvcRestock(dqvcWeek())).toLocaleString(undefined, {
    weekday: "short",
    hour: "numeric",
    minute: "2-digit",
  });
