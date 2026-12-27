import { Renderer } from "../client/src/render/renderer.ts";
import { Rom } from "../packages/rom/src/rom.ts";
import { ArtReader } from "../packages/wire/src/art.ts";
import { Decoder } from "../packages/wire/src/stream.ts";

async function draw() {
  const files = document.querySelector("input")?.files;
  const canvas = document.querySelector("canvas");
  if (!files?.[0] || !files[1] || !canvas) throw Error("Missing replay files");
  const bytes = new Uint8Array(await files[0].arrayBuffer());
  const rom = new Rom((offset, length) => bytes.subarray(offset, offset + length));
  const update = new Decoder(new ArtReader(rom)).decode(new Uint8Array(await files[1].arrayBuffer()));
  const renderer = new Renderer(canvas, { rom, mostScale: 12 });
  renderer.memory.now++;
  for (const { address, data, paint } of update.memory) renderer.memory.write(address, data, paint);
  renderer.show(update);
  renderer.draw();
  return canvas.toDataURL();
}
Object.assign(window, { draw });
