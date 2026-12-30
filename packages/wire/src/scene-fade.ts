import { Q } from "@dqix/rom/contact";
import type { SceneCue } from "./stage.ts";

type Fade = { shown?: number; value: number; target: number; remaining: number; locked: boolean };
type Illumination = { value: number; from: number; target: number; elapsed: number; duration: number };
export type SceneDisplay = { main?: Fade; second?: Fade; top?: boolean; light?: Illumination };

const f = Math.fround;
function advance(fade: Fade) {
  const { remaining, target, value } = fade;
  if (!remaining) return fade;
  const step = f(33 * f(f(target - value) / remaining));
  return {
    ...fade,
    remaining: Math.max(0, remaining - 33),
    value: remaining <= 33 ? target : f(value + step),
  };
}

// Brightness runs on both displays independently. While locked, a transition
// keeps playing but ordinary fade commands cannot replace it.
export function sceneDisplay(previous: SceneDisplay | undefined, cues: SceneCue[]) {
  const screen = { ...previous };
  for (const { command, args } of cues) {
    if (command === 578) {
      const from = screen.light?.value ?? Q;
      const target = Math.trunc(Number(args[0]) * Q);
      const duration = (Number(args[1] ?? 0) * 33) & 0xffff;
      screen.light = { from, target, elapsed: 0, duration, value: duration ? from : target };
      continue;
    }
    if (command === 109 || command === 110) {
      screen.top = command === 109;
      continue;
    }
    const op =
      command === 100 || command === 101
        ? command - 100
        : command >= 104 && command <= 107
          ? command - 102
          : command >= 111 && command <= 122
            ? command - 105
            : -1;
    if (op < 0) continue;
    const target = op % 2 ? Number(args[1] ?? -16) : 0;
    const remaining = Math.trunc(f(Number(args[0]) * f(16.667)));
    for (const key of ["main", "second"] as const) {
      if (key === "second" ? op % 6 >= 4 : op % 6 === 2 || op % 6 === 3) continue;
      const prior = screen[key];
      if (prior?.locked && op < 12) continue;
      screen[key] = {
        value: remaining ? (prior?.value ?? 0) : target,
        target,
        remaining,
        locked: op >= 6 && op < 12,
      };
    }
  }
  // The new brightness reaches the register after this frame is drawn.
  for (const key of ["main", "second"] as const) {
    const fade = screen[key];
    if (!fade) continue;
    const updated = advance(fade);
    screen[key] = { ...updated, shown: previous?.[key]?.value ?? updated.value };
  }
  // Scene lighting changes the two directional lights and sky, independently
  // of the display registers. Interpolate from the original sample each time.
  const light = screen.light;
  if (light && light.elapsed < light.duration) {
    const elapsed = Math.min(light.duration, light.elapsed + 33);
    const change = f(f(elapsed / light.duration) * (light.target - light.from));
    screen.light = { ...light, elapsed, value: Math.trunc(f(light.from + change)) };
  }
  if (screen.main || screen.second || screen.top !== undefined || screen.light) return screen;
}

export function brightness(value: number) {
  const n = Math.trunc(value);
  return n ? (n > 0 ? 0x4000 : 0x8000) | Math.abs(n) : 0;
}
