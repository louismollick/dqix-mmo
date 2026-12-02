/**
 * Runs the recompiler (engine/recomp, Python, unmodified) on the player's ROM
 * in Pyodide: takes the game's code out of the ROM, then turns it into C.
 * build.ts starts one or two per build (ARM9 and ARM7 side by side on
 * desktops) and compiles each step's C as it arrives.
 *
 *   in:  { rom, recomp, indexURL, steps }   the ROM as a Blob (read in place, never copied
 *                                    through messages), the recompiler's files, Pyodide's URL,
 *                                    which code to turn into C after extracting (build: ARM9, arm7)
 *   out: { t: "step", step, files }  after each step, the files it wrote (relative paths)
 *        { t: "error", python, message }   python: the recompiler's own exception
 *                                    (`message` is then only its name: its text can quote the ROM)
 */
import type { Files } from "./tool-worker";

export type RecompStep = "load" | "extract" | "build" | "arm7";
export type RecompIn = { rom: Blob; recomp: Files; indexURL: string; steps: ("build" | "arm7")[] };
export type RecompOut =
  | { t: "step"; step: RecompStep; files: Files }
  | { t: "error"; python: boolean; message: string };

/** The parts of Pyodide we use. */
interface Pyodide {
  FS: {
    mkdirTree(path: string): void;
    writeFile(path: string, data: Uint8Array): void;
    readFile(path: string): Uint8Array<ArrayBuffer>;
    readdir(path: string): string[];
    stat(path: string): { mode: number };
    isDir(mode: number): boolean;
    mount(type: unknown, opts: { blobs: { name: string; data: Blob }[] }, dir: string): void;
    filesystems: { WORKERFS: unknown };
  };
  runPython(code: string): unknown;
}
type LoadPyodide = (opts: {
  indexURL: string;
  stdout: (s: string) => void;
  stderr: (s: string) => void;
}) => Promise<Pyodide>;

const worker = self as unknown as Worker;

worker.onmessage = async ({ data }: MessageEvent<RecompIn>) => {
  const post = (msg: RecompOut, transfer: Transferable[] = []) => worker.postMessage(msg, transfer);
  try {
    const { loadPyodide } = (await import(/* @vite-ignore */ `${data.indexURL}pyodide.mjs`)) as {
      loadPyodide: LoadPyodide;
    };
    const py = await loadPyodide({
      indexURL: data.indexURL,
      stdout: () => {},
      stderr: (s) => console.debug(s),
    });
    const FS = py.FS;
    for (const [path, bytes] of Object.entries(data.recomp)) {
      FS.mkdirTree(`/recomp/${path.split("/").slice(0, -1).join("/")}`);
      FS.writeFile(`/recomp/${path}`, bytes);
    }
    FS.mkdirTree("/rom");
    FS.mount(FS.filesystems.WORKERFS, { blobs: [{ name: "rom.nds", data: data.rom }] }, "/rom");
    post({ t: "step", step: "load", files: {} });

    // Runs one of the recompiler's scripts as `python <argv>` from its own directory.
    const step = (name: RecompStep, out: string, argv: string[]) => {
      py.runPython(`
import os, runpy, sys
os.chdir("/recomp")
sys.argv = ${JSON.stringify(argv)}
sys.path[:0] = [os.path.dirname(sys.argv[0])]
try:
    runpy.run_path(sys.argv[0], run_name="__main__")
except SystemExit as e:
    if e.code not in (0, None): raise
finally:
    sys.path.pop(0)
    for m in ("build", "insn"): sys.modules.pop(m, None)
`);
      const files: Files = {};
      const walk = (dir: string, rel: string) => {
        for (const e of FS.readdir(dir)) {
          if (e === "." || e === "..") continue;
          if (FS.isDir(FS.stat(`${dir}/${e}`).mode)) walk(`${dir}/${e}`, `${rel}${e}/`);
          else files[`${rel}${e}`] = FS.readFile(`${dir}/${e}`);
        }
      };
      walk(out, "");
      post(
        { t: "step", step: name, files },
        Object.values(files).map((b) => b.buffer),
      );
    };
    // The same steps as scripts/build-engine-web.sh, with its flags (args.json, from web-env.sh)
    const args = JSON.parse(new TextDecoder().decode(FS.readFile("/recomp/args.json"))) as {
      arm9: string[];
      arm7: string[];
    };
    const io = (out: string) => ["--extract", "/b/extract", "--out", out];
    step("extract", "/b/extract", ["tools/extract_rom.py", "/rom/rom.nds", "/b/extract"]);
    if (data.steps.includes("build"))
      step("build", "/b/recomp", ["recomp/build.py", ...io("/b/recomp"), ...args.arm9]);
    if (data.steps.includes("arm7"))
      step("arm7", "/b/recomp7", ["recomp/arm7.py", ...io("/b/recomp7"), ...args.arm7]);
  } catch (e) {
    // Pyodide's PythonError has the exception's name in `type`; its traceback stays here
    const type = (e as { type?: unknown }).type;
    if (typeof type === "string") {
      console.error(e);
      post({ t: "error", python: true, message: type });
    } else post({ t: "error", python: false, message: e instanceof Error ? e.message : String(e) });
  }
};
