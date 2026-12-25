import { unpackPicture } from "@dqix/wire/picture";
import { drawScreens } from "./screens.ts";

const canvas = document.querySelector("canvas");
if (!canvas) throw new Error("no canvas");

const load = async (file: string) =>
  unpackPicture(new Uint8Array(await (await fetch(`/pictures/${file}`)).arrayBuffer()));

const toBase64 = (bytes: Uint8Array) => {
  let text = "";
  for (let i = 0; i < bytes.length; i += 0x8000)
    text += String.fromCharCode(...bytes.subarray(i, i + 0x8000));
  return btoa(text);
};

/** What scripts that drive this page call. */
const dev = {
  /** The DS's own screens of a picture file. */
  async screens(file: string) {
    const gl = new OffscreenCanvas(1, 1).getContext("webgl2");
    if (!gl) throw new Error("no WebGL2");
    return toBase64(drawScreens(gl, await load(file)));
  },
};
declare global {
  interface Window {
    dev: typeof dev;
  }
}
window.dev = dev;
