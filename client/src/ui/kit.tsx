import { type ReactNode, useLayoutEffect, useRef, useState } from "react";
import { Sword } from "./Sword";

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
  const active = items[at] && !items[at].disabled ? at : items.findIndex((it) => !it.disabled);
  return (
    <div className={`font-sans font-bold ${row ? "choices" : "flex flex-col"} ${className}`}>
      {items.map((it, i) => (
        <button
          key={i}
          type="button"
          title={it.title}
          disabled={it.disabled}
          onClick={it.onClick}
          onPointerEnter={() => setAt(i)}
          onFocus={() => setAt(i)}
          className="choice whitespace-nowrap text-left focus:outline-none disabled:text-grey"
        >
          {i === active && <Sword menu />}
          {it.label}
        </button>
      ))}
    </div>
  );
}

/** A window's name tab's classes (NameTab; Clerk's window title, SignInWindow.tsx). The window needs `relative`. */
export const NAME_TAB =
  "absolute -top-[19px] left-3 rounded-md border-[3px] border-rim bg-fill-solid px-2.5 font-serif text-[15px] font-medium leading-6 shadow-[0_0_0_1.5px_var(--color-rim-edge)]";

/** A window's name tab on its top edge, as the game's speaker tabs ("Sellma"). */
export function NameTab({ children }: { children: ReactNode }) {
  return <span className={NAME_TAB}>{children}</span>;
}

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

/** A table of ours: tight rows, headings grey and left-aligned (NUM: numbers right-aligned). */
export const TABLE =
  "w-full border-collapse [&_td]:py-0.5 [&_td]:pr-3 [&_th]:pr-3 [&_th]:pb-1 [&_th]:whitespace-nowrap [&_th:not(.text-right)]:text-left";
export const NUM = "text-right tabular-nums";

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

// Native modal focus keeps an open chat draft and the rest of the page
// inert even when the prompt came from a controller.
export function useModal() {
  const panel = useRef<HTMLDialogElement>(null);
  useLayoutEffect(() => {
    const dialog = panel.current;
    dialog?.showModal();
    return () => dialog?.close();
  }, []);
  return panel;
}
