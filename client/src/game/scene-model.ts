import { atan2, mul, type Point, Q } from "@dqix/rom/contact";
import { view } from "@dqix/rom/rom";
import type { FieldActor } from "@dqix/wire/facts";
import { blendTicks, type SceneActor, type SceneClip } from "@dqix/wire/scene-actor";
import type { SceneStage } from "@dqix/wire/stage";
import { attachments } from "./appearance.ts";
import {
  direction,
  lookAt,
  orbitParameters,
  orbitPosition,
  type Vector,
  type View,
} from "./battle/lineup.ts";
import { bones } from "./battle/opening.ts";
import type { FieldModels } from "./field-model.ts";

type Model = NonNullable<ReturnType<FieldModels["scene"]>>;

// Object3D::AdvanceAnimations_v1 holds the source pose for the entire
// transition. Each step truncates the change, not the remaining weight.
export function blendWeight(age: number) {
  let weight = Q,
    remaining = 200;
  for (let i = 0; i < age; i++) {
    const dt = 33;
    if (remaining < dt) return 0;
    const rate = Math.fround(weight / Q / remaining);
    weight -= Math.trunc(Q * Math.fround(dt * rate));
    remaining -= dt;
  }
  return weight;
}

type Outfit = (name: string, age: number, once: boolean) => { motion: Uint8Array; time: number };

function sampleClip(
  model: Model | undefined,
  clip: SceneClip | undefined,
  age: number,
  loop: boolean,
  outfit?: Outfit,
) {
  let action = clip ? model?.actions.find((a) => a.name === clip.name) : model?.actions[0];
  const fallback = !action && clip?.restored;
  if (fallback) action = model?.actions.find((a) => a.name === "stand");
  const name = action?.name ?? clip?.name ?? "";
  const named = model?.motions.get(name);
  const elapsedTicks = Math.max(0, age - (clip?.blend ? blendTicks : 0));
  // A party member can switch between event and ordinary outfit clips in
  // one blend. Resolve each side from its own archive before the single-clip fallback.
  if (!action && !named && outfit && (name === "stand" || name === "walk" || name === "run")) {
    return { ...outfit(name, elapsedTicks, !!clip?.once), clips: undefined };
  }
  const motion = named ?? (model?.motions.size === 1 ? model.motions.values().next().value : undefined);
  const clips =
    model?.clips.get(name) ?? (model?.clips.size === 1 ? model.clips.values().next().value : undefined);
  let time = 0;
  if (action) {
    const start = named ? 0 : action.start;
    const span = named ? (view(named).getUint16(4, true) - 1) * Q : action.end - start,
      elapsed = elapsedTicks * mul(7951, action.rate) + (named && !clip ? action.start : 0);
    time =
      start + (span <= 0 ? 0 : clip?.once && !loop && !fallback ? Math.min(span, elapsed) : elapsed % span);
  }
  return { motion, time, clips };
}

export function scenePose(
  model: Model | undefined,
  actor: SceneActor,
  tick: number,
  loop = false,
  outfit?: Outfit,
) {
  const { clip, from } = actor;
  const age = tick - (clip?.start ?? actor.idle ?? tick);
  const current = sampleClip(model, clip, age, loop, outfit);
  let blend: { motion: Uint8Array; time: number; weight: number } | undefined;
  if (clip?.blend && age < blendTicks - 1) {
    const source = sampleClip(
      model,
      from,
      clip.start - 1 - (from?.start ?? actor.idle ?? clip.start),
      loop,
      outfit,
    );
    if (source.motion && source.motion !== current.motion)
      blend = { motion: source.motion, time: source.time, weight: blendWeight(age + 1) };
  }
  return { ...current, blend };
}

type Follower = { object: number; x: number; y: number; z: number; yaw: number };

// Tracking reads joints after the view transform and inverts that transform
// again. Its fixed-point rounding feeds into the next camera sample. Retain the
// opening view so a mid-shot join gets the same framing as continuous playback.
export class TrackingCamera {
  private last?: {
    key: string;
    tick: number;
    matrix: View;
    opening: View;
    follower: Follower | undefined;
    orbit?: { target: Point; yaw: number; distance: number };
  };
  sample(stage: SceneStage, models: FieldModels, initial: View) {
    const camera = stage.camera,
      b = camera?.bones;
    if (!b || !camera) return;
    const actor = b.origin
      ? Object.values(stage.actors ?? {}).find((a) => a.object === b.slot)
      : stage.actors?.[b.slot];
    if (!actor?.clip) return;
    const spec = stage.models?.[actor.object],
      model = spec && models.scene(spec);
    if (!model) return;
    const slots = attachments(model.body),
      eye = slots.get(b.eye),
      target = slots.get(b.target);
    if (eye === undefined || target === undefined) return;
    const anchor = b.origin ? slots.get(b.origin) : undefined;
    const followed = b.origin
      ? Object.values(stage.actors ?? {}).find((a) => a.object === b.relativeTo)
      : undefined;
    const start = Math.max(b.start, b.seed?.start ?? actor.clip.start);
    const key = JSON.stringify([
      spec,
      b,
      actor.clip,
      actor.position,
      actor.rotation,
      actor.scale,
      followed?.rotation[1],
      camera.roll,
      initial,
    ]);
    const prior = this.last?.key === key && this.last.tick <= stage.tick ? this.last : undefined;
    let matrix = prior?.matrix ?? initial;
    let opening = prior?.opening;
    let follower = prior?.follower;
    let orbit = prior?.orbit;
    for (let i = prior ? prior.tick + 1 : start; i <= stage.tick; i++) {
      const seed = i < actor.clip.start ? b.seed : undefined;
      const { motion, time } = seed
        ? sampleClip(model, seed, i - seed.start, !!b.origin)
        : scenePose(model, actor, i, !!b.origin);
      const joint = bones(matrix, model.body, motion, time, actor.rotation[1]);
      const point = (slot: number): Vector => {
        const local = joint(slot);
        const component = (i: number) =>
          (actor.position[i] ?? 0) + mul(local[i] ?? 0, actor.scaled ? (actor.scale[i] ?? Q) : 266);
        return [component(0), component(1), component(2)];
      };
      // Some rigs also move an actor along a third joint. Every third
      // sample turns it halfway towards the direction it just travelled.
      if (anchor !== undefined && followed) {
        const [x, y, z] = point(anchor);
        let yaw = follower?.yaw ?? followed.rotation[1] ?? 0;
        if (follower && (i - start + 1) % 3 === 0) {
          const angle = atan2(x - follower.x, z - follower.z);
          yaw = mul(yaw + (angle < 0 ? angle + 0x6488 : angle), Q / 2);
        }
        follower = { object: followed.object, x, y, z, yaw };
      }
      const centre = point(target);
      const { yaw, desired, rise } = orbitParameters(point(eye), centre);
      orbit = { target: { x: centre[0], y: centre[1], z: centre[2] }, yaw, distance: desired };
      matrix = lookAt(
        orbitPosition(centre, direction(yaw), desired, rise),
        centre,
        seed ? seed.roll : camera.roll,
      );
      opening ??= matrix;
    }
    this.last = {
      key,
      tick: stage.tick,
      matrix,
      opening: opening ?? matrix,
      follower,
      ...(orbit && { orbit }),
    };
    return this.last;
  }
}

export function sceneModels(
  stage: SceneStage | undefined,
  models: FieldModels | undefined,
  actors: FieldActor[],
) {
  if (!stage?.actors || !models) return [];
  const camera = stage.camera?.bones;
  return Object.entries(stage.actors)
    .flatMap(([slot, actor]) => {
      if (actor.hidden || actor.alpha <= 0 || actor.npc !== null || actor.sprite || !actor.kind) return [];
      if (camera && (camera.origin ? actor.object : Number(slot)) === camera.slot) return [];
      const spec = stage.models?.[actor.object];
      const body =
        actor.resident === undefined ? undefined : actors.find((a) => a.id === `npc/${actor.resident}`)?.body;
      const path = body?.kind === "npc" ? `chara_sub/${body.style}.chr` : spec?.path;
      if (!path) return [];
      const model = models.scene({ ...spec, path }, undefined, actor.tint);
      if (!model) return [];
      const position = { x: actor.position[0] ?? 0, y: actor.position[1] ?? 0, z: actor.position[2] ?? 0 };
      const factor = actor.scaled ? Q : 266;
      const scale = (i: number) => mul(factor, actor.scale[i] ?? Q);
      return [
        {
          slot: Number(slot),
          actor,
          position,
          model,
          size: { x: scale(0), y: scale(1), z: scale(2) },
          ...scenePose(model, actor, stage.tick),
        },
      ];
    })
    .sort((a, b) => a.actor.object - b.actor.object);
}
