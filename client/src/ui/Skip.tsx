import { useEffect } from "react";
import { BINDINGS, controller } from "../game/input";
import { Menu, useModal } from "./kit";

/**
 * Asked when a new Hero's opening scene is to be skipped (GameView's Scene),
 * with movement controls held meanwhile: A's keys or the controller's A skip, B's go back
 * to the scene.
 */
export function SkipAsk({ answer }: { answer: (yes: boolean) => void }) {
  const panel = useModal();
  useEffect(() => {
    const key = (e: KeyboardEvent) => {
      if (e.isComposing || e.ctrlKey || e.metaKey || e.altKey) return;
      if (e.repeat) {
        e.preventDefault();
        e.stopImmediatePropagation();
        return;
      }
      const yes = BINDINGS.a.keys.includes(e.code);
      if (!yes && !BINDINGS.b.keys.includes(e.code)) {
        e.stopPropagation();
        return;
      }
      e.preventDefault();
      e.stopImmediatePropagation();
      if (yes && e.target instanceof HTMLButtonElement && panel.current?.contains(e.target)) e.target.click();
      else answer(yes);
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
  }, [answer, panel]);
  return (
    <dialog
      ref={panel}
      aria-label="Skip this scene?"
      onCancel={() => answer(false)}
      className="fixed inset-0 h-dvh max-h-none w-screen max-w-none bg-transparent text-white backdrop:bg-black/60"
    >
      <div className="turns grid h-full place-items-center p-4">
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
    </dialog>
  );
}
