/** Puts a 2D chip's picture and the 3D picture together into one screen, at any size. */
import type { TextBox } from "../game/reader-text";
import type { FlatPicture } from "./flat.ts";
import { HOW } from "./flat.ts";
import { type Gl, newProgram, newTexture, WHOLE } from "./gl.ts";
import type { LetterDrawer } from "./ink.ts";

const FRAGMENT = `#version 300 es
precision highp float;
precision highp int;
precision highp usampler2D;
out vec4 result;
uniform usampler2D front;
uniform usampler2D back;
uniform sampler2D world;
uniform float scale;
uniform int side;         // how many of the DS's pixels are added left and right
uniform bool isNarrow;    // a scene made only for the DS's width: black sides
uniform float worldWeight;
uniform float brightness;
uniform float fade;       // -1 black to 1 white

vec3 faded(vec3 c) { return fade > 0.0 ? c + (63.0 - c) * fade : c + c * fade; }
bool showsWorld(ivec2 at) { return (texelFetch(front, at, 0).a & 3u) != 0u; }

void main() {
  vec2 at = vec2(gl_FragCoord.x / scale - float(side), 192.0 - gl_FragCoord.y / scale);
  ivec2 here = ivec2(floor(at));
  ivec2 there = here;     // where what is behind the 3D is read
  if (here.x < 0 || here.x > 255) {
    // Beyond the DS's picture: the 3D goes on where the edge shows it, and 2D in front or behind is mirrored.
    int mirrored = clamp(here.x < 0 ? -1 - here.x : 511 - here.x, 0, 255);
    int inwards = here.x < 0 ? 1 : -1;
    here.x = here.x < 0 ? 0 : 255;
    int steps = 0;
    while (steps < 8 && !showsWorld(here)) { here.x += inwards; steps++; }
    if (isNarrow || steps == 8) { result = vec4(faded(vec3(0.0)) / 63.0, 1.0); return; }
    there.x = mirrored;
    bool isVeil = (texelFetch(front, here, 0).a & 3u) == ${HOW.BLENDED}u;
    if (isVeil && (texelFetch(front, there, 0).a & 3u) == ${HOW.BLENDED}u) here.x = mirrored;
  }
  uvec4 a = texelFetch(front, here, 0);
  vec3 colour = vec3(a.rgb);
  uint how = a.a;
  if ((how & 3u) != ${HOW.FLAT}u) {
    uvec4 b = texelFetch(back, there, 0);
    vec4 w = texelFetch(world, ivec2(gl_FragCoord.xy), 0);
    w.rgb *= 63.0;
    if ((how & 3u) == ${HOW.WORLD}u) {
      if (w.a > 0.0) {
        colour = w.rgb;
        if ((how & ${HOW.SEE_THROUGH}u) != 0u) colour = w.a > 0.99 ? w.rgb : mix(vec3(b.rgb), w.rgb, (w.a * 31.0 + 1.0) / 32.0);
        else if ((how & ${HOW.BRIGHTER}u) != 0u) colour += (63.0 - colour) * brightness;
        else if ((how & ${HOW.DARKER}u) != 0u) colour -= colour * brightness;
      } else if (there.x != here.x) colour = vec3(b.rgb);
    } else if (w.a > 0.0 || (how & ${HOW.OVER_WORLD_ONLY}u) == 0u) {
      float mine = float(b.a) / 16.0;
      float its = (how & ${HOW.OWN_ALPHA}u) != 0u ? 1.0 - mine : worldWeight;
      colour = min(colour * mine + (w.a > 0.0 ? w.rgb : vec3(b.rgb)) * its, 63.0);
    }
  }
  result = vec4(faded(colour) / 63.0, 1.0);
}`;

/** A screen's picture on the graphics card. */
export type Screen = { texture: WebGLTexture; width: number; height: number; framebuffer: WebGLFramebuffer };

// Keep the full-size targets ready while the phone shows the cheaper field.
// Only the two sizes for the current layout are kept.
export class Screens {
  private normal?: Screen;
  private field?: Screen;

  get(gl: Gl, width: number, height: number, small = false) {
    const slot = small ? "field" : "normal";
    const old = this[slot];
    if (old?.width === width && old.height === height) return old;
    gl.deleteTexture(old?.texture ?? null);
    const framebuffer = old?.framebuffer ?? gl.createFramebuffer();
    const texture = newTexture(gl, gl.RGBA8, width, height);
    gl.bindFramebuffer(gl.FRAMEBUFFER, framebuffer);
    gl.framebufferTexture2D(gl.FRAMEBUFFER, gl.COLOR_ATTACHMENT0, gl.TEXTURE_2D, texture, 0);
    const screen = { texture, width, height, framebuffer };
    this[slot] = screen;
    return screen;
  }
}

export type ScreenView = {
  small?: boolean;
  /** Pixels for each of the DS's. */
  scale: number;
  /** How many of the DS's pixels are added on each side. The 3D picture must be as large. */
  side: number;
  isNarrow: boolean;
};

/** Makes the screens of one 2D chip. Keep one for each chip. */
export class Composer {
  readonly text: TextBox[] = [];
  private readonly program;
  private readonly front;
  private readonly back;
  /** The layer on top at each pixel, and the backgrounds there (FlatPicture.layers). */
  readonly layers;
  private uploaded?: Uint32Array;
  private version: number | undefined;
  private readonly screens = new Screens();

  constructor(
    private readonly gl: Gl,
    /** Needed if the chip's picture has letters. */
    private readonly letters?: LetterDrawer,
  ) {
    this.program = newProgram(gl, WHOLE, FRAGMENT);
    this.front = newTexture(gl, gl.RGBA8UI, 256, 192);
    this.back = newTexture(gl, gl.RGBA8UI, 256, 192);
    this.layers = newTexture(gl, gl.R8UI, 256, 192);
  }

  compose(picture: FlatPicture, world: WebGLTexture | null, view: ScreenView): Screen {
    const { gl, program } = this;
    const width = (256 + 2 * view.side) * view.scale;
    const height = 192 * view.scale;
    const screen = this.screens.get(gl, width, height, view.small);
    gl.bindFramebuffer(gl.FRAMEBUFFER, screen.framebuffer);
    gl.viewport(0, 0, width, height);
    gl.disable(gl.BLEND);
    gl.useProgram(program.program);
    [this.front, this.back, world].forEach((texture, i) => {
      gl.activeTexture(gl.TEXTURE0 + i);
      gl.bindTexture(gl.TEXTURE_2D, texture);
      gl.uniform1i(program.at(["front", "back", "world"][i] ?? ""), i);
    });
    // Movies and the chip count versions independently.
    const isBare = picture.letters.length > 0;
    const front = isBare ? picture.bareFront : picture.front;
    if (this.uploaded !== front || this.version !== picture.version) {
      this.uploaded = front;
      this.version = picture.version;
      this.upload(gl.TEXTURE0, front);
      this.upload(gl.TEXTURE1, isBare ? picture.bareBack : picture.back);
      gl.activeTexture(gl.TEXTURE3);
      gl.bindTexture(gl.TEXTURE_2D, this.layers);
      gl.texSubImage2D(gl.TEXTURE_2D, 0, 0, 0, 256, 192, gl.RED_INTEGER, gl.UNSIGNED_BYTE, picture.layers);
    }
    gl.uniform1f(program.at("scale"), view.scale);
    gl.uniform1i(program.at("side"), view.side);
    gl.uniform1i(program.at("isNarrow"), view.isNarrow ? 1 : 0);
    gl.uniform1f(program.at("worldWeight"), picture.worldWeight / 16);
    gl.uniform1f(program.at("brightness"), picture.brightness / 16);
    gl.uniform1f(program.at("fade"), picture.fade / 16);
    gl.drawArrays(gl.TRIANGLES, 0, 3);
    gl.activeTexture(gl.TEXTURE0);
    this.text.length = 0;
    this.letters?.draw(screen, picture, world, view, this.text);
    return screen;
  }

  private upload(unit: number, pixels: Uint32Array) {
    const { gl } = this;
    gl.activeTexture(unit);
    const bytes = new Uint8Array(pixels.buffer);
    gl.texSubImage2D(gl.TEXTURE_2D, 0, 0, 0, 256, 192, gl.RGBA_INTEGER, gl.UNSIGNED_BYTE, bytes);
  }
}
