import type { Tables } from "@dqix/rom/treasure";
import { startSound } from "@dqix/sound/output";
import worklet from "@dqix/sound/worklet?worker&url";
import { useEffect, useRef } from "react";

import type { Playback } from "../game/title";

/** Keep the same background playing as sign-in gives way to the adventure log. */
export function Title({ file, onTables }: { file: Blob; onTables: (tables: Tables) => void }) {
  const ref = useRef<HTMLCanvasElement>(null);
  useEffect(() => {
    if (!ref.current) return;
    const worker = new Worker(new URL("../game/title.ts", import.meta.url), { type: "module" });
    const { port1, port2 } = new MessageChannel();
    const sound = startSound(worklet, port2).catch(() => null);
    const resume = () => void sound.then((output) => output?.context.resume()).catch(() => {});
    addEventListener("pointerdown", resume);
    // A touch first activates the page on pointerup.
    addEventListener("pointerup", resume);
    addEventListener("keydown", resume);
    let stopped = false;
    let animation = 0;
    worker.onmessage = async ({ data }: MessageEvent<Tables | Playback>) => {
      if (!("fps" in data)) return onTables(data);
      const { first, last, fps } = data;
      // A suspended phone must never let the picture run ahead of the sound.
      const ctx = (await sound)?.context;
      const clock = () => ctx?.currentTime ?? performance.now() / 1000;
      const start = clock();
      let shown = first;
      function tick() {
        if (stopped) return;
        const frame = Math.min(last, first + Math.floor((clock() - start) * fps));
        if (shown !== frame) worker.postMessage(frame);
        shown = frame;
        if (frame < last) animation = requestAnimationFrame(tick);
      }
      tick();
    };
    const canvas = ref.current.transferControlToOffscreen();
    worker.postMessage({ file, canvas, sound: port1 }, [canvas, port1]);
    return () => {
      stopped = true;
      cancelAnimationFrame(animation);
      removeEventListener("pointerdown", resume);
      removeEventListener("pointerup", resume);
      removeEventListener("keydown", resume);
      void sound.then((output) => output?.stop());
      worker.terminate();
    };
  }, [file, onTables]);
  return (
    <div aria-hidden className="game h-full">
      <canvas ref={ref} width={256} height={192} className="block h-full w-full object-contain" />
    </div>
  );
}
