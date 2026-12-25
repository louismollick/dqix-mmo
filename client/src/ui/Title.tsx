import type { Tables } from "@dqix/rom/treasure";
import { useEffect, useRef } from "react";

/** Keep the same background playing as sign-in gives way to the adventure log. */
export function Title({ file, onTables }: { file: Blob; onTables: (tables: Tables) => void }) {
  const ref = useRef<HTMLCanvasElement>(null);
  useEffect(() => {
    if (!ref.current) return;
    const worker = new Worker(new URL("../game/title.ts", import.meta.url), { type: "module" });
    worker.onmessage = ({ data }: MessageEvent<Tables>) => onTables(data);
    const canvas = ref.current.transferControlToOffscreen();
    worker.postMessage({ file, canvas }, [canvas]);
    return () => worker.terminate();
  }, [file, onTables]);
  return (
    <div aria-hidden className="game h-full">
      <canvas ref={ref} width={256} height={192} className="block h-full w-full object-contain" />
    </div>
  );
}
