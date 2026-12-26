import { createHash } from "node:crypto";
import { readFileSync } from "node:fs";
import { createInterface } from "node:readline";
import { Readable } from "node:stream";
import { BUTTONS, type Input } from "../src/console.ts";

const { right, left, down, up, select, start, b, a, y, x, l, r } = BUTTONS;
const columns = [right, left, down, up, select, start, b, a, y, x, l, r];
export const bootTime = Date.UTC(2009, 0, 1) / 1000;

// Only the text DSM format and boot settings of the US trial. The last button
// column (lid) and commands such as reset have no Console.frame equivalent.
export async function* readMovie(source: Readable): AsyncGenerator<Input> {
  const lines = createInterface({ input: source, crlfDelay: Infinity });
  const required = new Set([
    "version 1",
    "romSerial NTR-YDQE-USA",
    "firmLanguage 1",
    "rtcStartNew 2009-JAN-01 00:00:00:000",
  ]);
  let frame = 0;
  try {
    for await (const line of lines) {
      if (!frame && !line.startsWith("|")) {
        if (line.includes("|") || /^(savestate|sram|binary 1)\b/i.test(line))
          throw new Error("Unsupported DSM startup");
        required.delete(line);
        continue;
      }
      if (required.size) throw new Error("Expected an English US DSM with the trial clock");
      frame++;
      const row = /^\|0\|([R.][L.][D.][U.][T.][S.][B.][A.][Y.][X.][W.][E.])\.(\d{3}) (\d{3}) ([01])\|$/.exec(
        line,
      );
      if (!row || Number(row[2]) > 255 || Number(row[3]) > 191)
        throw new Error(`Invalid or unsupported DSM frame ${frame}`);
      const buttons = columns.reduce((mask, key, i) => (row[1]?.[i] === "." ? mask : mask | key), 0);
      const touch = row[4] === "1" ? { x: Number(row[2]), y: Number(row[3]) } : undefined;
      yield { buttons, touch };
    }
    if (!frame) throw new Error("Missing DSM frames");
  } finally {
    lines.close();
    source.destroy();
  }
}

// Verify the exact bytes that supply the inputs, including the unused tail.
export function referenceMovie(path: string) {
  const data = readFileSync(path);
  if (
    createHash("sha256").update(data).digest("hex") !==
    "43ead6237af124655ba16bfc10a0bf19b3d35f735f6a58fb2e5e79a71bf8a4a7"
  )
    throw Error("Expected the unmodified English US DSM (5777S)");
  function* chunks() {
    for (let i = 0; i < data.length; i += 65536) yield data.subarray(i, i + 65536);
  }
  return readMovie(Readable.from(chunks()));
}
