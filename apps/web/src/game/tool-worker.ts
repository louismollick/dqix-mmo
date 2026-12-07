/**
 * Runs a WASI command-line tool (the toolchain's clang.wasm or lld.wasm) on
 * an in-memory file system, one run per message. build.ts keeps a pool of these.
 *
 *   in:  { t: "init", module, shared }   the compiled tool, and files every run sees
 *        { t: "run", runs, files, output }   runs: commands (each a list of args),
 *                                    one after the other on the same files, until one fails
 *   out: { ok: true, output } | { ok: false, error }   once per run
 */
import {
  ConsoleStdout,
  Directory,
  File,
  type Inode,
  OpenFile,
  PreopenDirectory,
  WASI,
  wasi,
} from "@bjorn3/browser_wasi_shim";

/** Files by absolute path. */
export type Files = Record<string, Uint8Array>;
export type ToolIn =
  | { t: "init"; module: WebAssembly.Module; shared: Files }
  | { t: "run"; runs: string[][]; files: Files; output: string };
export type ToolOut = { ok: true; output: Uint8Array<ArrayBuffer> } | { ok: false; error: string };

// The shim grows a file by exactly the bytes written, copying all of it each
// time: quadratic, and clang's object writes run out of memory. Grow
// geometrically instead, keeping file.data a view of the right length.
OpenFile.prototype.fd_write = function (this: OpenFile, data: Uint8Array) {
  const f = this.file;
  if (f.readonly) return { ret: wasi.ERRNO_BADF, nwritten: 0 };
  const pos = Number(this.file_pos);
  const end = pos + data.byteLength;
  if (end > f.data.byteLength) {
    const cap = f.data.buffer.byteLength - f.data.byteOffset;
    if (end > cap) {
      const grown = new Uint8Array(Math.max(end, cap * 2, 65536));
      grown.set(f.data);
      f.data = grown.subarray(0, end);
    } else f.data = new Uint8Array(f.data.buffer, f.data.byteOffset, end);
  }
  f.data.set(data, pos);
  this.file_pos = BigInt(end);
  return { ret: 0, nwritten: data.byteLength };
};

/** The directory at `parts` under `root`, made on the way. */
function dir(root: Map<string, Inode>, parts: string[]): Map<string, Inode> {
  let d = root;
  for (const part of parts) {
    const sub = d.get(part);
    const next = sub instanceof Directory ? sub : new Directory(new Map());
    if (next !== sub) d.set(part, next);
    d = next.contents;
  }
  return d;
}

function find(root: Map<string, Inode>, path: string): Inode | undefined {
  const parts = path.split("/").filter(Boolean);
  const name = parts.pop();
  return name === undefined ? undefined : dir(root, parts).get(name);
}

let tool: WebAssembly.Module | null = null;
let shared: Files = {};
const worker = self as unknown as Worker;

worker.onmessage = ({ data: msg }: MessageEvent<ToolIn>) => {
  if (msg.t === "init") {
    tool = msg.module;
    shared = msg.shared;
    return;
  }
  // (anything thrown, e.g. out of memory, still answers: the pool waits for it)
  run(msg).catch((e) => worker.postMessage({ ok: false, error: String(e) } satisfies ToolOut));
};

async function run(msg: Extract<ToolIn, { t: "run" }>) {
  const reply = (out: ToolOut, transfer: Transferable[] = []) => worker.postMessage(out, transfer);
  if (!tool) return reply({ ok: false, error: "tool worker used before init" });

  const root = new Map<string, Inode>();
  for (const [path, data] of Object.entries({ ...shared, ...msg.files })) {
    const parts = path.split("/").filter(Boolean);
    const name = parts.pop();
    if (name) dir(root, parts).set(name, new File(data));
  }
  dir(root, msg.output.split("/").filter(Boolean).slice(0, -1));

  let log = "";
  const stdio = ConsoleStdout.lineBuffered((line) => {
    log += `${line}\n`;
  });
  let rc = 0;
  for (const args of msg.runs) {
    const wasi = new WASI(
      ["tool", ...args],
      [],
      [new OpenFile(new File([])), stdio, stdio, new PreopenDirectory("/", root)],
    );
    try {
      const inst = await WebAssembly.instantiate(tool, { wasi_snapshot_preview1: wasi.wasiImport });
      rc = wasi.start(inst as unknown as Parameters<WASI["start"]>[0]);
    } catch (e) {
      rc = -1;
      // (with its stack: where in the tool it trapped, wasm-function[n], for a bug report; no game code in it)
      const stack = e instanceof Error ? e.stack : undefined; // (V8's starts with the error, Safari's doesn't)
      log += !stack ? String(e) : stack.includes(String(e)) ? stack : `${e}\n${stack}`;
    }
    if (rc !== 0) break;
  }
  const out = find(root, msg.output);
  if (rc !== 0 || !(out instanceof File)) return reply({ ok: false, error: `exit ${rc}\n${log}` });
  const output = out.data.slice();
  reply({ ok: true, output }, [output.buffer]);
}
