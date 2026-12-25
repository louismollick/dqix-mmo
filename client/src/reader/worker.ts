import { createIndexedDbStorage } from "@yomitan-core/web";
import { createYomitan } from "yomitan-core";
import type { Request } from "./dictionary";
import { reader } from "./engine";

async function open() {
  const client = await createYomitan({ storage: createIndexedDbStorage({ name: "dqix-reader" }) });
  await client.profile.syncDictionaries();
  return reader(client);
}

let engine: ReturnType<typeof open> | undefined;
let refresh = false;
self.onmessage = async ({ data, ports }: MessageEvent<Request>) => {
  const port = ports[0];
  if (data.type === "refresh") {
    refresh = true;
    return;
  }
  if (!port) return;
  try {
    if (!engine || refresh) {
      // Install a single barrier for all following lookups, including
      // requests arriving while syncDictionaries is still running.
      refresh = false;
      const next = engine
        ? engine.then(async (run) => {
            await run({ type: "refresh" }, () => {});
            return run;
          })
        : open();
      engine = next.catch((error) => {
        engine = undefined;
        throw error;
      });
    }
    const run = await engine;
    const value = await run(data, (progress) => port.postMessage({ progress }));
    port.postMessage({ value });
  } catch (error) {
    port.postMessage({ error: error instanceof Error ? error.message : String(error) });
  } finally {
    port.close();
  }
};
