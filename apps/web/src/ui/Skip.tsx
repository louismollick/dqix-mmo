import { useEffect } from "react";
import { BINDINGS } from "../game/input";
import { Menu, OVER_GAME } from "./kit";

/**
 * Asked when a new Hero's opening scene is to be skipped (GameView's Scene),
 * the game held meanwhile: A's keys or the controller's A skip, B's go back
 * to the scene.
 */
export function SkipAsk({ answer }: { answer: (yes: boolean) => void }) {
  useEffect(() => {
    const key = (e: KeyboardEvent) => {
      if (e.repeat || e.ctrlKey || e.metaKey || e.altKey) return; // (a held key, or a browser shortcut)
      const yes = BINDINGS.a.keys.includes(e.code);
      if (!yes && !BINDINGS.b.keys.includes(e.code)) return;
      e.preventDefault();
      e.stopImmediatePropagation();
      answer(yes);
    };
    // the game is held: no frames read the controller, so this does (its A and B, once pressed)
    let was = [true, true];
    let raf = 0;
    const pad = () => {
      const p = navigator.getGamepads?.().find(Boolean);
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
      <div className="win px-5 py-4 font-serif font-medium">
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

/**
 * Over the game while a scene is skipped: it runs silent, as fast as it goes,
 * one frame in game/scene.ts DRAW_EVERY drawn, so the scene flies by under a veil.
 */
export function Skipping() {
  return (
    // (where the Skip button was: clear of the touch controls)
    <div className="absolute inset-0 z-40 bg-black/45">
      <p className={`absolute top-3 right-4 m-0 font-serif text-lg font-medium ${OVER_GAME}`}>Skipping ▸▸</p>
    </div>
  );
}
