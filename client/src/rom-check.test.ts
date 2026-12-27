import { expect, test } from "bun:test";
import { zipSync } from "fflate";
import { checkNds, type RomOut } from "./rom-check";

async function checkZip(zip: Uint8Array) {
  const worker = new Worker(new URL("./rom-worker.ts", import.meta.url));
  try {
    return await new Promise<RomOut>((resolve, reject) => {
      worker.onmessage = (event) => resolve(event.data);
      worker.onerror = reject;
      worker.postMessage(new File([new Uint8Array(zip)], "game.zip"));
    });
  } finally {
    worker.terminate();
  }
}

test("a cut-off ROM gives the expected size without claiming a checksum failure", async () => {
  const bytes = new TextEncoder().encode("............YDQE");
  const raw = await checkNds(new File([bytes], "game.nds"));
  expect(raw).toMatchObject({ ok: false, reason: expect.stringContaining("256 MiB") });
  expect(await checkZip(zipSync({ "game.nds": bytes }))).toEqual(raw);
});

test("ZIP without browser storage tells the player to pick the unzipped file", async () => {
  // Bun workers have no private file system. Only the directory is read before storage opens.
  const zip = zipSync({ "game.nds": new Uint8Array(16) });
  const directory = new DataView(zip.buffer).getUint32(zip.length - 6, true);
  new DataView(zip.buffer).setUint32(directory + 24, 256 << 20, true);
  expect(await checkZip(zip)).toMatchObject({ ok: false, reason: expect.stringContaining(".nds") });
});
