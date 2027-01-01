import { type Effect, foldSound, type SceneSound } from "@dqix/sound/score";
import {
  actors,
  models,
  type PoseChange,
  props,
  type SceneCast,
  type SceneModels,
  type SceneProps,
} from "./scene-actor.ts";
import { advanceCamera, cameraCue, type SceneCamera, sceneView } from "./scene-camera.ts";
import { type SceneDisplay, sceneDisplay } from "./scene-fade.ts";

// Resolved values only. Script addresses, flags and stack frames stay in the room.
export type SceneCue = {
  command: number;
  participants: { slot: number; object: number; kind: number; npc: number | null }[];
  args: (number | string)[];
};

export type SceneStage = {
  /** 30 Hz from the loading entry, including time spent waiting for input. */
  tick: number;
  sound?: SceneSound;
  mark?: {
    icon: number;
    point: { x: number; y: number; z: number };
    x: number;
    y: number;
    view?: ReturnType<typeof sceneView>;
  };
  caption?: { message: number; duration: number; start: number };
  camera?: SceneCamera;
  display?: SceneDisplay;
  actors?: SceneCast;
  models?: SceneModels;
  props?: SceneProps;
  light?: number;
  fog?: boolean;
  hideResidents?: true;
  hideZone?: true;
  castOnly?: true;
  partySlots?: Record<number, number>;
  wings?: boolean;
  halo?: boolean;
};

type Frame = {
  tick: number;
  cues: SceneCue[];
  poses?: PoseChange[];
  initial?: Pick<SceneStage, "wings" | "display">;
};
export type StageChange = SceneStage | Frame | null;

// A timed, borderless message is a projection over a running script.
// A close can be followed by the next message in the same update.
export function captionCue(cues: SceneCue[]) {
  let message: number | undefined,
    duration: number | undefined,
    centred = false;
  for (const { command, args } of cues) {
    if (command === 400 || command === 401) {
      message = command === 400 ? Number(args[0]) : undefined;
      duration = undefined;
      centred = false;
    }
    if (command === 409) duration = Number(args[0]);
    if (command === 411) centred = true;
  }
  if (message !== undefined && duration !== undefined && centred) return { message, duration };
}

// Only this update can travel as a delta. Neither JSON saves nor structured
// copies retain a link to earlier updates. A reloaded stage is self-contained.
const batches = new WeakMap<SceneStage, Frame>();

export function foldStage(
  previous: SceneStage | undefined,
  tick: number,
  cues: SceneCue[],
  poses: PoseChange[] = [],
  emit?: (effect: Effect) => void,
): SceneStage {
  const stage: SceneStage = { ...previous, tick };
  const caption = captionCue(cues);
  if (caption) stage.caption = { ...caption, start: tick };
  else if (cues.some((c) => c.command === 400 || c.command === 401)) delete stage.caption;
  const frame: Frame = { tick, cues };
  if (poses.length) frame.poses = poses;
  if (previous?.tick === -1 && (previous.wings === false || previous.display))
    frame.initial = {
      ...(previous.wings === false && { wings: false }),
      ...(previous.display && { display: previous.display }),
    };
  const cast = actors(previous?.actors, poses, cues, tick);
  if (cast) stage.actors = cast;
  else delete stage.actors;
  // Direct bindings (202 then 205) use kind 5 for an indexed object.
  // Setup residents also use kind 5, with an NPC number. Use the final
  // pose because a track can be rebound several times in one tick.
  for (const [slot, pose] of poses) {
    if (pose && pose.kind === undefined) continue;
    const actor = pose ? cast?.[slot] : previous?.actors?.[slot];
    if (actor?.kind !== 5 || actor.npc !== null || actor.object < 0 || actor.object >= 4) continue;
    if (pose) stage.partySlots = { ...stage.partySlots, [actor.object]: slot };
    else if (stage.partySlots?.[actor.object] === slot) {
      stage.partySlots = { ...stage.partySlots };
      delete stage.partySlots[actor.object];
    }
  }
  const resources = models(previous?.models, cast, cues);
  if (resources) stage.models = resources;
  else delete stage.models;
  const placements = props(previous?.props, cues, tick);
  if (placements) stage.props = placements;
  const display = sceneDisplay(previous?.display, cues);
  if (display) stage.display = display;
  for (const cue of cues) {
    // A party member can be bound to any script slot. Later model
    // assignments replace the role's kind but leave that binding intact.
    if (cue.command === 566) {
      const member = cue.participants[0];
      if (member && [0, 1, 9].includes(member.kind))
        stage.partySlots = { ...stage.partySlots, [member.object]: member.slot };
    }
    if (cue.command === 512 && Number(cue.args[0]) & 2) {
      if (cue.args[1]) stage.hideZone = true;
      else delete stage.hideZone;
    }
    if (cue.command === 568) {
      for (const mask of cue.args) {
        if (Number(mask) & 0x20) stage.hideResidents = true;
        if (Number(mask) & 4) stage.castOnly = true;
      }
    }
    // A reaction mark is projected once, before the next camera update.
    // Later commands move it in screen pixels independently of the actor.
    if (cue.command === 541) {
      const [slot, kind, dx = 0, dy = 0] = cue.args;
      const actor = cast?.[Number(slot)];
      if (actor) {
        const [x = 0, y = 0, z = 0] = actor.position;
        const id = Number(kind);
        const view = sceneView(previous?.camera, tick - 1);
        stage.mark = {
          icon: id === 5 || id === 6 || (id >= 14 && id <= 16) ? id - 2 : id,
          point: { x, y, z },
          x: Number(dx),
          y: Number(dy),
          ...(view && { view }),
        };
      }
    }
    if (cue.command === 542) delete stage.mark;
    if (cue.command === 561 && stage.mark) {
      const { x, y } = stage.mark;
      stage.mark = { ...stage.mark, x: x + Number(cue.args[0]), y: y + Number(cue.args[1]) };
    }
    if (cue.command === 804) stage.fog = !!cue.args[0];
    if (cue.command === 809) {
      const mask = Number(cue.args[1] ?? 0);
      if (!mask || mask & 1) stage.wings = !!cue.args[0];
      if (mask & 2) stage.halo = !!cue.args[0];
    }
    // 548 selects a lighting record directly, including additional rows
    // beyond the four times of day. Index zero cancels that override.
    if (cue.command === 548 && cue.args[0]) stage.light = Number(cue.args[0]);
    if (cue.command === 588) stage.light = Number(cue.args[0]);
    if (cue.command === 589 || (cue.command === 548 && !cue.args[0])) delete stage.light;
    if ((cue.command >= 300 && cue.command < 400) || [531, 532, 552, 572, 580].includes(cue.command)) {
      const leader = stage.partySlots?.[0];
      const camera = cameraCue(
        stage.camera,
        cue,
        tick,
        leader === undefined ? undefined : cast?.[leader]?.position,
      );
      if (camera) stage.camera = camera;
      else delete stage.camera;
    }
    const sound = foldSound(stage.sound, cue, tick, emit);
    if (sound) stage.sound = sound;
  }
  // Rounding the previous view affects the first frames of a new joint
  // track. Keep just the outgoing clip on the active camera for cold joins.
  const mount = stage.camera?.bones;
  if (mount && mount === previous?.camera?.bones) {
    const actor = mount.origin
      ? Object.values(cast ?? {}).find((a) => a.object === mount.slot)
      : cast?.[mount.slot];
    if (actor?.clip?.start === tick) {
      const seed = Object.values(previous?.actors ?? {}).find((a) => a.object === actor.object)?.clip;
      if (seed) {
        const roll = previous?.camera?.roll;
        stage.camera = { ...stage.camera, bones: { ...mount, seed: roll ? { ...seed, roll } : seed } };
      }
    }
  }
  if (stage.camera?.zoom || stage.camera?.eye) {
    stage.camera = { ...stage.camera };
    advanceCamera(stage.camera, tick);
  }
  batches.set(stage, frame);
  return stage;
}

export function stageChange(
  stage: SceneStage | undefined,
  previous: SceneStage | undefined,
): StageChange | undefined {
  if (stage === previous) return;
  if (!stage) return null;
  const frame = batches.get(stage);
  if (frame && stage.tick === (previous?.tick ?? -1) + 1) return frame;
  // The room may have been reconstructed from a checkpoint for a repeated draw.
  if (previous?.tick === stage.tick && JSON.stringify(previous) === JSON.stringify(stage)) return;
  return stage;
}

export function applyStage(
  previous: SceneStage | undefined,
  change: StageChange | undefined,
  emit?: (effect: Effect) => void,
) {
  if (change === undefined) return previous;
  // A skip discards the script before its final stop/release commands.
  if (change === null || (!("cues" in change) && change.tick < (previous?.tick ?? 0))) {
    for (const handle of Object.keys(previous?.sound?.loops ?? {})) emit?.({ stop: Number(handle), fade: 0 });
    if (previous?.sound?.stream) emit?.({ endStream: true, fade: 0 });
    if (change === null) return;
  }
  if (!Number.isSafeInteger(change.tick) || change.tick < 0) throw Error("Invalid stage clock");
  if (!("cues" in change)) return change;
  if (change.tick !== (previous?.tick ?? -1) + 1 || !Array.isArray(change.cues))
    throw Error("Missing scene update");
  const initial = previous ?? (change.initial && { tick: -1, ...change.initial });
  return foldStage(initial, change.tick, change.cues, change.poses, emit);
}
