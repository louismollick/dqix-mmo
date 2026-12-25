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
self.onmessage = async ({ data, ports }: MessageEvent<Request>) => {
  const port = ports[0];
  if (!port) return;
  try {
    engine ??= open().catch((error) => {
      engine = undefined;
      throw error;
    });
    const run = await engine;
    const value = await run(data, (progress) => port.postMessage({ progress }));
    port.postMessage({ value });
  } catch (error) {
    port.postMessage({ error: error instanceof Error ? error.message : String(error) });
  } finally {
    port.close();
  }
};
