/** Puts the layout's pieces on the window. */
import { type Gl, newProgram } from "./gl.ts";
import type { Piece, Plan, Rect } from "./layout.ts";

const VERTEX = `#version 300 es
uniform bool turned;
uniform vec4 target; // left, bottom, width, height, in the window's -1 to 1
uniform vec4 part;   // left, top, width, height, in the DS's pixels
out vec2 at;
void main() {
  vec2 corner = vec2(gl_VertexID & 1, gl_VertexID >> 1);
  at = part.xy + vec2(corner.x, 1.0 - corner.y) * part.zw;
  vec2 p = target.xy + corner * target.zw;
  gl_Position = vec4(turned ? vec2(p.y, -p.x) : p, 0.0, 1.0);
}`;

const FRAGMENT = `#version 300 es
precision highp float;
precision highp int;
in vec2 at;
out vec4 result;
uniform sampler2D picture;
uniform highp usampler2D layers;
uniform float side;      // the picture's pixels left of the DS's
uniform float scale;     // its pixels for each of the DS's
uniform float light;
uniform float solid;
uniform uint only;

vec3 read(vec2 ds, vec2 taken) {
  vec2 size = vec2(textureSize(picture, 0));
  vec2 p = vec2(ds.x + side, size.y / scale - ds.y) * scale;
  // enlarged: pixels stay sharp, with an edge as wide as one of the window's
  vec2 edge = clamp((fract(p - 0.5) - 0.5) / max(taken, vec2(1e-4)) + 0.5, 0.0, 1.0);
  vec2 sharp = floor(p - 0.5) + 0.5 + edge;
  return texture(picture, mix(sharp, p, step(vec2(1.0), taken)) / size).rgb;
}
bool isThere(ivec2 p) {
  return ((texelFetch(layers, clamp(p, ivec2(0), ivec2(255, 191)), 0).r >> 4) & only) != 0u;
}
void main() {
  vec2 here = at;
  if (only != 0u) {
    ivec2 p = ivec2(floor(at));
    if (!isThere(p)) discard;
    // stay clear of pixels that don't belong to it
    vec2 f = at - vec2(p);
    vec2 reach = min(fwidth(at), vec2(0.5));
    if (!isThere(p - ivec2(1, 0))) f.x = max(f.x, reach.x);
    if (!isThere(p + ivec2(1, 0))) f.x = min(f.x, 1.0 - reach.x);
    if (!isThere(p - ivec2(0, 1))) f.y = max(f.y, reach.y);
    if (!isThere(p + ivec2(0, 1))) f.y = min(f.y, 1.0 - reach.y);
    here = vec2(p) + f;
  }
  vec2 footprint = fwidth(at);
  vec2 taken = footprint * scale;
  vec3 c;
  if (only == 0u && all(lessThanEqual(taken, vec2(2.0 / 3.0)))) {
    // At 1.5x magnification or more all four taps blend the same two
    // texels per axis. Average their weights before a single linear read.
    vec2 size = vec2(textureSize(picture, 0));
    vec2 p = vec2((here.x + side) * scale, size.y - here.y * scale) - 0.5;
    vec2 w = (fract(p) - 0.5) / taken + 0.5;
    vec2 edge = 0.5 * (clamp(w - 0.25, 0.0, 1.0) + clamp(w + 0.25, 0.0, 1.0));
    c = texture(picture, (floor(p) + 0.5 + edge) / size).rgb;
  } else {
    vec2 q = footprint * 0.25;
    c = (read(here - q, taken) + read(here + q, taken) +
      read(here + vec2(q.x, -q.y), taken) + read(here + vec2(-q.x, q.y), taken)) / 4.0;
  }
  float white = smoothstep(0.80, 0.92, min(c.r, min(c.g, c.b)));
  result = vec4(c * light, mix(solid, 1.0, white));
}`;

/** A picture the pieces are cut from. */
export type Cut = {
  texture: WebGLTexture;
  layers: WebGLTexture | null;
  side: number;
  scale: number;
  part?: Rect;
};

export class Presenter {
  private readonly program;
  private readonly smooth;

  constructor(private readonly gl: Gl) {
    this.program = newProgram(gl, VERTEX, FRAGMENT);
    this.smooth = gl.createSampler();
    gl.samplerParameteri(this.smooth, gl.TEXTURE_MIN_FILTER, gl.LINEAR);
    gl.samplerParameteri(this.smooth, gl.TEXTURE_MAG_FILTER, gl.LINEAR);
    gl.samplerParameteri(this.smooth, gl.TEXTURE_WRAP_S, gl.CLAMP_TO_EDGE);
    gl.samplerParameteri(this.smooth, gl.TEXTURE_WRAP_T, gl.CLAMP_TO_EDGE);
  }

  /** Draws the plan as large as fits, in the middle of the canvas. */
  present(plan: Plan, cut: (piece: Piece) => Cut | undefined, turned = false) {
    const { gl, program } = this;
    const width = turned ? gl.drawingBufferHeight : gl.drawingBufferWidth;
    const height = turned ? gl.drawingBufferWidth : gl.drawingBufferHeight;
    const { zoom, x, y } = fit(plan, width, height);
    gl.bindFramebuffer(gl.FRAMEBUFFER, null);
    gl.viewport(0, 0, gl.drawingBufferWidth, gl.drawingBufferHeight);
    gl.clearColor(0, 0, 0, 1);
    gl.clear(gl.COLOR_BUFFER_BIT);
    gl.useProgram(program.program);
    gl.uniform1i(program.at("turned"), Number(turned));
    gl.uniform1i(program.at("picture"), 0);
    gl.uniform1i(program.at("layers"), 1);
    gl.enable(gl.BLEND);
    gl.blendEquation(gl.FUNC_ADD);
    gl.blendFuncSeparate(gl.SRC_ALPHA, gl.ONE_MINUS_SRC_ALPHA, gl.ONE, gl.ONE);
    gl.bindSampler(0, this.smooth);
    for (const piece of plan.pieces) {
      const picture = cut(piece);
      if (!picture) continue;
      gl.activeTexture(gl.TEXTURE1);
      gl.bindTexture(gl.TEXTURE_2D, picture.layers);
      gl.activeTexture(gl.TEXTURE0);
      gl.bindTexture(gl.TEXTURE_2D, picture.texture);
      const { to } = piece;
      const part = picture.part ?? piece.part;
      const [left, bottom] = [x + to.x * zoom, height - y - (to.y + to.h) * zoom];
      const across = (v: number) => (v * 2) / width;
      const up = (v: number) => (v * 2) / height;
      gl.uniform4f(
        program.at("target"),
        across(left) - 1,
        up(bottom) - 1,
        across(to.w * zoom),
        up(to.h * zoom),
      );
      gl.uniform4f(program.at("part"), part.x, part.y, part.w, part.h);
      gl.uniform1f(program.at("side"), picture.side);
      gl.uniform1f(program.at("scale"), picture.scale);
      gl.uniform1f(program.at("light"), piece.light);
      gl.uniform1f(program.at("solid"), piece.solid);
      gl.uniform1ui(program.at("only"), piece.only);
      gl.drawArrays(gl.TRIANGLE_STRIP, 0, 4);
    }
    gl.bindSampler(0, null);
    gl.disable(gl.BLEND);
  }
}

/** How large the layout is in a window (its pixels for each of the DS's), and where it starts. */
export function fit(plan: { width: number; height: number }, width: number, height: number) {
  const zoom = Math.min(width / plan.width, height / plan.height);
  return {
    zoom,
    x: Math.floor((width - plan.width * zoom) / 2),
    y: Math.floor((height - plan.height * zoom) / 2),
  };
}
