import type { TermDictionaryEntry } from "yomitan-core";

export type Result = {
  word: string;
  reading: string;
  meanings: string[];
  kanji?: string[];
  frequency?: string;
  entry: TermDictionaryEntry;
  sentence: { text: string; offset: number };
};

export type Request =
  | { type: "refresh" }
  | { type: "install" }
  | { type: "remove" }
  | { type: "importAnki"; json: unknown }
  | { type: "segment"; text: string }
  | { type: "lookup"; text: string; offset: number }
  | { type: "add"; revision: string; result: Result; screenshot: Blob | null };

let worker: Worker | undefined;

window.addEventListener("storage", (e) => {
  // A different tab completed an installation. Queue the refresh before
  // a lookup can reuse this worker's old profile or segmentation cache.
  if (e.key === "dqix.yomitan" && e.newValue === "ready") worker?.postMessage({ type: "refresh" });
});

// Each request gets a reply port so simultaneous lookups can't exchange results.
function call<T>(request: Request, progress?: (message: string) => void): Promise<T> {
  return new Promise((resolve, reject) => {
    worker ??= new Worker(new URL("./worker.ts", import.meta.url), { type: "module" });
    const engine = worker;
    const { port1, port2 } = new MessageChannel();
    function finish() {
      port1.close();
      engine.removeEventListener("error", failed);
    }
    function failed() {
      finish();
      engine.terminate();
      if (worker === engine) worker = undefined;
      reject(new Error("Dictionary worker stopped"));
    }
    engine.addEventListener("error", failed);
    port1.onmessage = ({ data }: MessageEvent<{ progress: string } | { error: string } | { value: T }>) => {
      if ("progress" in data) return progress?.(data.progress);
      finish();
      if ("error" in data) reject(new Error(data.error));
      else resolve(data.value);
    };
    engine.postMessage(request, [port2]);
  });
}

export function install(progress: (message: string) => void): Promise<void> {
  return call({ type: "install" }, progress);
}
export function remove(): Promise<void> {
  return call({ type: "remove" });
}
export function importAnki(json: unknown): Promise<{ server: string; deck: string; revision: string }> {
  return call({ type: "importAnki", json });
}
export function segment(text: string): Promise<string[]> {
  return call({ type: "segment", text });
}
export function lookup(text: string, offset: number): Promise<Result | null> {
  return call({ type: "lookup", text, offset });
}
export function add(result: Result, screenshot: Blob | null, revision: string): Promise<void> {
  return call({ type: "add", result, screenshot, revision });
}
