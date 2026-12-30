import { updatesAt } from "./clock.ts";
import type { Effect } from "./score.ts";
// A stage keeps only the last state of each sound handle. Script ticks are
// pairs of sound ticks. Unhandled one-shots are never replayed on attachment.
export type Envelope = { tick: number; duration: number; start: number; target: number; stop?: true };
type Loop = { group: number; id: number; tick: number; fade?: Envelope };
export type SceneSound = {
  song?: { id?: number; tick: number; prepared?: true };
  pausedAt?: number;
  pausedUpdates?: number;
  resumedAt?: number;
  fade?: Envelope;
  jingle?: { id: number; tick: number; queued: boolean };
  stream?: { id: number; tick: number };
  extra?: number;
  ambient?: number;
  loops?: Record<number, Loop>;
};

function level(fade: Envelope | undefined, tick: number) {
  if (!fade) return 127;
  if (tick >= fade.tick + fade.duration) return fade.target;
  return fade.start + Math.trunc(((tick - fade.tick) * (fade.target - fade.start)) / fade.duration);
}

export function foldSound(
  previous: SceneSound | undefined,
  cue: { command: number; args: readonly (number | string)[] },
  tick: number,
  emit?: (e: Effect) => void,
): SceneSound | undefined {
  const { command, args } = cue;
  if (command < 710 || command > 738) return previous;
  const [a = 0, b = 0] = args;
  if (typeof a !== "number" || typeof b !== "number") return previous;
  const next = { ...previous };
  switch (command) {
    case 710:
      next.stream = { id: a, tick };
      emit?.({ stream: a, elapsed: 0 });
      break;
    case 711:
      delete next.stream;
      emit?.({ endStream: true, fade: a });
      break;
    case 713:
    case 714:
    case 736:
      next.song =
        command === 713
          ? { id: args.length === 2 ? b : a, tick, prepared: true }
          : command === 714 && next.song?.id !== undefined
            ? { id: next.song.id, tick }
            : { tick };
      delete next.fade;
      delete next.jingle;
      delete next.pausedAt;
      delete next.pausedUpdates;
      delete next.resumedAt;
      break;
    case 715:
      emit?.({ volume: a, fade: b });
      next.fade = { tick, duration: b, start: level(next.fade, tick), target: a };
      break;
    case 720:
    case 737:
      next.jingle = { id: a, tick, queued: command === 720 };
      if (command === 737) delete next.song;
      break;
    case 721:
      emit?.({ stop: -1, fade: a });
      next.fade = { tick, duration: a, start: level(next.fade, tick), target: 0, stop: true };
      break;
    case 735:
      if (!a) next.pausedAt ??= tick;
      else if (next.pausedAt !== undefined) {
        next.resumedAt = tick;
        // The scene clock starts one script update before cue zero.
        next.pausedUpdates =
          (next.pausedUpdates ?? 0) + updatesAt(2 * (tick + 1)) - updatesAt(2 * (next.pausedAt + 1));
        delete next.pausedAt;
      }
      emit?.({ paused: !a });
      break;
    case 738:
      next.song = { id: 0, tick };
      delete next.jingle;
      break;
    case 726:
    case 727:
    case 730:
    case 731: {
      const key = command < 730 ? "extra" : "ambient";
      if (next[key] !== undefined) emit?.({ release: next[key] });
      if (next.loops && next[key] !== undefined) {
        next.loops = { ...next.loops };
        for (const [handle, loop] of Object.entries(next.loops))
          if (loop.group === next[key]) delete next.loops[Number(handle)];
      }
      if (command === 726 || command === 730) next[key] = command === 726 && args.length === 2 ? b : a;
      else delete next[key];
      break;
    }
    case 712:
    case 728:
    case 732: {
      const group = command === 732 ? next.ambient : command === 712 && args.length === 1 ? 100 : next.extra;
      if (group !== undefined) emit?.({ group, id: a, ...(args.length > 1 && { handle: b }) });
      if (args.length < 2 || group === undefined || b < 0 || b >= 16) return previous;
      next.loops = { ...next.loops, [b]: { id: a, group, tick } };
      break;
    }
    case 723:
    case 729:
    case 733: {
      emit?.({ stop: a, fade: b });
      const loop = next.loops?.[a];
      if (!loop) return previous;
      next.loops = { ...next.loops };
      if (!b) delete next.loops[a];
      else next.loops[a] = { ...loop, fade: { tick, duration: b, start: 127, target: 0, stop: true } };
      break;
    }
    default:
      return previous;
  }
  return next;
}
