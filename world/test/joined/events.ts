import { view } from "@dqix/rom/rom";
import { animationTicks } from "../../src/stage.ts";

export function animationLengths(file: DataView, animations: Record<number, string>) {
  const lengths: Record<number, number> = {};
  for (const [key, config] of Object.entries(animations)) {
    const off = Number(key);
    let i = file.getUint32(8, true) + off,
      name = "";
    while (file.getUint8(i)) name += String.fromCharCode(file.getUint8(i++));
    lengths[off] = animationTicks(view(Buffer.from(config, "base64")), name, 33);
  }
  return lengths;
}
