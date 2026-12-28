import { plugin } from "bun";
import type { FromPage, ToPage } from "../../client/src/game/worker.ts";
import type { MenuAnswer } from "../../packages/wire/src/messages.ts";

// Run in a separate process. Only the browser APIs are fake. In particular
// the worker still decodes pictures, chooses layouts and runs every menu.
plugin({
  name: "font URLs",
  setup(builder) {
    builder.onResolve({ filter: /\?url$/ }, ({ path }) => ({ path, namespace: "font" }));
    builder.onLoad({ filter: /.*/, namespace: "font" }, () => ({
      contents: 'export default ""',
      loader: "js",
    }));
  },
});

function canvasContext() {
  const constants = new Map<string, number>();
  return new Proxy(
    {},
    {
      get(target, key: string) {
        if (key in target) return Reflect.get(target, key);
        if (/^[A-Z_0-9]+$/.test(key)) {
          if (!constants.has(key)) constants.set(key, constants.size + 1);
          return constants.get(key);
        }
        if (key === "measureText")
          return (s: string) => ({
            width: s.length * 6,
            actualBoundingBoxLeft: 0,
            actualBoundingBoxRight: 6,
            actualBoundingBoxAscent: 6,
            actualBoundingBoxDescent: 0,
          });
        if (key === "getImageData")
          return (_x: number, _y: number, width: number, height: number) => ({
            width,
            height,
            data: new Uint8ClampedArray(width * height * 4),
          });
        if (key === "getParameter") return () => 4096;
        if (key.endsWith("Parameter")) return () => true;
        if (key.startsWith("create") || key === "getUniformLocation" || key === "getExtension")
          return () => ({});
        return () => 0;
      },
    },
  );
}

class Canvas {
  constructor(
    public width: number,
    public height: number,
  ) {}
  context = canvasContext();
  addEventListener() {}
  getContext() {
    return this.context;
  }
  async convertToBlob() {
    return new Blob();
  }
}

type Layout = Extract<ToPage, { type: "layout" }>;
const worker = globalThis as unknown as { onmessage: (event: { data: FromPage }) => Promise<void> };
const rom = Bun.file(process.env.DQIX_ROM ?? "");
const bytes = new Uint8Array(await rom.arrayBuffer());
Object.assign(globalThis, {
  self: globalThis,
  fonts: { add() {} },
  OffscreenCanvas: Canvas,
  FontFace: class {
    async load() {
      return this;
    }
  },
  FileReaderSync: class {
    readAsArrayBuffer(part: Uint8Array) {
      return part.slice().buffer;
    }
    readAsDataURL() {
      return "data:";
    }
  },
});
Object.defineProperty(globalThis, "onmessage", { writable: true });
await import("../../client/src/game/worker.ts");

export async function connect(
  receive: (s: string) => void,
  delay: () => number,
  answers: MenuAnswer[],
  initial?: Extract<FromPage, { type: "input" }>,
) {
  let now = 1000,
    draw: FrameRequestCallback,
    layout: Layout | undefined;
  const up: { at: number; data: string }[] = [],
    down: { at: number; data: string | ArrayBuffer }[] = [];
  // WebSocket preserves order, even when a later send has less delay.
  const due = (queue: { at: number }[]) => Math.max(queue.at(-1)?.at ?? 0, now + delay());
  let socket: Socket | undefined;
  let timer: { run: () => void; period: number; due: number } | undefined;
  const closed: number[] = [];
  // A sleeping phone can wake to one overdue callback before socket events.
  function advance(ms: number) {
    now += ms;
    if (timer && timer.due <= now) {
      timer.due = now + timer.period;
      timer.run();
    }
  }
  class Socket {
    static OPEN = 1;
    readyState = 0;
    onopen!: () => void;
    onmessage!: (e: { data: string | ArrayBuffer }) => void;
    constructor() {
      socket = this;
    }
    send(data: string) {
      // Heartbeats only refresh the server’s expiry. Keep their timing
      // independent of the seeded sequence of input and picture delays.
      if (data !== '{"type":"heartbeat"}') up.push({ at: due(up), data });
    }
    close(code: number, reason: string) {
      throw Error(`Closed ${code}: ${reason}`);
    }
  }
  performance.now = () => now;
  Object.assign(globalThis, {
    WebSocket: Socket,
    setInterval(run: () => void, period: number) {
      timer = { run, period, due: now + period };
      return 1;
    },
    clearInterval() {
      timer = undefined;
    },
    requestAnimationFrame: (f: FrameRequestCallback) => {
      draw = f;
      return 1;
    },
    postMessage: (m: ToPage | { type: "answers"; actions: MenuAnswer[] }) => {
      if (m.type === "closed") closed.push(m.code);
      if (m.type === "layout") layout = m;
      if (m.type === "answers") answers.splice(0, answers.length, ...m.actions);
    },
  });
  const send = (data: FromPage) => worker.onmessage({ data });
  await send({
    type: "start",
    canvas: new Canvas(1280, 720) as unknown as OffscreenCanvas,
    rom: { slice: (start: number, end: number) => bytes.subarray(start, end) } as unknown as Blob,
    address: "ws://localhost",
    translation: null,
    sound: { postMessage() {} } as unknown as MessagePort,
    isPhone: false,
    pending: undefined,
    answers: [...answers],
  });
  await Bun.sleep(0);
  if (!socket) throw Error("Worker failed to start");
  const client = socket;
  if (initial) await send(initial);
  client.readyState = Socket.OPEN;
  client.onopen();
  return {
    input: (buttons: number) => send({ type: "input", buttons }),
    get layout() {
      return layout;
    },
    send(data: string | Uint8Array) {
      down.push({ at: due(down), data: typeof data === "string" ? data : Uint8Array.from(data).buffer });
    },
    advance,
    closed,
    tick(ms: number) {
      advance(ms);
      if (closed.length) throw Error(`Closed: ${closed}`);
      while (up[0] && up[0].at <= now) {
        receive(up[0].data);
        up.shift();
      }
      while (down[0] && down[0].at <= now) {
        client.onmessage(down[0]);
        down.shift();
      }
      draw(now);
    },
  };
}
