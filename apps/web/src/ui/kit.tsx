import { type ReactNode, useState } from "react";

/*
 * The pieces our screens share, in DQIX's own look (styles.css has the
 * colours, the fonts and the `win` window): the game's pointing-hand cursor,
 * a menu the cursor moves through, a gauge, a window's name tab.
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

/** The game's pointing hand, drawn as its pixels. Invisible (still taking its room) unless `shown`. */
export function Cursor({ shown = true, className = "" }: { shown?: boolean; className?: string }) {
  return (
    <svg
      aria-hidden
      viewBox="0 0 22 14"
      shapeRendering="crispEdges"
      className={`h-[0.8em] w-[1.3em] shrink-0 ${shown ? "" : "invisible"} ${className}`}
    >
      <g fill="#4a2e04">
        <rect x="0" y="3" width="4" height="8" />
        <rect x="4" y="1" width="9" height="12" />
        <rect x="13" y="3" width="9" height="5" />
      </g>
      <g fill="#f2c13a">
        <rect x="1" y="4" width="2" height="6" />
        <rect x="5" y="2" width="7" height="10" />
        <rect x="12" y="4" width="9" height="3" />
      </g>
      <g fill="#fff2b0">
        <rect x="5" y="2" width="7" height="2" />
        <rect x="12" y="4" width="9" height="1" />
      </g>
      <g fill="#a8740f">
        <rect x="6" y="7" width="5" height="1" />
        <rect x="6" y="9" width="5" height="1" />
      </g>
    </svg>
  );
}

export interface MenuItem {
  label: ReactNode;
  onClick: () => void;
  disabled?: boolean;
  title?: string;
  /** Hooks for scripts and state (e.g. "on"), not looks. */
  className?: string;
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
          className={`flex items-center gap-1 whitespace-nowrap text-left focus:outline-none disabled:text-grey ${it.className ?? ""}`}
        >
          <Cursor shown={i === at && !it.disabled} />
          {it.label}
        </button>
      ))}
    </div>
  );
}

/** One command on its own (Close, Your Heroes): the cursor shows while it's pointed at or focused. */
export function Command({
  children,
  onClick,
  className = "",
  disabled,
  title,
}: {
  children: ReactNode;
  onClick: () => void;
  className?: string;
  disabled?: boolean;
  title?: string;
}) {
  return (
    <button
      type="button"
      title={title}
      disabled={disabled}
      onClick={onClick}
      className={`group flex items-center gap-1 whitespace-nowrap focus:outline-none disabled:text-grey ${className}`}
    >
      <Cursor
        shown={false}
        className="group-hover:visible group-focus-visible:visible group-disabled:invisible"
      />
      {children}
    </button>
  );
}

/** A window's name tab on its top edge, as the game's speaker tabs ("Sellma"). The window needs `relative`. */
export function NameTab({ children, dim }: { children: ReactNode; dim?: boolean }) {
  return (
    <span
      className={`absolute -top-[19px] left-3 rounded-md border-[3px] bg-fill-solid px-2.5 font-serif text-[15px] font-medium leading-6 shadow-[0_0_0_1.5px_var(--color-rim-edge)] ${dim ? "border-[#8f9098] text-grey" : "border-rim"}`}
    >
      {children}
    </span>
  );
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

/** The title bar over the game's two-page menus: hud-frame.ts fills it (title, how to close) and places it. */
export function PageBar({ bar }: { bar: (el: HTMLElement | null) => void }) {
  return (
    <div
      hidden
      ref={bar}
      className="pagebar pointer-events-none absolute flex items-center justify-between rounded-t-md border-[3px] border-b-0 border-rim bg-fill-solid/90 px-3 font-serif text-[clamp(11px,1.1vw,16px)] font-medium"
    >
      <span />
      <span className="font-sans font-bold text-grey" />
    </div>
  );
}

/** A line over the game, top centre: an error, or a notice. */
export function Banner({ children, error }: { children: ReactNode; error?: boolean }) {
  return (
    <p
      className={`${error ? "error text-ko" : "notice"} win absolute top-2 left-1/2 z-10 m-0 max-w-[calc(100%-16px)] -translate-x-1/2 px-4 py-1.5 font-serif font-medium`}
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
