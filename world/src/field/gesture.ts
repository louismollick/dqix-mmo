import { mul } from "@dqix/rom/contact";
import { type Rom, view } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";
import { closeupWeight } from "@dqix/rom/walk";
import type { Hero } from "../hero.ts";
import { required } from "../records.ts";
import { recordGesture } from "../tricks.ts";
import { jointClip } from "./archive.ts";
import type { Trip } from "./trip.ts";

function motions(rom: Rom, sex: number, gesture: number, single: boolean) {
  const path = `data/chara/sg${String(gesture).padStart(2, "0")}${sex ? "w" : "m"}.chr`;
  const parts = unfold(rom.file(path)).flatMap((open) => open());
  const config = required(parts.find((b) => b.length >= 20 && view(b).getUint16(16, true) === 100));
  const once = jointClip(parts, config, "sigusa");
  const names = once ? ["sigusa"] : ["in", "loop", "out"];
  return names.map((name) => {
    const { duration, rate, motion } = required(once ?? jointClip(parts, config, name));
    // Same 33 ms fixed-point step as the field renderer.
    const ticks = Math.ceil(duration / mul(7951, rate));
    return { gesture, motion, rate, ticks, loop: single && name === "loop" };
  });
}
export type Performance = { clips: ReturnType<typeof motions>; start: number };

export function gestureZoom(t: Trip, approach: boolean) {
  const last = t.closeup;
  const from = last ? closeupWeight(t.tick - last.start, last.approach, last.from) : 0;
  t.closeup = { approach, start: t.tick, from };
}

// The menu counts the choice immediately. UpdateGesture dispatches the
// area trigger only after the last joint clip, including a chain's exit.
export function performing(hero: Hero, rom: Rom, t: Trip) {
  const task = t.pending;
  if (task?.kind !== "gesture") return false;
  if (!task.performance) {
    const sex = hero.party(0).sex;
    const clips = task.sequence.flatMap((id) => motions(rom, sex, id, task.sequence.length === 1));
    // Queue on selection, install on the next update, then start the clock.
    task.performance = { clips, start: t.tick + 2 };
    recordGesture(hero);
    gestureZoom(t, true);
    return true;
  }
  const p = task.performance;
  const clip = required(p.clips[0]);
  if (clip.loop || t.tick - p.start < clip.ticks) return true;
  p.clips.shift();
  if (p.clips.length) {
    p.start = t.tick + 1;
    return true;
  }
  gestureZoom(t, false);
  return false;
}
