/**
 * One DS console of a Visit: its own instance of the game (the engine is all
 * global state, so one wasm instance per console), in its own Worker, joined
 * to the others through the air (a SharedArrayBuffer, engine/runtime/air.c).
 * runner.ts starts one per console with a ConsoleStart.
 *
 * The player's own console (`mine`) is the one they see and steer: in
 * Enhanced it draws the page's canvas itself with WebGL2 (an OffscreenCanvas,
 * engine/runtime/web_gl.c), otherwise each frame it copies its picture to the
 * page; it takes the keys the page wrote, and sleeps until the next frame is
 * due (a Worker has no requestAnimationFrame). The others are hidden (no 3D
 * drawn, DQIX_NO3D) and get their buttons from the network; the lockstep
 * keeps them in step with it.
 *
 * While the Visit bot starts the Visit (engine/runtime/visit_bot.c), every
 * console reports its progress ("bot"), and the own console runs as fast as
 * it can until the page sets CONTROL.paced.
 */
import { type DqixModule, writeFiles, writeFonts, writeInput } from "../engine/engine";
import { BotPhase } from "./bot";
import { CONTROL, type ConsoleOut, type ConsoleStart, RAM_BYTES, RAM_EVERY } from "./console";
import { writeHudMirror } from "./hud-mirror";

type VisitModule = DqixModule & {
  _dqix_air_layout(out: number): void;
  _dqix_visit_leave(alone: number): void;
  _dqix_visit_go_home(): void;
};
type Create = (opts: Record<string, unknown>) => Promise<VisitModule>;

const SAVE_PATH = "/dqix.sav";
const SAVE_CHECK_EVERY = 120; // frames

const worker = self as unknown as Worker;
const post = (msg: ConsoleOut, transfer: Transferable[] = []) => worker.postMessage(msg, transfer);
// The game's crash (a wasm trap) rejects callMain's promise: rethrown, so it reaches the page's
// Worker.onerror (runner.ts), which nothing does for a rejection in here.
addEventListener("unhandledrejection", (e) => {
  throw e.reason;
});

const channel = new MessageChannel();
/**
 * Ends the Worker's task: an OffscreenCanvas shows what was drawn only then
 * (a JSPI resume is a microtask, so without this the canvas stays black).
 */
const yieldTask = () =>
  new Promise<void>((r) => {
    channel.port1.onmessage = () => r();
    channel.port2.postMessage(0);
  });
/** While unpaced (the bot fast-forwarding behind the loading screen), present every this many frames only. */
const UNPACED_PRESENT_EVERY = 8;

worker.onmessage = async ({ data: d }: MessageEvent<ConsoleStart>) => {
  const { default: create } = (await import(/* @vite-ignore */ d.glueUrl)) as { default: Create };
  const own = d.k === d.mine;
  const control = d.control ? new Int32Array(d.control) : null;
  const screenFrame = d.screen ? new Uint32Array(d.screen, 0, 1) : null;
  const screen = d.screen ? new Uint32Array(d.screen, 4, 256 * 384) : null;
  const ram = d.ram ? new Uint8Array(d.ram) : null;
  const hud = d.hud;
  const frameMs = d.fps > 0 ? 1000 / d.fps : 0;
  let frame = 0;
  let due = 0;
  let lastSave: Uint8Array | null = d.save;
  let mod: VisitModule | null = null;
  let leaving = 0; // CONTROL.leave as last passed on
  let goingHome = false;

  /** Sends the save to the page if the game wrote a new one. */
  const checkSave = (m: VisitModule) => {
    if (!m.FS.analyzePath(SAVE_PATH).exists) return;
    const save = m.FS.readFile(SAVE_PATH);
    if (sameBytes(save, lastSave)) return;
    lastSave = save;
    const copy = new Uint8Array(save);
    post({ t: "save", save: copy }, [copy.buffer]);
  };

  /**
   * The canvas to the page's size (only the Worker can size it now), after a
   * frame is shown and before the next is drawn: resizing clears it.
   */
  const resize = () => {
    if (!d.canvas || !control) return;
    const w = Atomics.load(control, CONTROL.w);
    const h = Atomics.load(control, CONTROL.h);
    if (w > 0 && h > 0 && (d.canvas.width !== w || d.canvas.height !== h)) {
      d.canvas.width = w;
      d.canvas.height = h;
    }
  };

  /** Each frame of the player's own console: show it, take the keys, keep the pace. */
  const ownFrame = (m: VisitModule) => {
    const enhanced = m._dqix_gl_enhanced() === 1;
    if (control) Atomics.store(control, CONTROL.enhanced, enhanced ? 1 : 0);
    if (screen && screenFrame && !enhanced) {
      const at = m._dqix_screen() >> 2;
      screen.set(m.HEAPU32.subarray(at, at + 256 * 384));
      Atomics.store(screenFrame, 0, frame);
    }
    if (control) {
      const at = (i: number, j: number) => ({ x: Atomics.load(control, i), y: Atomics.load(control, j) });
      writeInput(m, {
        keys: Atomics.load(control, CONTROL.keys),
        sticks: {
          lx: Atomics.load(control, CONTROL.lx),
          ly: Atomics.load(control, CONTROL.ly),
          rx: Atomics.load(control, CONTROL.rx),
        },
        pointer: Atomics.load(control, CONTROL.pointer) ? at(CONTROL.px, CONTROL.py) : null,
        touch: Atomics.load(control, CONTROL.touch) ? at(CONTROL.x, CONTROL.y) : null,
      });
    }
    if (ram && frame % RAM_EVERY === 0) ram.set(m.HEAPU8.subarray(m._dqix_ram(), m._dqix_ram() + RAM_BYTES));
    // once the Visit has started (paced; not while the bot fast-forwards): the HUD's data
    if (hud && control && Atomics.load(control, CONTROL.paced) === 1) writeHudMirror(m, hud);
    if (frame % SAVE_CHECK_EVERY === 0) checkSave(m);
    if (!goingHome && control && Atomics.load(control, CONTROL.goHome)) {
      goingHome = true;
      m._dqix_visit_go_home();
    }
    const leave = control ? Atomics.load(control, CONTROL.leave) : 0;
    if (leave !== leaving && (leave === 1 || !leaving)) {
      leaving = leave;
      m._dqix_visit_leave(leave === 2 ? 1 : 0);
    }
    post({ t: "frame", frame });
    if (frameMs && control && Atomics.load(control, CONTROL.paced)) {
      const now = performance.now();
      due = Math.max(due + frameMs, now - 4 * frameMs); // after a stall, catch up a little, not all of it
      if (due > now) Atomics.wait(control, CONTROL.sleep, 0, due - now);
    }
  };

  mod = await create({
    air: d.air,
    rom: d.rom,
    instantiateWasm(imports: WebAssembly.Imports, done: (i: WebAssembly.Instance) => void) {
      WebAssembly.instantiate(d.module, imports).then(done);
      return {};
    },
    preRun: [
      (m: VisitModule) => {
        if (d.canvas) m.specialHTMLTargets["#dqix-gl"] = d.canvas; // web_gl.c's canvas (a Worker has no document)
        Object.assign(m.ENV, { DQIX_NO_SETTINGS: "1" }, d.env);
        writeFonts(m, d.fonts);
        writeFiles(m, d.files);
        for (const [path, data] of d.extract) {
          m.FS.mkdirTree(`/extract/${path.split("/").slice(0, -1).join("/")}`);
          m.FS.writeFile(`/extract/${path}`, data);
        }
        m.FS.writeFile(SAVE_PATH, d.save);
      },
    ],
    webFrame: own
      ? async () => {
          frame++;
          if (mod) ownFrame(mod);
          const paced = control && Atomics.load(control, CONTROL.paced);
          if (d.canvas && (paced || frame % UNPACED_PRESENT_EVERY === 0)) await yieldTask();
          resize();
        }
      : undefined,
    onVisitBot: (phase: BotPhase, party: number, tries: number, frame: number) => {
      // the save the bot just made, before the page closes; every console's, for a player gone from the Visit (runner.ts)
      if (phase === BotPhase.home && mod) checkSave(mod);
      post({ t: "bot", phase, party, tries, frame });
    },
    print: (s: string) => post({ t: "log", line: s }),
    printErr: (s: string) => post({ t: "log", line: s }),
    onExit: () => post({ t: "exit", frame, heap: mod?.HEAPU8.length ?? 0 }),
  });
  if (own) {
    // The page's own HUD instead of the second DS screen (web_gl.c dqix_set_hud): what is shown, never the game
    if (hud) mod._dqix_set_hud(1);
    const out = mod._malloc(64);
    mod._dqix_air_layout(out);
    post({ t: "layout", layout: [...mod.HEAPU32.subarray(out >> 2, (out >> 2) + 13)] });
    mod._free(out);
  }
  // The ROM path is unused (Module.rom). frames=0: run until the Visit ends; log level 1 = errors only.
  mod.callMain(["/rom.nds", "/extract", "0", "1", SAVE_PATH]);
};

function sameBytes(a: Uint8Array, b: Uint8Array | null) {
  if (!b || a.length !== b.length) return false;
  for (let i = 0; i < a.length; i++) if (a[i] !== b[i]) return false;
  return true;
}
