import { unpackPicture } from "@dqix/wire/picture";
import { Renderer } from "../src/render/renderer.ts";
import { drawScreens } from "./screens.ts";

const canvas = document.querySelector("canvas");
if (!canvas) throw new Error("no canvas");

const renderer = new Renderer(canvas, {
  side: 43,
  mostScale: Math.min(innerWidth, innerHeight) < 500 ? 4 : 12,
});
const fitCanvas = () => {
  canvas.width = Math.round(innerWidth * devicePixelRatio);
  canvas.height = Math.round(innerHeight * devicePixelRatio);
};
fitCanvas();
addEventListener("resize", fitCanvas);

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
  renderer,
  /** Shows picture files one after the other, as if the game had made them, and returns the last as PNG. */
  async show(files: string[]) {
    for (const picture of await Promise.all(files.map(load))) {
      renderer.load(picture);
      renderer.draw();
    }
    return canvas.toDataURL("image/png");
  },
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

const file = new URLSearchParams(location.search).get("picture");
if (file) dev.show([file]);
