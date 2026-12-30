import { type Effect, foldSound, type SceneSound } from "@dqix/sound/score";

// Resolved values only. Script addresses, flags and stack frames stay in the room.
export type SceneCue = {
  command: number;
  participants: { slot: number; object: number; kind: number; npc: number | null }[];
  args: (number | string)[];
};

export type SceneStage = {
  /** Script updates are 30 Hz, starting with the loading entry at tick zero. */
  tick: number;
  sound?: SceneSound;
};

export type StageChange = SceneStage | { tick: number; cues: SceneCue[] } | null;

// Only this update can travel as a delta. Neither JSON saves nor structured
// copies retain a link to earlier updates. A reloaded stage is self-contained.
const batches = new WeakMap<SceneStage, SceneCue[]>();

export function foldStage(
  previous: SceneStage | undefined,
  tick: number,
  cues: SceneCue[],
  emit?: (effect: Effect) => void,
): SceneStage {
  const stage: SceneStage = { ...previous, tick };
  for (const cue of cues) {
    const sound = foldSound(stage.sound, cue, tick, emit);
    if (sound) stage.sound = sound;
  }
  batches.set(stage, cues);
  return stage;
}

export function stageChange(
  stage: SceneStage | undefined,
  previous: SceneStage | undefined,
): StageChange | undefined {
  if (stage === previous) return;
  if (!stage) return null;
  const cues = batches.get(stage);
  if (cues && stage.tick === (previous?.tick ?? -1) + 1) return { tick: stage.tick, cues };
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
  return foldStage(previous, change.tick, change.cues, emit);
}
