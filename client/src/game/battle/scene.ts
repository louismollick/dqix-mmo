import { backwards } from "@dqix/rom/backwards";
import { lunge, strikeClock } from "@dqix/rom/battle-motion";
import { cellPosition } from "@dqix/rom/battle-placement";
import { type Rom, view } from "@dqix/rom/rom";
import type { BattleFact, BattleHit } from "@dqix/wire/battle-events";
import { MODEL_CONFIG } from "@dqix/wire/commands";
import { MODEL } from "@dqix/wire/model";
import type { ModelDraw } from "@dqix/wire/model/drawing";
import type { DisplayGhost } from "@dqix/wire/stream";
import { BattleAssets, faded, type Kit, untextured } from "./assets.ts";
import { actorShot, partyCast, shotDelay, timeline } from "./bact.ts";
import {
  dimensions,
  formation,
  lineupCamera,
  partyCamera,
  partyLineup,
  perspective,
  quantize,
  resultsCamera,
  type View,
} from "./lineup.ts";
import { enemyIdle, inverse, Opening, partyEntrance, partyIdle, shadowPoint } from "./opening.ts";
import {
  animationTime,
  applyHit,
  type BattlePlayback,
  brightness,
  type Fighter,
  wingTime,
} from "./player.ts";
import { castScale, enemySpell, groupSkill, missedBlow, monsterShotDelay } from "./spell.ts";
import { dim, type Lighting, screenPoint, sky, visibleModel } from "./stage.ts";
import { clipDuration, effectTime, strike, strikePose, walkPose } from "./strike.ts";
import { trackingCamera } from "./tracking.ts";
import { battleWalk } from "./walk.ts";

type Point = { x: number; z: number };
type Pose = Point & {
  y?: number;
  angle: number;
  scale: number | { width: number; height: number };
  animation: string;
  age: number;
  time?: number;
  alpha?: number;
  flash?: boolean;
  hideWeapon?: boolean;
  firstVisible?: boolean;
  wings?: number | undefined;
};
export type Piece = {
  drawing: DisplayGhost;
  actor?: Fighter;
  head?: { x: number; y: number };
};

const fixed = (n: number) => Math.round(n * 4096);
// The party loader multiplies in single precision before truncating to
// the model's 12-bit fixed-point scale. Its coffin inherits the same size.
const partyScale = (value: number) => Math.trunc(Math.fround(Math.fround(0.065) * value));
const origin = { x: 0, z: 0 };
const position = (actor?: Fighter) => (actor ? { x: actor.x / 4096, z: actor.z / 4096 } : origin);
const interpolate = (a: Point, b: Point, t: number) => ({
  x: a.x + (b.x - a.x) * t,
  z: a.z + (b.z - a.z) * t,
});

function camera(focus: Point, distance: number, yaw: number, tilt: number, shake: number, height: number) {
  const c = Math.cos(yaw),
    s = Math.sin(yaw),
    u = Math.cos(tilt),
    v = Math.sin(tilt);
  const x = focus.x * c - focus.z * s,
    z = focus.x * s + focus.z * c;
  // Perspective and the inverse of the orbit around the subject.
  return [
    ...perspective(15),
    ...[
      c,
      -s * v,
      s * u,
      0,
      u,
      v,
      -s,
      -c * v,
      c * u,
      -x + shake,
      z * v - height * u,
      -distance - z * u - height * v,
    ].map(fixed),
  ];
}

function draw(
  kit: Kit,
  camera: number[],
  pose: Pose,
  light: Lighting,
  pass: "particle" | "actor" | "effect" | "trail" | "shadow" | "status" | { first: boolean },
): DisplayGhost {
  const stage = typeof pass === "object" ? pass : undefined;
  const { body, clips } = kit;
  const { x, z, angle, scale, age, animation } = pose;
  const width = typeof scale === "number" ? fixed(scale) : partyScale(scale.width);
  const height = typeof scale === "number" ? fixed(scale) : partyScale(scale.height);
  const clip = clips.get(animation) ?? clips.get("stand") ?? clips.values().next().value;
  const frames = clip ? view(clip.bytes).getUint16(4, true) : 0;
  const elapsed = stage ? age / 4096 : Math.max(0, age) * (clip?.speed ?? 0.25);
  const time =
    pose.time ??
    (frames ? fixed(animation === "death" ? Math.min(elapsed, frames - 1) : elapsed % frames) : 0);
  const c = fixed(Math.cos(angle)),
    s = fixed(Math.sin(angle));
  // Status objects also rotate half a turn around Z.
  const sign = pass === "status" ? -1 : 1;
  const words = [
    MODEL_CONFIG,
    ...camera,
    ...light.lights,
    0xbfff0000,
    0xc19,
    sign * c,
    0,
    -sign * s,
    0,
    sign * 4096,
    0,
    s,
    0,
    c,
    fixed(x),
    pose.y ?? 0,
    fixed(z),
    0x31b,
    width,
    height,
    width,
  ];
  const models = new Map<number, ModelDraw>();
  function submit(bytes: Uint8Array, animated: boolean, flags: number) {
    const at = words.length;
    words.push(MODEL);
    const flash =
      pose.flash &&
      "parts" in body &&
      bytes !== body.parts.weapon &&
      bytes !== body.parts.shield &&
      bytes !== kit.ornaments?.halo &&
      bytes !== kit.ornaments?.wings;
    const resources = new Map<number, Uint8Array>([
      [
        1,
        flash
          ? untextured(bytes)
          : pose.alpha === undefined
            ? bytes
            : faded(bytes, pose.alpha, pass === "particle"),
      ],
    ]);
    const wing = kit.ornaments?.wings === bytes ? kit.ornaments.motion : undefined;
    const joints = wing ?? (animated ? clip : undefined);
    if (joints) resources.set(2, joints.bytes);
    const layers =
      "parts" in body
        ? []
        : body.layers.flatMap((layer, i) => {
            if (animation && layer.key !== animation) return [];
            const handle = 4 + i;
            resources.set(handle, layer.bytes);
            if (layer.pattern) resources.set(3, body.tex);
            return [
              {
                handle,
                time: (stage ? age : (pose.time ?? fixed(age * 0.5))) % (Math.max(1, layer.frames) * 4096),
                texture: layer.pattern ? 3 : 0,
                weight: 4096,
                tracks: layer.tracks,
              },
            ];
          });
    models.set(at, {
      resources,
      record: {
        model: 1,
        flags,
        single: pass === "shadow" || pass === "trail" ? { material: 0, mesh: 0 } : undefined,
        hook: stage ? 8 : kit.offsetBillboard ? 7 : 0,
        refresh: true,
        upright: [0, 4096, 0],
        joints: {
          model: 1,
          clips: joints
            ? [
                {
                  handle: 2,
                  time: wing ? (pose.wings ?? 0) % ((view(wing.bytes).getUint16(4, true) - 1) * 4096) : time,
                  weight: 4096,
                  texture: 0,
                  tracks: Uint16Array.from({ length: joints.bytes[6] ?? 0 }, (_, i) => 256 + i),
                },
              ]
            : [],
        },
        materials: {
          model: 1,
          diffuse: light.diffuse,
          specular: 0x4210c210,
          polygon: 0x1f008f,
          clips: layers,
        },
        end: at + 1,
      },
    });
  }
  if ("parts" in body) {
    const { parts, slots } = body;
    const root = words.slice();
    words.push(0x113, 0);
    submit(parts.torso, true, 1);
    const attach = (name: string) => {
      const slot = slots.get(name);
      if (slot === undefined) return false;
      words.push(0x114, slot);
      return true;
    };
    const xScale = Math.round(4096 ** 2 / body.width),
      yScale = Math.round(4096 ** 2 / body.height);
    attach("waist");
    if (attach("head")) {
      const half = body.height - ((body.height - 4096) >> 1);
      const x = Math.round((xScale * half) / 4096);
      words.push(0x31b, x, Math.round((yScale * half) / 4096), x);
      for (const part of [parts.face, parts.hair, parts.helmet]) if (part) submit(part, false, 1);
    }
    if (attach("arm1L") && parts.shield) submit(parts.shield, false, 1);
    if (kit.ornaments && attach("head")) submit(kit.ornaments.halo, false, 0);
    if (!pose.hideWeapon && parts.weapon && attach("arm1R")) {
      words.push(0x31c, -0x2666, -0x666, 0, 0x31b, xScale, yScale, xScale);
      submit(parts.weapon, false, 1);
    }
    if (kit.ornaments && attach("chest")) submit(kit.ornaments.wings, false, 0);
    if (parts.legs) {
      words.push(...root);
      // On the first visible frame after a revival the leg model still
      // uses its own bind pose. It shares the torso's joints next update.
      submit(parts.legs, !pose.firstVisible, pose.firstVisible ? 1 : 0);
    }
  } else {
    // The map and combatants save different root matrices for their joints.
    if (stage || pass === "actor" || pass === "status" || pass === "trail") words.push(0x113, stage ? 1 : 0);
    if (pass === "particle") {
      // A billboard cancels the view rotation, including camera roll.
      words.splice(39, 9, ...inverse(camera.slice(16) as View).slice(0, 9));
      words[54] = 4096;
    }
    submit(body.model, pass !== "particle", stage?.first ? 1 : 0);
  }
  words.push(0x150, 1);
  return { drawing: Uint32Array.from(words), textures: body.textures, models };
}

/** All scene geometry, animation tracks and camera transforms are local. */
export class BattleScene {
  readonly #assets;
  readonly #sizes;
  readonly #opening;
  readonly #party;
  readonly #tracking;
  readonly #walk;
  readonly #delays;
  #stage?: ReturnType<BattleAssets["stage"]>;
  get lighting() {
    return this.#stage?.light;
  }
  flash = 0;
  #map = "";
  constructor(rom: Rom) {
    this.#assets = new BattleAssets(rom);
    this.#sizes = dimensions(rom);
    this.#opening = new Opening(this.#assets);
    this.#party = partyLineup(rom);
    this.#tracking = trackingCamera(rom);
    this.#walk = battleWalk(rom);
    this.#delays = view(
      backwards(rom.read(rom.u32(0x20), rom.u32(0x2c)), 0x20e7b54 - rom.u32(0x28)).subarray(0, 12),
    );
  }

  // Sample the outgoing orbit once at the action boundary. This works
  // even when an entire recap is received before the first draw.
  carryShot(state: BattlePlayback, queue: BattleFact[]) {
    const { motion, previous } = state;
    if (!motion?.shot || motion.entry !== 1 || previous?.motion?.entry !== 1 || !previous.motion.shot) return;
    const source = state.actors.find((a) => a.id === previous.action?.actors[0]);
    const target = state.actors.find(
      (a) => a.id === (previous.impact?.target ?? previous.action?.targets[0]),
    );
    if (!source || !target) return;
    const kit = this.#assets.actor(source.rig);
    const prior = strike(
      { ...state, ...previous },
      motion.tick,
      source,
      target,
      kit,
      this.#assets.action(kit, previous.motion.entry),
      this.#sizes,
      this.#tracking,
      this.#walk,
      this.#delays,
      (a) => this.#assets.actor(a.rig),
    );
    if (!prior || !state.clock) return;
    motion.shot.start = prior.snapshot();
    // A committed round already contains the later actors' public targets.
    // They turn to face them while waiting for their own action.
    const aims: Record<number, number> = {};
    for (const fact of queue) {
      if (fact.kind === "roundEnd") break;
      if (fact.kind === "act" && fact.targets[0] !== undefined)
        for (const actor of fact.actors) aims[actor] ??= fact.targets[0];
    }
    motion.shot.aims = aims;
    const point = prior.positions.get(source.id);
    if (point && motion.cells?.some((c) => c.id === source.id && c.path)) {
      const stand = strikePose(kit, prior.animation, prior.age + 1, state.clock.step)?.time ?? 0;
      motion.shot.returning = { id: source.id, point, stand };
    }
  }

  windup(state: BattlePlayback) {
    const { motion, action } = state;
    if (!motion?.lead || motion.entry !== 1 || !action) return [];
    const source = state.actors.find((a) => a.id === action.actors[0]),
      target = state.actors.find((a) => a.id === action.targets[0]);
    const from = motion.cells?.find((c) => c.id === source?.id),
      to = motion.cells?.find((c) => c.id === target?.id);
    if (!source || !target || !from || !to) return [];
    const kit = this.#assets.actor(source.rig);
    const radius = (a: Fighter) => (this.#sizes.get(a.monster)?.width ?? 4096) >> 1;
    const { script } = lunge(
      cellPosition(from.destination ?? from.reserved ?? from.cell),
      cellPosition(to.cell),
      radius(source) + radius(target),
      this.#assets.action(kit, motion.entry),
      source.doubleStrike,
    );
    const clip = script.animation && kit.clips.get(script.animation);
    if (!clip) return [];
    const clock = strikeClock(
      script,
      view(clip.bytes).getUint16(4, true) - 1,
      clip.speed,
      state.clock?.step ?? 33,
    );
    const opening = motion.tick + motion.lead;
    return [
      { tick: opening - 2, effect: { id: source.slot < 4 ? 7 : 8 } },
      ...(clock?.sounds ?? []).map(({ after, group, id }) => ({
        tick: opening + 2 * after,
        effect: { extra: { group, id } },
      })),
    ];
  }

  defeatDelay(state: BattlePlayback, hit: BattleHit) {
    if (hit.alive !== false) return;
    const target = state.actors.find((a) => a.id === hit.target);
    if (!target || target.remainsOnDefeat || !target.alive) return;
    const duration = clipDuration(this.#assets.actor(target.rig), "death", state.clock?.step ?? 33);
    if (duration !== undefined) return 2 * (duration + 1);
  }

  impact(state: BattlePlayback, hit: BattleHit) {
    const party = state.actors.find((a) => a.id === hit.target)?.slot;
    if (party === undefined) return;
    if (hit.amount < 0) return { id: 101 };
    if (hit.source === hit.target) return;
    let id: number;
    if (hit.flags & 64) id = 57;
    else if (hit.flags & (16 | 32) && !(hit.flags & (1 << 13))) id = party < 4 ? 54 : 55;
    else if (hit.amount > 0) id = party < 4 ? 31 : 30;
    else return;
    const source = state.actors.find((a) => a.id === hit.source);
    if (!source || state.action?.action !== 1) return { id };
    // A normal strike can layer a weapon or creature sound over the
    // target's response. Follow the same double-strike branch as the pose.
    const action = this.#assets.action(this.#assets.actor(source.rig), 1);
    const jump = source.doubleStrike && action.find((c) => c.op === 9 && c.args[1] === 23);
    const start = jump ? action.findIndex((c) => c.op === 10 && c.args[0] === jump.args[0]) + 1 : 0;
    let group: number | undefined, extra: number | undefined;
    for (const { op, args } of action.slice(start)) {
      if (op === 69) {
        if (group !== undefined) break;
        group = Number(args[1]);
      }
      if (op === 70) extra = Number(args[0]);
      if (op === 71) {
        extra = Number(args[0]);
        break;
      }
      if (op === 61 && source.slot < 4) break;
    }
    return group !== undefined && extra !== undefined ? { id, extra: { group, id: extra } } : { id };
  }

  #recovery(actor: Fighter, step: number) {
    const strike = actor.stance?.strike;
    if (!strike || !step) return;
    const { origin, monster, cell, entry } = strike;
    const size = this.#sizes.get(monster);
    if (!size) return;
    const kit = this.#assets.actor(actor.rig);
    const path = this.#walk(origin, step, 0x3244);
    const from = origin.destination ?? origin.reserved;
    const { goal, script } = lunge(
      cellPosition(from ?? origin.cell),
      cellPosition(cell),
      0x800 + (size.width >> 1),
      this.#assets.action(kit, entry),
      actor.doubleStrike,
    );
    const delay = script.delay + (path?.length ? path.length - 5 : 0);
    return { goal, animation: script.animation, delay };
  }

  // Only the two signs are random. Repeated renders of a tick agree.
  shake(seed: number, tick: number) {
    return (Math.imul(seed ^ Math.ceil(tick / 2), 0x41c64e6d) >>> 16) & 3;
  }

  frame(state: BattlePlayback, tick: number): Piece[] {
    this.flash = 0;
    // The second hit is already final in the rules, while the screen
    // still carries the first reaction and any marker over the target.
    if (state.heldHit?.tick === tick) {
      const { impact, confusedSince } = state.heldHit;
      const actors = state.actors.map((actor) => {
        if (actor.id !== impact.target) return actor;
        const held = { ...actor };
        applyHit(held, impact);
        if (confusedSince !== undefined) held.confusedSince = confusedSince;
        return held;
      });
      return this.#sample({ ...state, actors, impact }, tick);
    }
    return this.#sample(state, tick);
  }

  // For a particle's birth position, evaluate just its actor, without
  // rebuilding the map, the other fighters, or any of their effects.
  #sample(state: BattlePlayback, tick: number, only?: Fighter): Piece[] {
    const map = state.map + state.period;
    if (!this.#stage || this.#map !== map) {
      this.#stage = this.#assets.stage(state.map, state.period);
      this.#map = map;
    }
    if (state.reveal === undefined || tick <= state.reveal.tick) return [];
    const { actors, action, motion, impact, seed } = state;
    const find = (id?: number) => actors.find((actor) => actor.id === id);
    const source = find(action?.actors[0]);
    const target = find(impact?.target ?? action?.targets[0]);
    const age = tick - (motion?.tick ?? action?.tick ?? tick);
    const since = impact ? tick - impact.tick : Infinity;
    const victory = state.awards[0];
    const active = since < 46;
    const running = source && motion && !victory && age < 210 && (!impact || active);
    const program =
      source && motion && !motion.simple && (!state.lineup || tick <= state.lineup.tick)
        ? this.#assets.action(this.#assets.actor(source.rig), motion.entry)
        : [];
    // A turn's first action can load a separate entry before staging the
    // camera. Its first rendered update reaches the screen one tick later.
    const updates = Math.ceil(age / 2) - shotDelay(program);
    const previous = state.previous;
    const earlier = find(previous?.action?.actors[0]);
    const priorProgram =
      earlier && previous?.motion && !previous.motion.simple
        ? this.#assets.action(this.#assets.actor(earlier.rig), previous.motion.entry)
        : [];
    const onGrid = !!motion?.afterStrike || priorProgram.some((c) => c.op === 79);
    const delay =
      source && source.slot >= 192 && target && (target.slot < 4 || target === source)
        ? monsterShotDelay(program, source === target)
        : undefined;
    const single =
      delay !== undefined && source && target
        ? enemySpell(
            state,
            tick,
            source,
            target,
            this.#assets,
            delay,
            onGrid,
            program,
            this.#sizes,
            this.shake(seed, tick),
          )
        : undefined;
    if (
      state.previous &&
      action &&
      !state.lineup &&
      (tick <= action.tick ||
        !motion ||
        (motion.shot && tick <= motion.tick) ||
        (delay !== undefined && age <= delay * 2) ||
        (updates <= 0 && !motion.shot && !state.staging))
    ) {
      // The outgoing camera continues until the incoming script is ready.
      const { previous, action: _action, staging, motion: _motion, impact: _impact, ...rest } = state;
      return this.#sample({ ...rest, ...previous }, tick, only);
    }
    const holding = state.staging && !victory && (!motion || updates <= 0);
    const lineup = holding
      ? state.staging
      : state.lineup && tick > state.lineup.tick
        ? state.lineup
        : undefined;
    const step = state.clock?.step ?? 0;
    const group =
      source && source.slot >= 192 && !lineup && !victory
        ? groupSkill(state, source, this.#assets, program, updates, tick, this.shake(seed, tick))
        : undefined;
    const spreadParty = group?.party;
    const spell = group?.caster ?? single;
    const framed =
      (state.staging || (source === target && !lineup)) &&
      source &&
      source.slot < 4 &&
      !holding &&
      !victory &&
      step > 0 &&
      action?.actors.length === 1;
    const cast =
      framed && target && target.slot < 4 && motion && source
        ? partyCast(
            program,
            (name) => clipDuration(this.#assets.actor(source.rig), name, step),
            step,
            updates,
            impact ? Math.floor((since - 1) / 2) : undefined,
            age % 2 === 0,
          )
        : undefined;
    if (!only) this.flash = cast?.fade ?? 0;
    const solo = cast ?? (framed ? actorShot(program, step, updates) : undefined);
    const subject = spell?.actor ?? (cast?.onTarget ? target : source);
    const party = solo ? actors.filter((a) => a.slot < 4) : [];
    const field = cast?.recovery && motion?.cells?.find((c) => c.id === subject?.id);
    const centred =
      field &&
      previous?.impact?.target === field.id &&
      priorProgram.some((c) => c.op === 41 && c.args[1] === 255);
    const landing =
      field && subject && field.reserved !== undefined ? this.#recovery(subject, step)?.goal : undefined;
    const anchor =
      spell?.anchor ??
      (field && subject && (onGrid || centred || subject.heading !== undefined)
        ? centred
          ? { x: 0, y: 0xcc, z: 0, angle: 0 }
          : { ...(landing ?? cellPosition(field.cell)), angle: quantize(subject.heading ?? 0x3244) }
        : solo && subject
          ? this.#party(party.length, party.indexOf(subject))
          : undefined);
    const attack =
      !lineup &&
      (!victory || state.results) &&
      source &&
      target &&
      motion?.shot &&
      ((source.slot < 4 && target.slot >= 192) || (source.slot >= 192 && target.slot < 4))
        ? strike(
            state,
            tick,
            source,
            target,
            this.#assets.actor(source.rig),
            program,
            this.#sizes,
            this.#tracking,
            this.#walk,
            this.#delays,
            (a) => this.#assets.actor(a.rig),
          )
        : undefined;
    const cues =
      running && !spreadParty && !lineup && !solo && !attack && !spell
        ? timeline(program, impact ? impact.tick - motion.tick : undefined).filter((c) => c.at <= age)
        : [];
    const shot = cues.findLast((c) => c.camera !== undefined)?.camera;
    const gesture = cues.findLast((c) => c.motion);
    const melee = motion?.entry === 1;
    const rush = melee && running ? Math.min(1, age / 22, Math.max(0, 1 - (since - 12) / 28)) : 0;
    const toward = interpolate(position(source), position(target), rush * 0.78);
    const enemies = actors.filter((a) => a.slot >= 192 && (a.alive ?? a.hp));
    const spread = Math.max(0, ...enemies.map((a) => Math.abs(a.x / 4096)));
    const opening = !action && !victory;
    const oversized = enemies.some((enemy) => {
      const { body } = this.#assets.actor(enemy.rig);
      return "model" in body && view(body.model).getUint32(28, true) >= 8 * 4096;
    });
    const close = active && !melee && source !== target;
    const focus = opening
      ? { x: 0, z: -4.5 }
      : running
        ? interpolate(toward, position(target), close ? 1 : shot === 11 ? 0.75 : 0.4)
        : { x: 0, z: victory ? 4.5 : -1 };
    const yaw = running
      ? (seed & 1 ? 1 : -1) * (0.55 + (seed / 4294967296) * 0.65) + (source.slot >= 192 ? Math.PI : 0)
      : victory
        ? Math.PI
        : 0;
    const shake = since < 9 && impact?.amount ? Math.sin(since * 3) * 0.065 : 0;
    const partyWidth = Math.max(0, ...actors.filter((a) => a.slot < 4).map((a) => Math.abs(a.x / 4096)));
    const distance = opening
      ? Math.max(6.5, 4.2 + spread * 1.9)
      : running
        ? close
          ? 7
          : melee
            ? 8
            : 11
        : victory
          ? Math.max(9, partyWidth * 2.4)
          : 17;
    const formationNow = lineup ? formation(state, this.#sizes, lineup.enemies) : undefined;
    const command =
      lineup && formationNow
        ? lineupCamera(formationNow, lineup, Math.ceil((tick - lineup.tick) / 2))
        : undefined;
    const intro =
      !lineup && state.orbit && state.idle
        ? this.#opening.sample(state.orbit, state.idle.rates, tick, state)
        : undefined;
    const member = find(state.results?.facing);
    const results = resultsCamera(state, tick, member ? (attack?.heading(member) ?? 0x3244) : 0);
    const cameraWords =
      results?.camera ??
      command?.camera ??
      group?.camera ??
      spell?.camera ??
      attack?.camera ??
      intro?.camera ??
      (solo && anchor
        ? partyCamera(anchor, solo.drop, solo.scale, solo.updates, state.staging && !cast?.onTarget ? 22 : 15)
        : undefined) ??
      camera(
        focus,
        oversized && !victory ? distance + 7 : distance,
        yaw,
        opening ? 0.03 : running ? 0.14 : 0.24,
        shake,
        oversized && !victory ? 2.45 : opening ? 1.02 : 1.15,
      );
    const scale = brightness(state, tick);
    const light = dim(this.#stage.light, scale);
    if (
      cast?.hidden ||
      // The stage disappears one refresh before the fade reaches black.
      (state.skills && tick - state.skills.start === 15) ||
      (state.accolades && tick - state.accolades.tick === 17) ||
      (state.end?.outcome === "victory" && Math.floor((tick - state.end.tick - 1) / 2) * step >= 250)
    )
      return light.sky ? [{ drawing: sky(light, cameraWords, scale) }] : [];
    const pieces: Piece[] = only
      ? []
      : this.#stage.pieces
          .filter((kit) => visibleModel(kit.body.model, cameraWords))
          .map((kit) => ({
            drawing: draw(
              kit,
              cameraWords,
              { ...origin, angle: 0, scale: 1, animation: "", age: animationTime(state, tick) },
              light,
              { first: state.clock?.elapsed === 0 && tick <= state.clock.tick + 2 },
            ),
          }));
    const markers: Piece[] = [];
    const bursts: Piece[] = [];
    const body = subject && this.#assets.actor(subject.rig).body;
    const effectScale = body && "parts" in body ? body : 0x10a / 4096;
    const effect = (
      key: string | number,
      age: number,
      anchor: Point & { y: number },
      angle: number,
      range?: string,
      scale = effectScale,
      draws = pieces,
    ) => {
      if (age < 0) return;
      const kit = this.#assets.effect(key);
      if (!kit) return;
      const time = effectTime(kit, age, step, range);
      if (time === undefined) return;
      const { x, y, z } = anchor;
      draws.push({
        drawing: draw(
          kit,
          cameraWords,
          { x: x / 4096, y, z: z / 4096, angle, animation: "", age, scale, time },
          light,
          typeof key === "number" ? "actor" : "effect",
        ),
      });
    };
    const charge = (
      key: string,
      age: number,
      anchor: Point & { y: number },
      angle: number,
      first: number,
      scale = effectScale,
    ) => {
      if (age < 0) return;
      const range = Array.from(this.#assets.effect(key)?.clips ?? []).find(
        ([, clip]) => clip.start === first,
      )?.[0];
      effect(key, age, anchor, angle, range, scale);
    };
    // Direction markers blend over earlier shadows. A monster slash
    // goes behind the party, while a party slash goes over its own shadow.
    const subjects = attack
      ? [...actors.filter((a) => a.slot >= 192), ...actors.filter((a) => a.slot < 192)]
      : actors;
    const firstParty = attack && actors.find((a) => a.slot < 4);
    for (const actor of subjects) {
      if (only && only !== actor) continue;
      if ((spell || solo) && actor !== subject) continue;
      const enemy = actor.slot >= 192;
      if (spreadParty && enemy) continue;
      if ((results && enemy && !actor.remainsOnDefeat) || (lineup && !enemy) || (intro && enemy)) continue;
      const kit = this.#assets.actor(actor.rig);
      const acting = !lineup && running && action?.actors.includes(actor.id);
      const x = formationNow?.places.get(actor.id);
      if (!only && attack && source && firstParty === actor) {
        const angle = attack.facing(source);
        for (const { x, z, alpha } of attack.trail) {
          pieces.push({
            drawing: draw(
              this.#assets.trail(alpha, source.slot >= 192),
              cameraWords,
              { x, z, y: 0x400, angle, animation: "", age: 0, scale: 0x10a / 4096 },
              light,
              "trail",
            ),
          });
        }
      }
      const place = spreadParty && this.#party(spreadParty.length, spreadParty.indexOf(actor));
      const originalX = place?.x;
      if (place && actor.last && action && actor.last.tick >= action.tick && actor.last.flags & 16)
        place.x += missedBlow(Math.ceil((tick - actor.last.tick) / 2), step);
      const placed = place ?? results?.places.get(actor.id) ?? attack?.positions.get(actor.id);
      const point =
        (placed ? { x: placed.x / 4096, z: placed.z / 4096 } : undefined) ??
        (anchor ? { x: anchor.x / 4096, z: anchor.z / 4096 } : undefined) ??
        intro?.positions.get(actor.id) ??
        (x !== undefined
          ? { x: x / 4096, z: -0x2800 / 4096 }
          : acting
            ? interpolate(position(actor), position(target), rush * 0.78)
            : position(actor));
      // Keep the caster in the foreground on the impact shot. This is a
      // stage position only, never written back to the formation.
      if (!attack && acting && close && !enemy && gesture?.motion === "magic" && !oversized) {
        point.x = focus.x + Math.sin(yaw) * 2.4 + Math.cos(yaw);
        point.z = focus.z + Math.cos(yaw) * 2.4 - Math.sin(yaw);
      }
      const reaction = actor.last ? tick - actor.last.tick : Infinity;
      const dead = !(actor.alive ?? actor.hp);
      const scale = "parts" in kit.body ? kit.body : 0x10a / 4096;
      if ((intro || cast?.onTarget) && dead) {
        pieces.push({
          actor,
          drawing: draw(
            this.#assets.coffin(),
            cameraWords,
            { ...point, y: 0xcc, angle: anchor?.angle ?? 0, animation: "", age: 0, scale },
            light,
            "actor",
          ),
        });
        continue;
      }
      const waiting =
        state.idle && (lineup || !action) && enemy && !dead
          ? enemyIdle(state.idle, tick, actor.id, kit.clips, !!actor.appear)
          : undefined;
      const death =
        dead && enemy && !actor.remainsOnDefeat && attack && actor.last && step > 0
          ? Math.floor((reaction - 1) / 2) - (clipDuration(kit, "death", step) ?? 0) - 1
          : undefined;
      // The 500 ms alpha tween restarts from the truncated 5-bit value
      // each update. The burst stays at the final shadow after it vanishes.
      const alpha =
        death !== undefined && death > 0
          ? Math.max(0, 31 - death * Math.ceil((31 * step) / 500))
          : (waiting?.alpha ?? 31);
      if (
        dead &&
        enemy &&
        !actor.remainsOnDefeat &&
        (death === undefined ? reaction > 45 : death * step > 1000)
      )
        continue;
      let animation = "stand",
        elapsed = tick - actor.since;
      if (dead && reaction < 32) {
        animation = "damage";
        elapsed = reaction;
      } else if (dead) {
        animation = "death";
        elapsed = reaction === Infinity ? 100 : reaction - 32;
      } else if (victory && !enemy) {
        animation = "smile";
        elapsed = tick - victory.tick;
      } else if (reaction < 22 && actor.last?.amount) {
        animation = "damage";
        elapsed = reaction;
      } else if (acting) {
        if (motion.simple) {
          const cue = this.#assets
            .action(kit, motion.entry)
            .find(
              ({ op, args }) =>
                op === 3 && args[0] === 7 && typeof args[1] === "string" && kit.clips.has(args[1]),
            )?.args[1];
          animation =
            typeof cue === "string"
              ? cue
              : (["skill", "attack1a", "run"].find((name) => kit.clips.has(name)) ?? "stand");
        } else animation = gesture?.motion ?? (melee ? "attack1a" : "stand");
        elapsed = age - (gesture?.at ?? 0);
      }
      const entrance =
        intro && state.orbit && state.idle
          ? partyEntrance(state.idle, tick, state.orbit.delays[actor.slot] ?? 0, kit.clips)
          : undefined;
      const idle = waiting ?? entrance;
      const angle =
        command && x !== undefined
          ? command.facing(x)
          : acting && target && target !== actor
            ? Math.atan2(target.x / 4096 - point.x, target.z / 4096 - point.z)
            : enemy || intro
              ? 0
              : Math.PI;
      const clip = solo && kit.clips.get(solo.motion);
      const stand = (at = tick) => {
        const { stance } = actor;
        // A second blow updates vitals before replacing the old reaction.
        const last = state.previous?.impact;
        if (at === stance?.tick && stance.damage && last?.target === actor.id && last.flags & 2)
          return strikePose(kit, "damage", Math.max(0, Math.ceil((at - last.tick) / 2) - 1), step);
        const formation = state.staging?.tick ?? state.idle?.formation?.tick;
        if (
          state.idle?.uninterrupted &&
          (stance?.tick === formation || (stance?.damage && at <= stance.tick && actor.heading === undefined))
        )
          return partyIdle(state.idle, at, kit.clips, !("look" in actor.rig));
        const reset = stance?.guard && formation !== undefined && at > formation && formation > stance.tick;
        const start = reset ? formation : (stance?.tick ?? formation);
        if (start === undefined) return;
        const age = Math.max(0, Math.ceil((at - start) / 2));
        if (stance?.interrupted !== undefined && age * step < 200) {
          const elapsed = Math.max(0, Math.ceil((stance.tick - stance.interrupted) / 2) - 1);
          const damage = strikePose(kit, "damage", elapsed, step);
          if (damage) return { ...damage, standWeight: Math.trunc((age * step * 4096) / 200) };
        }
        if (stance?.guard && !reset) return strikePose(kit, "guard", Math.max(0, age - 2), step, true);
        if (stance?.damage) return strikePose(kit, "damage", Math.max(0, age - 1), step);
        const prior = this.#recovery(actor, step);
        if (prior?.animation)
          return strikePose(kit, prior.animation, Math.max(0, age - 1 - prior.delay), step);
        return strikePose(kit, "stand", Math.max(0, age - Math.ceil(200 / step) - 1), step, true);
      };
      const groupPose: ReturnType<typeof strikePose> = place && stand();
      const pose = place
        ? { angle: place.angle, ...groupPose }
        : spell
          ? { angle: spell.anchor.angle, y: spell.anchor.y, ...(spell.pose ?? stand()) }
          : cast?.onTarget && anchor
            ? {
                angle: anchor.angle,
                y: anchor.y,
                ...stand(cast.recovery && state.release ? Math.min(tick, state.release.tick) : tick),
              }
            : clip && anchor && solo
              ? {
                  angle: anchor.angle,
                  animation: solo.motion,
                  y: anchor.y,
                  time: Math.min(
                    (view(clip.bytes).getUint16(4, true) - 1) * 4096,
                    (updates - 1) *
                      Math.round((Math.trunc(clip.speed * 4096) * Math.trunc((step * 4096) / 17)) / 4096),
                  ),
                }
              : undefined;
      const prior = state.previous;
      let recovery: ReturnType<typeof strikePose>;
      if (attack && prior?.motion && prior.action?.actors.includes(actor.id)) {
        const script = this.#assets.action(kit, prior.motion.entry);
        const animation = script.find((c) => c.op === 3 && c.args[0] === 7)?.args[1];
        if (typeof animation === "string") {
          const elapsed = Math.ceil(((motion?.tick ?? tick) - prior.motion.tick) / 2) - shotDelay(script) - 2;
          recovery =
            animation === "guard"
              ? strikePose(kit, animation, elapsed + attack.updates + 2, step, true)
              : strikePose(
                  kit,
                  animation,
                  elapsed + (attack.projectile ? attack.updates + 2 : Math.max(0, attack.age + 1)),
                  step,
                );
        }
      }
      const route = attack?.routes.get(actor.id);
      const walking =
        attack && route && motion && (actor !== source || attack.age < 0)
          ? walkPose(
              kit,
              route,
              attack.updates,
              step,
              motion.shot?.returning?.id === actor.id
                ? motion.shot.returning.stand
                : (stand(motion.tick + 1)?.time ?? 0),
              enemy && actor !== source,
            )
          : undefined;
      const resumed = state.release?.resume;
      const current: ReturnType<typeof strikePose> =
        results && resumed && actor !== source && prior?.action?.actors.includes(actor.id)
          ? strikePose(
              kit,
              "stand",
              Math.max(0, Math.ceil((tick - resumed) / 2) - Math.ceil(200 / step)),
              step,
              true,
            )
          : attack && state.idle
            ? actor === source && attack.age >= 0
              ? strikePose(kit, attack.animation, attack.age, step)
              : actor === target && impact && impact.flags & 2 && tick > impact.tick
                ? strikePose(kit, dead ? "death" : "damage", Math.floor((tick - impact.tick - 1) / 2), step)
                : (recovery ??
                  (enemy ? enemyIdle(state.idle, tick, actor.id, kit.clips, !!actor.appear) : stand()))
            : undefined;
      const drawing = draw(
        kit,
        cameraWords,
        {
          ...point,
          y: 0xcc,
          angle: results && actor.remainsOnDefeat ? 0 : (attack?.facing(actor) ?? angle),
          animation,
          age: elapsed,
          wings: kit.ornaments ? wingTime(state, tick) : undefined,
          ...(alpha < 31 && { alpha }),
          hideWeapon: actor === source && !!cast?.hideWeapon,
          firstVisible: !!(cast?.returning && actor === target && impact && impact.flags & 8),
          flash: !!(
            (attack || spell || spreadParty) &&
            actor === target &&
            impact?.amount &&
            since > 0 &&
            Math.ceil(since / 2) * step < 100
          ),
          scale,
          ...idle,
          ...pose,
          ...current,
          ...walking,
          ...attack?.sidesteps.get(actor.id),
        },
        light,
        "actor",
      );
      if (
        (intro || attack) &&
        "parts" in kit.body &&
        !visibleModel(kit.body.parts.torso, cameraWords, drawing.drawing)
      )
        continue;
      const runWeight = walking?.runWeight;
      const spellPose: ReturnType<typeof strikePose> = spell?.pose;
      const weight =
        runWeight ??
        walking?.standWeight ??
        entrance?.standWeight ??
        current?.standWeight ??
        groupPose?.standWeight ??
        spellPose?.standWeight;
      if (weight !== undefined && (weight > 0 || runWeight === 0)) {
        const stand = kit.clips.get(runWeight === undefined ? "stand" : "run");
        if (!stand) throw Error("Missing party stance");
        for (const model of drawing.models.values()) {
          const clips = model.record.joints.clips;
          const start = clips[0];
          if (!start || (kit.ornaments && model.resources.get(start.handle) === kit.ornaments.motion.bytes))
            continue;
          model.resources = new Map(model.resources).set(3, stand.bytes);
          start.weight = 4096 - weight;
          clips.push({ ...start, handle: 3, time: 0, weight });
        }
      }
      if (only) return [{ actor, drawing }];
      const monster = enemy ? this.#sizes.get(actor.monster) : undefined;
      const head = screenPoint(
        cameraWords,
        originalX ?? fixed(point.x),
        0xcc + (monster?.height ?? 0x1800),
        fixed(point.z),
      );
      if (alpha) pieces.push({ actor, drawing, ...(head && { head }) });
      const hit = place && (actor.stance?.damage ? actor.stance.tick : actor.stance?.interrupted);
      if (place && group?.effect && actor.last && action && actor.last.tick >= action.tick)
        charge(group.effect, Math.floor((tick - actor.last.tick - 1) / 2), place, place.angle, 1, scale);
      else if (place && originalX !== undefined && hit !== undefined && action && hit >= action.tick) {
        const x = originalX + Math.round(2048 * Math.sin(place.angle));
        const z = place.z + Math.round(2048 * Math.cos(place.angle));
        effect(
          34,
          Math.floor((tick - hit - 1) / 2),
          { x, y: place.y + 0xe66, z },
          place.angle,
          undefined,
          266 / 4096,
        );
      }
      if (alpha && actor === target && attack?.projectile?.impact && impact)
        effect(
          attack.projectile.impact,
          Math.floor((tick - impact.tick - 1) / 2) - 1,
          attack.projectile.burst,
          attack.facing(actor),
          undefined,
          scale,
        );
      if (spell?.effect?.first) {
        const fx = spell.effect;
        charge(fx.key, fx.age, spell.anchor, spell.anchor.angle, fx.first, fx.scale);
      }
      if (monster && actor === source && attack?.projectile && attack.projectile.flight < 0 && placed)
        charge("effect/eb0111.chr", attack.age, placed, attack.facing(actor), 1, castScale(monster.shadow));
      if (enemy && actor === source && attack?.effect && placed)
        effect(attack.effect, attack.age, placed, attack.facing(actor), attack.range);
      const status = actor.last?.status ?? actor.status ?? 0;
      const confused = enemy && !dead && (status & 0x39) === 0x20;
      if (!state.ground?.alpha && !confused && death === undefined) continue;
      const slot = "parts" in kit.body ? kit.body.slots.get("waist") : kit.shadowSlot;
      const base = slot === undefined ? point : shadowPoint(drawing, slot);
      if (death !== undefined && death >= 0 && monster) {
        const size = Math.round(((4096 + Math.round((monster.shadow - 4096) / 2)) * 0x10a) / 4096);
        // The burst reads the last completed waist transform, one update
        // before it appears. Later camera movement must not shift it.
        const first = slot !== undefined ? this.#sample(state, tick - 2 * (death + 1), actor)[0] : undefined;
        const origin = first?.actor === actor && slot !== undefined ? shadowPoint(first.drawing, slot) : base;
        effect(
          36,
          death,
          { x: fixed(origin.x), y: 0xcc, z: fixed(origin.z) },
          0,
          undefined,
          size / 4096,
          bursts,
        );
      }
      if (state.ground?.alpha) {
        const { color } = state.ground;
        const shadowAlpha = Math.trunc((state.ground.alpha * alpha) / 31);
        const size = enemy ? monster?.shadow : Math.trunc(0.9 * 4096);
        if (size && shadowAlpha)
          pieces.push({
            drawing: draw(
              this.#assets.shadow(color, shadowAlpha),
              cameraWords,
              { ...base, y: 0xcc, angle: 0, animation: "", age: 0, scale: size / 4096 },
              light,
              "shadow",
            ),
          });
      }
      if (confused && monster) {
        // The lineup resets the effect slots. The marker turns once per
        // update, following the waist in XZ at the monster's fixed height.
        const start = Math.max(actor.confusedSince ?? actor.since, state.idle?.formation?.tick ?? 0);
        const angle = quantize((Math.ceil((tick - start) / 2) * 0x266) % 0x6488);
        markers.push({
          drawing: draw(
            this.#assets.confusion(),
            cameraWords,
            { ...base, y: monster.height, angle, animation: "", age: 0, scale: 0x10a / 4096 },
            light,
            "status",
          ),
        });
      }
    }
    if (source && target && attack?.projectile) {
      const { flight, bolt, shot } = attack.projectile;
      const from = attack.positions.get(source.id);
      if (source.slot < 4 && flight < 0 && from)
        charge("effect/eb0020.chr", attack.age, from, attack.facing(source), 1);
      if (shot && bolt) effect(shot, flight, bolt, attack.facing(source));
    }
    if (source && source.slot < 4 && attack?.effect) {
      const point = attack.positions.get(source.id);
      if (point) effect(attack.effect, attack.age, point, attack.facing(source), attack.range);
    }
    if (!only && state.poison && !results && !lineup) {
      const cue = state.poison;
      for (const actor of actors) {
        if (
          actor.slot >= 4 ||
          !(actor.alive ?? actor.hp) ||
          ((actor.last?.status ?? actor.status ?? 0) & 0x3b) !== 2 ||
          !pieces.some((p) => p.actor === actor)
        )
          continue;
        const kit = this.#assets.effect(41);
        const body = this.#assets.actor(actor.rig).body;
        const slot = "parts" in body ? body.slots.get("waist") : undefined;
        if (!kit || slot === undefined) continue;
        const waves = this.#assets.poison().sample(cue, actor.id, tick, (born) => {
          // Hidden party members keep the last waist transform from
          // their entrance. Later waves follow the pose at birth only.
          const first = state.previous?.action ?? state.action;
          const entrance = first && born < first.tick && cue.opening && state.idle?.formation?.tick;
          let sample = state;
          if (entrance && cue.opening) {
            const { action, motion, impact, staging, previous, release, ...rest } = state;
            sample = { ...rest, orbit: cue.opening };
          }
          const [origin] = this.#sample(sample, entrance ? entrance - 1 : born + 1, actor);
          if (origin?.actor === actor) return shadowPoint(origin.drawing, slot);
        });
        for (const wave of waves)
          markers.push({
            drawing: draw(kit, cameraWords, { ...wave, angle: 0, age: 0, animation: "" }, light, "particle"),
          });
      }
    }
    // The impact passes behind status markers above short targets.
    if (attack && !attack.projectile && target && impact?.amount)
      effect(34, Math.floor((tick - impact.tick - 1) / 2), attack.contact, attack.facing(target));
    pieces.push(...markers, ...bursts);
    if (spell?.effect && !spell.effect.first)
      effect(
        spell.effect.key,
        spell.effect.age,
        { ...spell.anchor, y: 0 },
        spell.anchor.angle,
        undefined,
        spell.effect.scale,
      );
    if (cast && anchor)
      for (const fx of cast.effects)
        effect(fx.key, fx.age, cast.recovery ? { ...anchor, y: 0xccc } : anchor, anchor.angle, fx.range);
    for (const cue of cues) {
      if (!cue.effect || age - cue.at >= 72) continue;
      const effect = this.#assets.effect(cue.effect);
      if (effect)
        pieces.push({
          drawing: draw(
            effect,
            cameraWords,
            {
              ...(cue.anchor === 26 ? toward : position(target)),
              angle: yaw,
              scale: 1 / 16,
              animation: "",
              age: age - cue.at,
            },
            light,
            "effect",
          ),
        });
    }
    if (light.sky) pieces.push({ drawing: sky(light, cameraWords, scale) });
    return pieces;
  }
}
