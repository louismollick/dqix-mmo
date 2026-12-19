import { type ReactNode, useState } from "react";
import { CELL, SWORD, swordRects } from "./sword";

/*
 * The pieces our screens share, in DQIX's own look (styles.css has the
 * colours, the fonts and the `win` window): the game's sword cursor,
 * a menu the cursor moves through, a gauge, a window's name tab.
 *
 * The sword means one thing: the command a menu is on. A Menu always shows
 * it on one of its items; a lone Command never has it (it turns gold when
 * pointed at, as a link).
 */

/** A HUD part's classes: hud-frame.ts adds .off when it must make way for the game. */
export const HUD_PART = "transition-[opacity,visibility] duration-150 [&.off]:invisible [&.off]:opacity-0";

/** Text over the game without a window under it: a dark outline, as the game's own. */
export const OVER_GAME = "[text-shadow:0_1px_2px_#000,0_0_4px_#000,0_0_1px_#000]";

/** A full page of our own (no game behind it): the windows' navy, deepened. */
export const PAGE =
  "min-h-full bg-night bg-[radial-gradient(ellipse_at_top,#16224f_0%,transparent_65%)] text-[15px] text-white";

/** A table of ours: tight rows, headings grey and left-aligned (NUM: numbers right-aligned). */
export const TABLE =
  "w-full border-collapse [&_td]:py-0.5 [&_td]:pr-3 [&_th]:pr-3 [&_th]:pb-1 [&_th]:whitespace-nowrap [&_th:not(.text-right)]:text-left";
export const NUM = "text-right tabular-nums";

/** The sword's frames side by side, made once (every cursor shows the same, and React skips them on a render). */
const SWORD_STRIP = SWORD.flatMap((_, i) =>
  swordRects(i).map((r) => (
    <rect key={`${i}:${r.x},${r.y}`} x={i * CELL + r.x} y={r.y} width={r.w} height={1} fill={r.fill} />
  )),
);

/**
 * The game's sword cursor, spinning (sword.ts): its frames side by side in
 * one strip, slid through a window one frame wide (styles.css .sword).
 * Invisible (still taking its room) unless `shown`.
 */
export function Cursor({ shown = true, className = "" }: { shown?: boolean; className?: string }) {
  return (
    <span
      aria-hidden
      className={`sword inline-block h-[0.75em] w-[calc(0.75em*17/9)] shrink-0 overflow-hidden ${className}`}
    >
      {shown && (
        <svg
          aria-hidden
          viewBox={`0 0 ${SWORD.length * CELL} 9`}
          shapeRendering="crispEdges"
          className="block h-full w-[600%]"
        >
          {SWORD_STRIP}
        </svg>
      )}
    </span>
  );
}

export interface MenuItem {
  label: ReactNode;
  onClick: () => void;
  disabled?: boolean;
  title?: string;
}

/**
 * A menu as the game's: the cursor sits on one item (the first, then the
 * last one pointed at or focused), and a click picks it. `row` lays the
 * items out side by side (Yes/No choices).
 */
export function Menu({
  items,
  row,
  className = "",
}: {
  items: MenuItem[];
  row?: boolean;
  className?: string;
}) {
  const [at, setAt] = useState(0);
  return (
    <div className={`flex ${row ? "flex-row flex-wrap gap-x-4" : "flex-col"} ${className}`}>
      {items.map((it, i) => (
        <button
          key={i}
          type="button"
          title={it.title}
          disabled={it.disabled}
          onClick={it.onClick}
          onPointerEnter={() => setAt(i)}
          onFocus={() => setAt(i)}
          className="flex items-center gap-1 whitespace-nowrap text-left focus:outline-none disabled:text-grey"
        >
          <Cursor shown={i === at && !it.disabled} />
          {it.label}
        </button>
      ))}
    </div>
  );
}

/** One command on its own (Close, Your Heroes, Send feedback): no sword, gold while pointed at or focused, as a link. */
export function Command({
  children,
  onClick,
  className = "",
  disabled,
}: {
  children: ReactNode;
  onClick: () => void;
  className?: string;
  disabled?: boolean;
}) {
  return (
    <button
      type="button"
      disabled={disabled}
      onClick={onClick}
      className={`whitespace-nowrap hover:text-gold focus:outline-none focus-visible:text-gold disabled:text-grey ${className}`}
    >
      {children}
    </button>
  );
}

/** A window's name tab's classes (NameTab; Clerk's window title, SignInWindow.tsx). The window needs `relative`. */
export const NAME_TAB =
  "absolute -top-[19px] left-3 rounded-md border-[3px] border-rim bg-fill-solid px-2.5 font-serif text-[15px] font-medium leading-6 shadow-[0_0_0_1.5px_var(--color-rim-edge)]";

/** A window's name tab on its top edge, as the game's speaker tabs ("Sellma"). */
export function NameTab({ children }: { children: ReactNode }) {
  return <span className={NAME_TAB}>{children}</span>;
}

/** A thin bar: HP or MP, or how much of a list is done. */
export function Gauge({ now, max, tone = "bg-hp" }: { now: number; max: number; tone?: string }) {
  return (
    <div className="my-px h-1 rounded-sm bg-white/15">
      <i
        className={`block h-full rounded-sm ${tone}`}
        style={{ width: `${max ? Math.min(100, (100 * now) / max) : 0}%` }}
      />
    </div>
  );
}

/** The game's page: its two canvases fill it (the engine's GL one, and the page's own over it). */
export const GAME = "game relative h-full overflow-hidden";
export const GL_CANVAS = "block h-full w-full [image-rendering:pixelated]";
export const OVER_CANVAS = "over absolute inset-0 block h-full w-full [image-rendering:pixelated]";

/**
 * A window over the game's title screen (GameView's `title`), in the middle,
 * scrolling when taller than the screen (its top still reachable). `turned`:
 * on a phone held upright, drawn turned with the game's page (styles.css
 * .turns); else upright, for a window to type in (iOS's keyboard stays upright).
 */
export function TitleWindow({ turned, children }: { turned: boolean; children: ReactNode }) {
  return (
    <div className={`${turned ? "turns" : ""} fixed inset-0 overflow-y-auto bg-black/35`}>
      <div className="grid min-h-full place-items-center p-4">{children}</div>
    </div>
  );
}

/** A line over the game, top centre (on a touch screen under the chat's row): an error, or a notice. */
export function Banner({ children, error }: { children: ReactNode; error?: boolean }) {
  return (
    <p
      className={`${error ? "error text-ko" : "notice"} win absolute top-2 pointer-coarse:top-14 left-1/2 z-10 m-0 max-w-[calc(100%-16px)] -translate-x-1/2 px-4 py-1.5 font-serif font-medium`}
    >
      {children}
    </p>
  );
}

/** Covers the game and its HUD: a stop, a wait, the Visit's lobby (.loading: scripts read and hide it). */
export function Cover({ children }: { children: ReactNode }) {
  return (
    <div className="loading absolute inset-0 z-50 grid place-items-center bg-black/85 p-4">{children}</div>
  );
}
