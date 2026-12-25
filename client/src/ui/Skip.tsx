import { useEffect } from "react";
import { BINDINGS, controller } from "../game/input";
import { Menu } from "./kit";

/**
 * Asked when a new Hero's opening scene is to be skipped (GameView's Scene),
 * with movement controls held meanwhile: A's keys or the controller's A skip, B's go back
 * to the scene.
 */
export function SkipAsk({ answer }: { answer: (yes: boolean) => void }) {
  useEffect(() => {
    const key = (e: KeyboardEvent) => {
      if (
        e.isComposing ||
        e.target instanceof HTMLInputElement ||
        e.target instanceof HTMLTextAreaElement ||
        (e.target instanceof HTMLElement && e.target.isContentEditable)
      )
        return;
      if (e.repeat || e.ctrlKey || e.metaKey || e.altKey) return; // (a held key, or a browser shortcut)
      const yes = BINDINGS.a.keys.includes(e.code);
      if (!yes && !BINDINGS.b.keys.includes(e.code)) return;
      e.preventDefault();
      e.stopImmediatePropagation();
      answer(yes);
    };
    // Ignore a button already held when the question opened.
    let was = [true, true];
    let raf = 0;
    const pad = () => {
      const p = controller();
      const now = [!!p?.buttons[BINDINGS.a.pad]?.pressed, !!p?.buttons[BINDINGS.b.pad]?.pressed];
      if (now[0] && !was[0]) return answer(true);
      if (now[1] && !was[1]) return answer(false);
      was = now;
      raf = requestAnimationFrame(pad);
    };
    raf = requestAnimationFrame(pad);
    addEventListener("keydown", key, { capture: true });
    return () => {
      cancelAnimationFrame(raf);
      removeEventListener("keydown", key, { capture: true });
    };
  }, [answer]);
  return (
    <div className="absolute inset-0 z-40 grid place-items-center bg-black/60 p-4">
      <div className="win menu-inset pr-5 py-4 font-serif font-medium">
        <p className="mb-3">Skip this scene?</p>
        <Menu
          row
          items={[
            { label: "Skip", onClick: () => answer(true) },
            { label: "Keep watching", onClick: () => answer(false) },
          ]}
        />
      </div>
    </div>
  );
}
