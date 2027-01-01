import type { SceneCue } from "./stage.ts";

// A 200 ms transition consumes seven 33 ms updates before the clip runs.
export const blendTicks = Math.ceil(200 / 33);
export type SceneClip = { name: string; start: number; once: boolean; restored?: boolean; blend?: true };
export type SceneActor = {
  kind: number;
  object: number;
  npc: number | null;
  resident?: number;
  sprite?: string | null;
  attached?: number | null;
  walk?: { start: number; rate: number };
  position: number[];
  rotation: number[];
  scale: number[];
  alpha: number;
  radius: number;
  idle?: number;
  clip?: SceneClip;
  from?: SceneClip;
  parent?: { slot: number; order: number; joint?: string };
  placed?: boolean;
  facing?: true;
  scaled?: boolean;
  hidden?: boolean;
  noShadow?: boolean;
  tint?: number;
};
export type SceneCast = Record<number, SceneActor>;
export type PoseChange = [slot: number, actor: Partial<SceneActor> | null];
export type SceneModel = { path?: string; archives?: string[]; source?: number };
export type SceneModels = Record<number, SceneModel>;

function object(index: number) {
  return index < 0 ? 159 - index : index;
}

// Movement is resolved by the script player, including the floor on stairs.
// The browser only needs channels that actually moved, and the moment a
// queued clip starts (which can be much later than its command).
export function actors(
  previous: SceneCast | undefined,
  changes: PoseChange[],
  cues: SceneCue[],
  tick: number,
) {
  const cast = { ...previous };
  for (const [slot, update] of changes) {
    if (!update) {
      delete cast[slot];
      continue;
    }
    const before = cast[slot];
    if (before) {
      const current = { ...before, ...update };
      if (update.sprite === null) delete current.sprite;
      if (update.attached === null) delete current.attached;
      if (update.clip) {
        delete current.from;
        if (update.clip.blend && before.clip) {
          if (before.from || before.clip.name === update.clip.name) {
            current.clip = { ...update.clip };
            delete current.clip.blend;
          } else current.from = before.clip;
        }
      }
      cast[slot] = current;
    } else {
      const { kind, object, npc, position, rotation, scale, radius, alpha } = update;
      if (
        kind === undefined ||
        object === undefined ||
        npc === undefined ||
        !position ||
        !rotation ||
        !scale ||
        radius === undefined ||
        alpha === undefined
      )
        throw Error("Incomplete actor");
      cast[slot] = { idle: tick, ...update, kind, object, npc, position, rotation, scale, radius, alpha };
    }
  }
  for (const { command, args } of cues) {
    const [id, value, joint] = args;
    // Event sprites share object zero with the leader. Their files belong
    // to the script slots, never to the numbered model archive.
    if (command === 566 && id === 3 && typeof joint === "number" && typeof value === "string") {
      const sprite = cast[joint];
      if (sprite?.kind === 3) cast[joint] = { ...sprite, sprite: value };
      continue;
    }
    // 552 names the model object directly. 572 addresses a script slot.
    const slot =
      command === 552
        ? Number(Object.keys(cast).find((key) => cast[Number(key)]?.object === object(Number(id))))
        : id;
    // Loading an extra package starts its first animation. Removing it
    // returns to regular playback. A new named clip can start on that tick.
    if (command === 229 || command === 230) {
      const index = object(Number(command === 229 ? value : slot));
      for (const [key, a] of Object.entries(cast)) {
        if (a.object !== index) continue;
        const next = { ...a, idle: tick };
        if (next.clip?.start !== tick) {
          if (command === 230)
            next.clip = {
              name: a.clip?.name ?? "stand",
              start: tick,
              once: a.clip?.once ?? false,
              restored: true,
            };
          else delete next.clip;
        }
        cast[Number(key)] = next;
      }
      continue;
    }
    if (typeof slot !== "number") continue;
    const old = cast[slot];
    if (!old) continue;
    switch (command) {
      case 206:
      case 207:
      case 217:
      case 232:
        cast[slot] = { ...old, placed: true };
        break;
      case 208:
      case 209:
      case 221:
        cast[slot] = { ...old, facing: true };
        break;
      case 211:
        cast[slot] = { ...old, scaled: true };
        break;
      case 238:
        cast[slot] = { ...old, tint: Number(value) | (Number(joint) << 5) | (Number(args[3]) << 10) };
        break;
      // A tracking rig stays invisible after the camera is released.
      case 552:
      case 572:
        cast[slot] = { ...old, hidden: true };
        break;
      case 545:
        cast[slot] = { ...old, walk: { start: tick, rate: Number(value) } };
        break;
      case 546: {
        const stopped = { ...old };
        delete stopped.walk;
        cast[slot] = stopped;
        break;
      }
      case 570:
        cast[slot] = { ...old, hidden: !value };
        break;
      case 571:
        cast[slot] = { ...old, noShadow: !value };
        break;
      case 235:
        if (!old.parent && typeof value === "number") {
          const order = Math.max(0, ...Object.values(cast).map((a) => a.parent?.order ?? 0)) + 1;
          cast[slot] = {
            ...old,
            parent: { slot: value, order, ...(typeof joint === "string" && { joint }) },
          };
        }
        break;
      case 236:
        // Detaching a child unlinks only that child. On a parent the
        // same command unlinks every attached model.
        for (const [key, a] of Object.entries(cast)) {
          if (old.parent ? Number(key) !== slot : a.parent?.slot !== slot) continue;
          const next = { ...a };
          delete next.parent;
          cast[Number(key)] = next;
        }
        break;
    }
  }
  // Retain one frozen source only while a draw can still use it.
  for (const [key, a] of Object.entries(cast)) {
    if (!a.from || (a.clip?.blend && tick - a.clip.start < blendTicks - 1)) continue;
    const current = { ...a };
    delete current.from;
    cast[Number(key)] = current;
  }
  if (Object.keys(cast).length) return cast;
}

export function models(previous: SceneModels | undefined, cast: SceneCast | undefined, cues: SceneCue[]) {
  const models = { ...previous };
  for (const { command, args } of cues) {
    const [a, b] = args;
    switch (command) {
      case 200:
      case 233:
        if (typeof a === "string" && typeof b === "number") models[object(b)] = { path: a };
        break;
      case 566: {
        const member = cast?.[Number(args[2])];
        if ((a === 2 || a === 6) && member && typeof b === "string") models[member.object] = { path: b };
        break;
      }
      case 212:
        delete models[object(Number(a))];
        break;
      case 228: {
        const source = models[object(Number(a))];
        if (source) models[object(Number(b))] = { ...source, source: source.source ?? object(Number(a)) };
        break;
      }
      case 229:
      case 567: {
        const index = command === 567 ? cast?.[Number(b)]?.object : object(Number(b));
        if (index === undefined || typeof a !== "string") break;
        // A shallow clone shares the source packages, but runs its own clock.
        const bind = (id: number) => {
          const model = models[id],
            archives = model?.archives ?? [];
          if (!archives.includes(a)) models[id] = { ...model, archives: [...archives, a] };
        };
        bind(index);
        for (const [key, model] of Object.entries(models)) if (model.source === index) bind(Number(key));
        break;
      }
      case 230: {
        const index = object(Number(a)),
          model = models[index];
        if (model?.path) {
          models[index] = { ...model };
          delete models[index].archives;
        } else delete models[index];
        break;
      }
    }
  }
  if (Object.keys(models).length) return models;
}

type Prop = {
  visible?: boolean;
  position?: { x: number; y: number; z: number };
  door?: { start: number; mode: "swing" | "fade" | "open" | "close" };
};
export type SceneProps = Record<string, Prop>;
export function props(previous: SceneProps | undefined, cues: SceneCue[], tick: number) {
  let entries: SceneProps | undefined;
  for (const { command, args } of cues) {
    if (![540, 563, 574, 575, 584, 585, 586].includes(command)) continue;
    entries ??= { ...previous };
    const key = `${args[0]}/${args[1]}`;
    const fixed = (i: number) => Math.trunc(Number(args[i]) * 4096);
    const prop = { ...entries[key] };
    if (command === 574) prop.visible = !!args[2];
    else if (command === 575) prop.position = { x: fixed(2), y: fixed(3), z: fixed(4) };
    else if (command === 585) prop.visible = false;
    else if (command === 563) {
      prop.visible = true;
      prop.door = { start: tick, mode: "close" };
    } else if (!prop.door || prop.door.mode === "close") {
      prop.door = { start: tick, mode: command === 540 ? "fade" : command === 586 ? "open" : "swing" };
    }
    entries[key] = prop;
  }
  return entries ?? previous;
}
