/**
 * One DS console of a Visit: its own instance of the game (the engine is all
 * global state, so one wasm instance per console), in its own Worker, joined
 * to the others through the air (a SharedArrayBuffer, engine/runtime/air.c).
 * runner.ts starts one per console with a ConsoleStart.
 *
 * The player's own console (`mine`) is the one they see and steer: each
 * frame it copies its picture to the page, takes the keys the page wrote, and
 * sleeps until the next frame is due (a Worker has no requestAnimationFrame).
 * The others are hidden and get their buttons from the network; the lockstep
 * keeps them in step with it.
 *
 * While the Visit bot starts the Visit (engine/runtime/visit_bot.c), every
 * console reports its progress ("bot"), and the own console runs as fast as
 * it can until the page sets CONTROL.paced.
 */
import type { DqixModule } from "../engine/engine";
import { BotPhase } from "./bot";
import { CONTROL, type ConsoleOut, type ConsoleStart, RAM_BYTES, RAM_EVERY } from "./console";

type VisitModule = DqixModule & { _dqix_air_layout(out: number): void; _dqix_visit_leave(at: number): void };
type Create = (opts: Record<string, unknown>) => Promise<VisitModule>;

const SAVE_PATH = "/dqix.sav";
const SAVE_CHECK_EVERY = 120; // frames

const worker = self as unknown as Worker;
const post = (msg: ConsoleOut, transfer: Transferable[] = []) => worker.postMessage(msg, transfer);

worker.onmessage = async ({ data: d }: MessageEvent<ConsoleStart>) => {
  const { default: create } = (await import(/* @vite-ignore */ d.glueUrl)) as { default: Create };
  const own = d.k === d.mine;
  const control = d.control ? new Int32Array(d.control) : null;
  const screenFrame = d.screen ? new Uint32Array(d.screen, 0, 1) : null;
  const screen = d.screen ? new Uint32Array(d.screen, 4, 256 * 384) : null;
  const ram = d.ram ? new Uint8Array(d.ram) : null;
  const frameMs = d.fps > 0 ? 1000 / d.fps : 0;
  let frame = 0;
  let due = 0;
  let lastSave: Uint8Array | null = d.save;
  let mod: VisitModule | null = null;
  let leaving = false;

  /** Sends the save to the page if the game wrote a new one. */
  const checkSave = (m: VisitModule) => {
    if (!m.FS.analyzePath(SAVE_PATH).exists) return;
    const save = m.FS.readFile(SAVE_PATH);
    if (sameBytes(save, lastSave)) return;
    lastSave = save;
    const copy = new Uint8Array(save);
    post({ t: "save", save: copy }, [copy.buffer]);
  };

  /** Each frame of the player's own console: show it, take the keys, keep the pace. */
  const ownFrame = (m: VisitModule) => {
    if (screen && screenFrame) {
      const at = m._dqix_screen() >> 2;
      screen.set(m.HEAPU32.subarray(at, at + 256 * 384));
      Atomics.store(screenFrame, 0, frame);
    }
    if (control) {
      m.HEAPU16[m._dqix_keys() >> 1] = Atomics.load(control, CONTROL.keys);
      m._dqix_set_touch(
        Atomics.load(control, CONTROL.touch),
        Atomics.load(control, CONTROL.x),
        Atomics.load(control, CONTROL.y),
      );
      m._dqix_set_sticks(
        Atomics.load(control, CONTROL.lx),
        Atomics.load(control, CONTROL.ly),
        Atomics.load(control, CONTROL.rx),
      );
    }
    if (ram && frame % RAM_EVERY === 0) ram.set(m.HEAPU8.subarray(m._dqix_ram(), m._dqix_ram() + RAM_BYTES));
    if (frame % SAVE_CHECK_EVERY === 0) checkSave(m);
    const leave = control ? Atomics.load(control, CONTROL.leave) : 0;
    if (!leaving && leave) {
      leaving = true;
      m._dqix_visit_leave(Math.max(leave, 0));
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
        Object.assign(m.ENV, { DQIX_NO_SETTINGS: "1" }, d.env);
        for (const [path, data] of d.extract) {
          m.FS.mkdirTree(`/extract/${path.split("/").slice(0, -1).join("/")}`);
          m.FS.writeFile(`/extract/${path}`, data);
        }
        m.FS.writeFile(SAVE_PATH, d.save);
      },
    ],
    webFrame: own
      ? () => {
          frame++;
          if (mod) ownFrame(mod);
        }
      : undefined,
    onVisitBot: (phase: BotPhase, party: number, tries: number, frame: number) => {
      if (own && phase === BotPhase.home && mod) checkSave(mod); // the save the bot just made, before the page closes
      post({ t: "bot", phase, party, tries, frame });
    },
    print: (s: string) => post({ t: "log", line: s }),
    printErr: (s: string) => post({ t: "log", line: s }),
    onExit: () => post({ t: "exit", frame, heap: mod?.HEAPU8.length ?? 0 }),
  });
  if (own) {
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
