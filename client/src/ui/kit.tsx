import { type ReactNode, useState } from "react";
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
