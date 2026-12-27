/** Starts a game on a canvas of the page. */
import { startSound } from "@dqix/sound/output";
import worklet from "@dqix/sound/worklet?worker&url";
import type { CreateHero, MenuAnswer, Opening } from "@dqix/wire/messages";
import type { SocialAction } from "@dqix/wire/social";
import { turned } from "../ui/turn";
import { motion } from "./motion.ts";
import type { FromPage, ToPage } from "./worker.ts";

// Only a submitted action survives replacement of the connection worker.
// A fresh game picture proves the server already advanced past creation.
const query = new URLSearchParams(globalThis.location?.search);
const perf = query.get("perf");
export const canvasDensity = () =>
  perf !== null && query.get("density") === "2" ? Math.min(2, devicePixelRatio) : devicePixelRatio;
export const turnCanvas = perf !== null && query.get("turn") === "css";
const answers = new Map<string, MenuAnswer[]>();
const pending = new Map<string, CreateHero>();

export function play(
  canvas: HTMLCanvasElement,
  rom: Blob,
  address: string,
  translation: string | null,
  onMessage: (message: ToPage) => void,
) {
  // WebKit's worker animation timer runs independently of the display.
  const pageFrames = perf === "page" || (perf !== "worker" && navigator.vendor.startsWith("Apple"));
  let pendingTick = false;
  const worker = new Worker(new URL("./worker.ts", import.meta.url), { type: "module" });
  const tell = (message: FromPage, transfer: Transferable[] = []) => worker.postMessage(message, transfer);
  worker.onmessage = ({
    data,
  }: MessageEvent<
    ToPage | { type: "pending"; action: CreateHero | null } | { type: "answers"; actions: MenuAnswer[] }
  >) => {
    if (data.type === "tick") pendingTick = false;
    else if (data.type === "answers") {
      if (data.actions.length) answers.set(address, data.actions);
      else answers.delete(address);
    } else if (data.type === "pending") {
      if (data.action) pending.set(address, data.action);
      else pending.delete(address);
    } else if (data.type === "stats")
      onMessage({ ...data, line: `${pageFrames ? "page" : "worker"} · ${data.line}` });
    else onMessage(data);
  };
  worker.onerror = (error) =>
    onMessage({ type: "closed", code: error.message ? 4003 : 4000, reason: "Couldn’t start the display" });
  const surface = canvas.transferControlToOffscreen();
  const { port1, port2 } = new MessageChannel();
  const isPhone = Math.min(innerWidth, innerHeight) < 500;
  tell(
    {
      type: "start",
      rom,
      canvas: surface,
      address,
      translation,
      sound: port1,
      pending: pending.get(address),
      answers: answers.get(address) ?? [],
      isPhone,
      alwaysDraw: perf !== null && query.get("idle") === "draw",
      fullField: perf !== null && query.get("world") === "4",
      oldPasses: perf !== null && query.get("passes") === "old",
      perf: perf === null ? 0 : perf === "0.5" ? 0.5 : 1,
    },
    [surface, port1],
  );

  const resizes = new ResizeObserver(() => {
    const density = canvasDensity();
    const { clientWidth: width, clientHeight: height } = canvas;
    tell({
      type: "size",
      turned: !turnCanvas && turned(),
      width: Math.round(width * density),
      height: Math.round(height * density),
    });
  });
  resizes.observe(canvas);

  const sound = startSound(worklet, port2).then((context) => {
    context.onstatechange = () => {
      if (context.state === "running") tell({ type: "listen" });
    };
    return context;
  });

  const pen = motion((buttons, touch, angle) =>
    tell({ type: "input", buttons, angle, ...(touch && { touch }) }),
  );
  return {
    capture: () =>
      new Promise<Blob | null>((resolve) => {
        const { port1, port2 } = new MessageChannel();
        const finish = (blob: Blob | null) => {
          clearTimeout(timer);
          port1.close();
          resolve(blob);
        };
        const timer = setTimeout(() => finish(null), 3000);
        port1.onmessage = ({ data }: MessageEvent<Blob | null>) => finish(data);
        tell({ type: "capture", reply: port2 }, [port2]);
      }),
    skip: (stage: Opening) => tell({ type: "skip", stage }),
    social: (action: SocialAction) => tell({ type: "social", action }),
    flush(now: number, frame?: number) {
      pen.flush(now);
      // One outstanding tick at most. Drop intervening refreshes if the worker is busy.
      if (pageFrames && !pendingTick && frame !== undefined) {
        pendingTick = true;
        tell({ type: "tick", time: performance.timeOrigin + frame });
      }
    },
    setSaver: (enabled: boolean) => tell({ type: "saver", enabled }),
    input: (buttons: number, touch?: { x: number; y: number }, angle?: number) =>
      pen.input(buttons, touch, performance.now(), angle),
    // Try on return from a phone interruption. A browser that still
    // requires a gesture gets another chance on the next tap or key.
    listen: () =>
      void sound.then((context) => {
        if (context.state !== "running" && context.state !== "closed") void context.resume().catch(() => {});
      }),
    stop() {
      resizes.disconnect();
      worker.terminate();
      void sound.then((context) => context.close());
    },
  };
}
