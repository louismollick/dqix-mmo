import { type ReactNode, useEffect, useRef } from "react";
import { displayEnv, loadDisplay } from "../display";
import { GameAudio } from "../engine/audio";
import { startEngine } from "../engine/engine";
import type { GameBuild } from "../game/build";
import { report } from "../report";
import { GAME, GL_CANVAS, OVER_CANVAS } from "./kit";
import { Screens } from "./screens";

/**
 * The game's own title screen, from the ROM just built, with no Hero and no
 * controls, and `children` (the sign-in window, App.tsx) over it: proof the
 * game runs here before anyone is asked for an account. The engine starts
 * only once per page, so the game itself comes after a reload (signing in
 * makes one).
 */
export function TitleScreen({
  rom,
  build,
  children,
}: {
  rom: Uint8Array;
  build: GameBuild;
  children: ReactNode;
}) {
  const canvas = useRef<HTMLCanvasElement>(null);
  const glCanvas = useRef<HTMLCanvasElement>(null);

  useEffect(() => {
    const el = canvas.current;
    const gl = glCanvas.current;
    if (!el || !gl) return;
    const screens = new Screens(el);
    const audio = new GameAudio();
    let hudOn = false;
    startEngine({
      canvas: gl,
      glueUrl: build.glueUrl,
      wasm: build.wasm,
      rom,
      extract: build.extract,
      fonts: build.fonts,
      save: null,
      env: displayEnv(loadDisplay()),
      onSave: () => {},
      onFrame(f) {
        // our one screen, as the game's (GameView.tsx): no touch screen with a START nobody can press
        if (!hudOn) {
          hudOn = true;
          f.module._dqix_set_hud(1);
        }
        audio.push(f.audio);
        screens.draw(f.screen, [], f.layout);
      },
    }).catch((e: unknown) => report("engine", e));
    return () => {
      audio.dispose();
      screens.dispose();
    };
  }, []);

  // `children` outside the game's page: that page turns sideways on a phone held upright (styles.css), the window shouldn't.
  return (
    <>
      <div className={GAME}>
        <canvas id="dqix-gl" ref={glCanvas} className={GL_CANVAS} />
        <canvas ref={canvas} className={OVER_CANVAS} />
      </div>
      {/* (scrolls when the window is taller than the screen, its top still reachable) */}
      <div className="fixed inset-0 overflow-y-auto bg-black/35">
        <div className="grid min-h-full place-items-center p-4">{children}</div>
      </div>
    </>
  );
}
