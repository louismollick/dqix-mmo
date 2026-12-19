import { titleName } from "@dqix-mmo/protocol/collection";
import { ONLINE_PATH, type OnlineNow } from "@dqix-mmo/protocol/social";
import { type ReactNode, useEffect, useRef, useState } from "react";
import { IOS } from "../display";
import type { BuildProgress } from "../game/build";
import { vocationName } from "../game/vocations";
import { readRom } from "../rom";
import { Cursor, OVER_GAME } from "./kit";
import card from "./landing/card.jpg";
import ghosts from "./landing/ghosts.jpg";
import stornway from "./landing/stornway.jpg";
import visit from "./landing/visit.jpg";

export const DISCORD = "https://discord.gg/TEcjyS5tc";
export const GITHUB = "https://github.com/louismollick/dqix-mmo";
/** A phone or tablet: no file to drop, only to choose. */
const TOUCH = globalThis.matchMedia?.("(pointer: coarse)").matches ?? false;

/** What we added to the game, shown under the drop: three screenshots, then the rest in one line. */
const SHOTS = [
  { src: ghosts, caption: "Other players on your map" },
  { src: visit, caption: "Co-op online, up to 4 players" },
  { src: card, caption: "Titles, cards and whispers" },
];
const MORE = [
  "Map chat",
  "Treasure-map registry",
  "DQVC's weekly stock",
  "Cheat-checked saves",
  "Up to 4 Heroes",
];

/**
 * The first visit's page: what DQIX MMO is, who's playing it right now, and
 * the ROM drop that starts it. Fits one laptop screen. The ROM is asked for once and stays in this browser.
 * A file dropped anywhere on the page counts (and lights the drop zone), so a
 * near miss doesn't make the browser download the ROM again.
 *
 * The page stays while the game builds: the drop zone turns into the bar from
 * the moment a ROM is picked (it's checked first), then shows `progress`.
 */
export function RomPicker({
  onRom,
  signIn,
  progress,
}: {
  /** stored: the ROM is OPFS's rom.nds already (rom.ts). */
  onRom: (rom: Blob, stored: boolean) => void;
  /** For someone coming back on a new browser, top right (with accounts, signed out). */
  signIn?: ReactNode;
  /** The game's build from the ROM, while it builds. */
  progress?: BuildProgress;
}) {
  const [error, setError] = useState<string | null>(null);
  const [over, setOver] = useState(false);
  const [checking, setChecking] = useState(false);
  const busy = checking || !!progress;

  const take = async (file: File | undefined) => {
    if (!file || busy) return;
    setError(null);
    setChecking(true);
    // (the worker didn't start, say)
    const r = await readRom(file).catch(() => ({
      ok: false as const,
      reason: "That file couldn't be read.",
    }));
    if (r.ok) return onRom(r.rom, r.stored); // (checking until the build's progress takes over)
    setChecking(false);
    setError(r.reason);
  };
  const latestTake = useRef(take);
  latestTake.current = take;

  useEffect(() => {
    const dragOver = (e: DragEvent) => {
      // only files: dragging text or an image within the page isn't a ROM
      if (!e.dataTransfer?.types.includes("Files")) return;
      e.preventDefault();
      setOver(true);
    };
    // relatedTarget is null only when the drag leaves the window
    const dragLeave = (e: DragEvent) => e.relatedTarget === null && setOver(false);
    const drop = (e: DragEvent) => {
      e.preventDefault();
      setOver(false);
      latestTake.current(e.dataTransfer?.files[0]);
    };
    window.addEventListener("dragover", dragOver);
    window.addEventListener("dragleave", dragLeave);
    window.addEventListener("drop", drop);
    return () => {
      window.removeEventListener("dragover", dragOver);
      window.removeEventListener("dragleave", dragLeave);
      window.removeEventListener("drop", drop);
    };
  }, []);

  return (
    <div className="relative grid min-h-full grid-rows-[1fr_auto] overflow-hidden bg-black text-[15px] text-white">
      {/* The game's own view of Stornway's gate, darker in the middle (under the text) and toward the bottom. */}
      <div
        aria-hidden
        className="absolute inset-0 bg-cover bg-[center_20%] bg-no-repeat"
        style={{
          backgroundImage: `radial-gradient(ellipse 50% 45% at 50% 42%, rgb(0 0 0 / .45), rgb(0 0 0 / .1) 70%),
            linear-gradient(to bottom, rgb(0 0 0 / .05) 40%, #000 92%), url(${stornway})`,
        }}
      />
      <nav className="absolute top-4 right-5 z-10 flex items-center gap-4 [filter:drop-shadow(0_1px_2px_#000)]">
        {signIn && <span className="font-extrabold hover:text-gold">{signIn}</span>}
        <IconLink href={DISCORD} label="Discord" path={DISCORD_PATH} />
        <IconLink href={GITHUB} label="GitHub" path={GITHUB_PATH} />
      </nav>

      <header className="relative grid content-center justify-items-center gap-3.5 px-4 pt-6 text-center max-sm:min-h-[70vh] max-sm:pt-16">
        <h1 className="m-0 flex flex-wrap items-center justify-center gap-x-3.5 font-pixel text-[clamp(48px,min(12vh,13vw),112px)] leading-none font-bold tracking-[3px] text-gold [text-shadow:3px_0_0_#3b2412,-3px_0_0_#3b2412,0_3px_0_#3b2412,0_-3px_0_#3b2412,3px_3px_0_#3b2412,-3px_-3px_0_#3b2412,3px_-3px_0_#3b2412,-3px_3px_0_#3b2412,7px_7px_0_#3b2412] max-sm:text-[min(52px,13vw)]">
          {/* the sword as tall as the letters (Cursor is 0.75em tall), on a phone three quarters; the size follows the width too (13vw), so sword and letters keep one line */}
          <span className="text-[1.333em] max-sm:text-[1em]">
            <Cursor />
          </span>
          <span>
            DQIX <span className="text-white">MMO</span>
          </span>
        </h1>
        <p className={`m-0 font-serif text-[clamp(18px,3vh,26px)] font-black ${OVER_GAME}`}>
          Raid grottos with friends, right in your browser.
        </p>
        <RomDrop
          over={over}
          error={error}
          onFile={take}
          progress={progress ?? (checking ? { text: "Checking your ROM", done: 0 } : undefined)}
        />
        <p className="m-0 text-[14px] font-bold [text-shadow:0_1px_3px_#000]">
          Your ROM stays in this browser. Chrome or Edge on a computer.
        </p>
        <Online />
      </header>

      <section className="relative grid gap-2.5 px-6 pt-2 pb-3 max-sm:px-4">
        <div className="flex justify-center gap-[clamp(14px,2vw,28px)] max-sm:flex-col max-sm:items-center">
          {SHOTS.map((s) => (
            <figure key={s.caption} className="m-0 grid justify-items-center gap-1.5">
              <img
                src={s.src}
                alt=""
                className="aspect-[4/3] h-[clamp(96px,17vh,150px)] rounded-[7px] object-cover shadow-[0_0_0_2.5px_var(--color-rim),0_0_0_4px_var(--color-rim-edge),0_6px_14px_rgb(0_0_0/.3)] max-sm:h-auto max-sm:w-[min(320px,86vw)]"
              />
              <figcaption className="text-[14px] font-extrabold">{s.caption}</figcaption>
            </figure>
          ))}
        </div>
        <p className="m-0 text-center text-[13px] font-bold text-[#d9dbe2]">
          {MORE.map((m, i) => (
            <span key={m}>
              {i > 0 && <span className="mx-2 opacity-60">·</span>}
              {m}
            </span>
          ))}
        </p>
        <footer className="text-center text-[12px] text-grey">
          Unofficial fan project. Not affiliated with or endorsed by the game's rights holders.{" "}
          <a href="/privacy" className="text-grey underline">
            Privacy
          </a>
        </footer>
      </section>
    </div>
  );
}

/**
 * Who's playing right now (the server's GET /api/online): how many, and a
 * few of them as their Hero cards show them. Nothing at all while it loads,
 * when nobody is on, or when the server can't be reached.
 */
function Online() {
  const [now, setNow] = useState<OnlineNow | null>(null);
  useEffect(() => {
    fetch(ONLINE_PATH)
      .then((r) => (r.ok ? (r.json() as Promise<OnlineNow>) : null))
      .then(setNow)
      .catch(() => {});
  }, []);
  if (!now?.count) return null;
  const more = now.count - now.heroes.length;
  return (
    <div className="win mt-2 w-fit max-w-full px-3.5 pt-2 pb-2.5 text-left">
      <p className="m-0 mb-1 flex items-center gap-2 font-extrabold">
        <span className="size-2 rounded-full bg-mate shadow-[0_0_6px_var(--color-mate)]" />
        {now.count} playing now
      </p>
      {/* (columns hug their content, a short gap apart, so each row reads as one line) */}
      <table className="border-collapse [&_td]:py-px [&_td:not(:last-child)]:pr-4">
        <tbody>
          {now.heroes.map((h, i) => (
            <tr key={i}>
              <td className="font-serif font-medium break-all">{h.name}</td>
              <td className="text-[13px] text-title">{titleName(h.title)}</td>
              <td className="whitespace-nowrap">
                Lv {h.level} {vocationName(h.vocation)}
              </td>
            </tr>
          ))}
        </tbody>
      </table>
      {more > 0 && <p className="m-0 mt-0.5 text-[13px] text-grey">and {more} more</p>}
    </div>
  );
}

/**
 * The drop zone: click to choose the ROM (drops are taken by the whole page). A wrong ROM's reason shows under it.
 * With `progress`, the build's bar in its place, the same size: what it's doing and how far, as one number.
 */
function RomDrop({
  over,
  error,
  onFile,
  progress,
}: {
  over: boolean;
  error: string | null;
  onFile: (f: File | undefined) => void;
  progress: BuildProgress | undefined;
}) {
  const percent = progress && Math.floor(progress.done * 100);
  return (
    <div className="grid w-[min(520px,100%)] justify-items-center gap-1.5">
      {progress ? (
        <div
          role="progressbar"
          aria-label={progress.text}
          aria-valuenow={percent}
          className="grid w-full gap-2.5 rounded-xl border-[3px] border-solid border-rim/85 bg-[rgb(8_9_18/.78)] px-5 py-4 text-left"
        >
          <span className="flex items-baseline justify-between gap-4 text-[18px] font-extrabold">
            <span>{progress.text}</span>
            <span className="text-gold tabular-nums">{percent}%</span>
          </span>
          <span className="block h-2 overflow-hidden rounded-sm bg-white/15">
            <span
              className={`block h-full bg-gold ${IOS ? "" : "transition-[width] duration-300 ease-linear"}`}
              style={{ width: `${progress.done * 100}%` }}
            />
          </span>
        </div>
      ) : (
        <label
          className={`flex w-full cursor-pointer items-center justify-center gap-4 rounded-xl border-[3px] px-5 py-4 text-left transition-colors has-[:focus-visible]:outline-2 has-[:focus-visible]:outline-offset-2 has-[:focus-visible]:outline-gold ${
            over
              ? "border-solid border-gold bg-[rgb(40_30_6/.82)] shadow-[0_0_0_4px_rgb(242_193_58/.25)]"
              : "border-dashed border-rim/85 bg-[rgb(8_9_18/.78)] hover:border-gold hover:bg-[rgb(40_30_6/.82)]"
          }`}
        >
          <FileIcon className="h-[33px] w-[30px] shrink-0" />
          <span>
            <b className="block text-[18px] font-extrabold">
              {over ? "Drop it here" : "Choose your USA ROM"}
            </b>
            <small className="block text-[13px] font-bold text-[#c9ccd4]">
              {over || TOUCH ? ".nds or .zip" : "or drop the .nds or .zip here"}
            </small>
          </span>
          <input
            type="file"
            accept=".nds,.zip"
            className="sr-only"
            onChange={(e) => onFile(e.target.files?.[0])}
          />
        </label>
      )}
      {/* Always there, so screen readers announce the reason when it appears. */}
      <p role="alert" className="error m-0 text-[14px] font-extrabold text-ko [text-shadow:0_1px_3px_#000]">
        {error}
      </p>
    </div>
  );
}

/** A file with a folded corner, in pixels like the game's cursor. */
function FileIcon({ className }: { className: string }) {
  const rows = [
    "kkkkkkkk....",
    "kwwwwwwkk...",
    "kwwwwwwkwk..",
    "kwwwwwwkwwk.",
    "kwwwwwwkkkkk",
    "kwwwwwwwwwwk",
    "kwggggggggwk",
    "kwwwwwwwwwwk",
    "kwbbbbbbwwwk",
    "kwwwwwwwwwwk",
    "kwbbbbbbbbwk",
    "kwwwwwwwwwwk",
    "kkkkkkkkkkkk",
  ];
  const fill: Record<string, string> = { k: "#14161f", w: "#f4f6fb", b: "#9aa3b5", g: "#f2c13a" };
  return (
    <svg aria-hidden viewBox="0 0 12 13" shapeRendering="crispEdges" className={className}>
      {rows.flatMap((row, y) =>
        [...row].map((c, x) =>
          fill[c] ? <rect key={`${x},${y}`} x={x} y={y} width="1" height="1" fill={fill[c]} /> : null,
        ),
      )}
    </svg>
  );
}

/** A small faded link icon, brighter when pointed at. */
function IconLink({ href, label, path }: { href: string; label: string; path: string }) {
  return (
    <a
      href={href}
      target="_blank"
      rel="noreferrer"
      title={label}
      className="grid text-white opacity-45 transition-opacity hover:opacity-95"
    >
      <svg aria-hidden viewBox="0 0 24 24" className="size-[18px]">
        <path fill="currentColor" d={path} />
      </svg>
      <span className="sr-only">{label}</span>
    </a>
  );
}

const DISCORD_PATH =
  "M20.317 4.37a19.79 19.79 0 0 0-4.885-1.515.074.074 0 0 0-.079.037c-.21.375-.444.865-.608 1.25a18.27 18.27 0 0 0-5.487 0 12.64 12.64 0 0 0-.617-1.25.077.077 0 0 0-.079-.037A19.74 19.74 0 0 0 3.677 4.37a.07.07 0 0 0-.032.028C.533 9.046-.32 13.58.099 18.058a.082.082 0 0 0 .031.056 19.9 19.9 0 0 0 5.993 3.03.078.078 0 0 0 .084-.028 14.1 14.1 0 0 0 1.226-1.994.076.076 0 0 0-.041-.106 13.1 13.1 0 0 1-1.872-.892.077.077 0 0 1-.008-.128c.126-.094.252-.192.372-.291a.074.074 0 0 1 .078-.01c3.928 1.793 8.18 1.793 12.061 0a.074.074 0 0 1 .079.009c.12.1.246.198.373.292a.077.077 0 0 1-.007.128 12.3 12.3 0 0 1-1.873.891.077.077 0 0 0-.041.107c.36.698.772 1.363 1.225 1.993a.076.076 0 0 0 .084.029 19.84 19.84 0 0 0 6.002-3.03.077.077 0 0 0 .032-.055c.5-5.177-.838-9.674-3.549-13.66a.061.061 0 0 0-.031-.029zM8.02 15.331c-1.183 0-2.157-1.086-2.157-2.419s.956-2.419 2.157-2.419c1.211 0 2.176 1.095 2.157 2.419 0 1.333-.956 2.419-2.157 2.419zm7.975 0c-1.183 0-2.157-1.086-2.157-2.419s.955-2.419 2.157-2.419c1.211 0 2.176 1.095 2.157 2.419 0 1.333-.946 2.419-2.157 2.419z";
const GITHUB_PATH =
  "M12 .297c-6.63 0-12 5.373-12 12 0 5.303 3.438 9.8 8.205 11.385.6.113.82-.258.82-.577 0-.285-.01-1.04-.015-2.04-3.338.724-4.042-1.61-4.042-1.61C4.422 18.07 3.633 17.7 3.633 17.7c-1.087-.744.084-.729.084-.729 1.205.084 1.838 1.236 1.838 1.236 1.07 1.835 2.809 1.305 3.495.998.108-.776.417-1.305.76-1.605-2.665-.3-5.466-1.332-5.466-5.93 0-1.31.465-2.38 1.235-3.22-.135-.303-.54-1.523.105-3.176 0 0 1.005-.322 3.225 1.23.96-.267 1.98-.399 3-.405 1.02.006 2.04.138 3 .405 2.28-1.552 3.285-1.23 3.285-1.23.645 1.653.24 2.873.12 3.176.765.84 1.23 1.91 1.23 3.22 0 4.61-2.805 5.625-5.475 5.92.42.36.81 1.096.81 2.22 0 1.606-.015 2.896-.015 3.286 0 .315.21.69.825.57C20.565 22.092 24 17.592 24 12.297c0-6.627-5.373-12-12-12";
