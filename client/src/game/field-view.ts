import { add, div, mul, normalize, type Point, Q, scale, sub } from "@dqix/rom/contact";
import { type Rom, view } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";
import { closeupWeight } from "@dqix/rom/walk";
import { type MessageGlyph, tinted as tintPalette } from "@dqix/wire/art";
import { FADE, MODEL_CONFIG, NPC_PIECE, SKY, SPRITE } from "@dqix/wire/commands";
import type { Field, FieldActor } from "@dqix/wire/facts";
import { PALETTES } from "@dqix/wire/ghost";
import { MODEL } from "@dqix/wire/model";
import type { ModelDraw } from "@dqix/wire/model/drawing";
import { ModelPlayer } from "@dqix/wire/model/player";
import type { SceneActor } from "@dqix/wire/scene-actor";
import { followPoint, sceneView } from "@dqix/wire/scene-camera";
import type { SceneStage } from "@dqix/wire/stage";
import type { DisplayGhost, Walk } from "@dqix/wire/stream";
import { backdropSide, Geometry } from "../render/geometry.ts";
import type { Memory } from "../render/memory.ts";
import { Appearances, attachments, type Rig } from "./appearance.ts";
import {
  direction,
  lookAt,
  orbitParameters,
  orbitPosition,
  perspective,
  type Vector,
  type View,
} from "./battle/lineup.ts";
import { animateFieldClips, type FieldClip } from "./field-clips.ts";
import { gestureMenu } from "./field-gestures.ts";
import { daylight, FieldMap, FieldTextures, mapDirectory, materials, placeNames, turn } from "./field-map.ts";
import { FieldModels, gatheringTimes } from "./field-model.ts";
import { fieldNotices, messageBank } from "./field-notice.ts";
import { fieldShadows } from "./field-shadow.ts";
import { fieldSprite } from "./field-sprite.ts";
import { fieldVisibility } from "./field-visibility.ts";
import { weatherLayers, weatherTiles } from "./field-weather.ts";
import { Minimap } from "./minimap.ts";
import { blendWeight, sceneModels, scenePose, TrackingCamera } from "./scene-model.ts";

// Joint clips bind tracks in order. All actors with the same joint count
// can use the same immutable binding table.
const jointTracks: Uint16Array[] = [];
function tracks(bytes: Uint8Array) {
  const length = bytes[6] ?? 0;
  jointTracks[length] ??= Uint16Array.from({ length }, (_, i) => 256 + i);
  return jointTracks[length];
}

// DrawNPCSprite tilts a sleeping figure about its centre, then rolls
// through the angle left over after choosing the nearest eighth turn.
function sleepingView(inverse: number[], yaw: number) {
  const pitch = turn(0x6488 - (Math.abs(turn(yaw).c) >> 1));
  const rotation = inverse.slice();
  for (let i = 3; i < 6; i++) {
    const y = inverse[i] ?? 0,
      z = inverse[i + 3] ?? 0;
    rotation[i] = Math.floor((pitch.c * y + pitch.s * z) / Q);
    rotation[i + 3] = Math.floor((pitch.c * z - pitch.s * y) / Q);
  }
  let roll = yaw;
  while (roll * 8 >= 0x3244) roll -= 0xc91;
  if (roll < 0) roll += 0x6488;
  if (roll) {
    const { c, s } = turn(roll);
    rotation.push(0xc19, c, s, 0, -s, c, 0, 0, 0, Q, 0, 0, 0);
  }
  return rotation;
}
const dot = (a: Point, b: Point) => Math.round((a.x * b.x + a.y * b.y + a.z * b.z) / Q);
function closeup(tick: number, cue: Field["closeup"]) {
  return cue ? closeupWeight(tick - cue.start, cue.approach, cue.from) : 0;
}

function camera(
  leader: Point & { height: number },
  steering: number,
  orbit: number,
  map: FieldMap,
  zoom: number,
  swayTicks?: number,
) {
  const region = map.regions.find((r) => r.inside(leader));
  let height = orbit === 0 ? 0x7999 : orbit === 1 ? 0x6000 : orbit === 2 ? 0x8b33 : 0xc666;
  let distance = orbit === 0 ? 0xe000 : orbit === 1 ? 0xb000 : 0xe666;
  let target = { x: leader.x, y: leader.y + (orbit >= 2 ? Q / 2 : leader.height >> 1), z: leader.z };
  if (region) {
    // UpdateFollowCameraOrbit rounds the two contributions separately.
    const weight = region.weight(leader);
    height = mul(height, Q - weight) + mul(region.height, weight);
    distance = mul(distance, Q - weight) + mul(region.distance, weight);
    target = add(scale(target, Q - weight), scale(add(target, region.offset), weight));
  }
  if (zoom) {
    const centre = { x: leader.x, y: leader.y + (leader.height >> 1), z: leader.z };
    if (region) target.y = centre.y + mul(target.y - centre.y, Q - zoom);
    target = sub(target, scale(sub(target, centre), zoom));
    height = 0x34cc + mul(height - 0x34cc, Q - zoom);
    distance = 0x6000 + mul(distance - 0x6000, Q - zoom);
  }
  const radius = Math.round(Math.sqrt((mul(distance, distance) - mul(height, height)) * Q));
  const { s, c } = turn(steering);
  const dx = mul(s, radius),
    dz = mul(c, radius);
  // Inside a ship the eye and target rise together, preserving the orbit.
  if (swayTicks !== undefined) {
    const angle = ((swayTicks * 182) & 0xffff) >> 4;
    target.y += Math.round(Q * Math.cos((angle * Math.PI) / 2048)) >> 3;
  }
  const eye = add(target, { x: dx, y: height, z: dz });
  const front = normalize(dx, height, dz),
    right = normalize(front.z, 0, -front.x);
  const up = {
    x: mul(front.y, right.z),
    y: mul(front.z, right.x) - mul(front.x, right.z),
    z: -mul(front.y, right.x),
  };
  const config = [
    MODEL_CONFIG,
    orbit >= 2 ? 6654 : 11584,
    0,
    0,
    0,
    0,
    orbit >= 2 ? 8872 : 15444,
    0,
    0,
    0,
    0,
    -4117,
    -4096,
    0,
    0,
    -8213,
    0,
    right.x,
    up.x,
    front.x,
    right.y,
    up.y,
    front.y,
    right.z,
    up.z,
    front.z,
    -dot(right, eye),
    -dot(up, eye),
    -dot(front, eye),
    ...fieldLights,
  ];
  return { config, right, up, front, eye, target, yaw: steering, distance };
}

const fieldLights = [
  0x2d8b62d8, 0x40000200, 0x800001ff, 0xc0080000, 0x7fff, 0x4000001f, 0x800003e0, 0xc0007c00, 0xbfff0000,
];

export function orbitCamera(target: Point, orbit: Point, roll: number, fov: number) {
  const centre: Vector = [target.x, target.y, target.z];
  const eye = orbitPosition(centre, direction(orbit.x), orbit.z, orbit.y);
  return {
    ...shot(lookAt(eye, centre, roll), fov),
    target,
    yaw: orbit.x,
    distance: orbit.z,
    eye: { x: eye[0], y: eye[1], z: eye[2] },
  };
}

// DrawNPC lifts the model one unit and shifts it toward the camera
// target. Neither motion track changes.
function spriteAttachment(point: Point, camera: { target: Point; distance: number }) {
  const lifted = { ...point, y: point.y + Q };
  const delta = sub(camera.target, lifted);
  const d = 3 * Math.max(Q, camera.distance);
  return add(lifted, { x: div(delta.x, d), y: div(delta.y, d), z: div(delta.z, d) });
}

function shot(matrix: View, fov: number) {
  return {
    config: [MODEL_CONFIG, ...perspective(fov), ...matrix, ...fieldLights],
    right: { x: matrix[0], y: matrix[3], z: matrix[6] },
    up: { x: matrix[1], y: matrix[4], z: matrix[7] },
    front: { x: matrix[2], y: matrix[5], z: matrix[8] },
  };
}

// LightingManager projects a horizontal point 2048 units down the
// camera ray and uses the nearer edge when the horizon is off-screen.
function horizon(config: number[], front: Point) {
  const ray = normalize(-front.x, 0, -front.z);
  const component = (i: number) =>
    Math.floor((ray.x * 2048 * (config[i] ?? 0) + ray.z * 2048 * (config[i + 6] ?? 0)) / Q) +
    (config[i + 9] ?? 0);
  const y = Math.floor((component(18) * (config[6] ?? 0)) / Q),
    w = -component(19);
  const normal = Math.trunc((Math.round((y * Q) / w) + Q) / 2);
  const pixel = 191 - Math.round((normal * 191) / Q);
  if (pixel > 0 && pixel < 192) return Math.round((pixel * Q) / 191);
  return front.y <= 0 ? Q : 0;
}

function promptIcon(icon: number) {
  switch (icon) {
    case 2:
      return 18;
    case 3:
      return 22;
    case 15:
      return 20;
    case 16:
      return 19;
    default:
      return 21;
  }
}

// Nitro3D_WorldToScreen projects to the inclusive DS viewport. Between
// steps the walking preview still reprojects the anchor at subpixel precision.
function promptPosition(config: number[], p: Point, height: number) {
  const view = (i: number) =>
    Math.floor(
      (p.x * (config[i] ?? 0) + (p.y + height) * (config[i + 3] ?? 0) + p.z * (config[i + 6] ?? 0)) / Q,
    ) + (config[i + 9] ?? 0);
  const depth = -view(19);
  if (depth <= 0) return;
  const inverse = Math.trunc((Q * 2 ** 32) / depth);
  function pixel(axis: number, scale: number, size: number) {
    const reduced = Math.floor((view(axis) * (config[scale] ?? 0)) / Q);
    const normalized = Math.trunc((Math.round((inverse * reduced) / 2 ** 32) + Q) / 2);
    return mul(normalized, size);
  }
  return { x: pixel(17, 1, 255), y: 191 - pixel(18, 6, 191) };
}

function outfitAction({ kind, phase, gesture }: FieldActor["activity"]) {
  if (kind === "gesture" && gesture !== undefined) return gesture;
  if (kind === "climb")
    return phase === "enter" ? "hasigo_in" : phase === "exit" ? "hasigo_out" : "hasigo_loop";
  if (kind === "run" || kind === "walk") return kind;
  return "stand";
}

type Pose = { motion: Uint8Array; time: number };
type Transition = Pose & { weight: number };
function motionTime(motion: Uint8Array, age: number, rate: number, start = 0, once = false) {
  const period = (view(motion).getUint16(4, true) - 1) * Q;
  const elapsed = start + Math.round(Math.max(0, age) * mul(7951, rate));
  // A one-frame animation still advances its clock. Subtracting the
  // zero-length loop never changes it.
  if (once) return Math.min(period, elapsed);
  return period > 0 ? elapsed % period : elapsed;
}

function poseFor(a: FieldActor, rig: Rig, tick: number, previous?: Rig, sceneAge?: number) {
  const { start, transition } = a.activity;
  const { motion } = rig;
  let time = motionTime(
    motion,
    sceneAge ?? tick - start,
    rig.rate ?? a.activity.rate ?? 409,
    0,
    a.activity.once,
  );
  if (a.activity.reverse) time = (view(motion).getUint16(4, true) - 1) * Q - time;
  const blend =
    sceneAge === undefined && transition && previous
      ? {
          motion: previous.motion,
          time: motionTime(
            previous.motion,
            transition.end - transition.start,
            previous.rate ?? 409,
            0,
            transition.once,
          ),
          weight: blendWeight(tick - transition.end),
        }
      : undefined;
  return { time, blend };
}

const unit = { x: Q, y: Q, z: Q };

export class FieldView {
  readonly #icons;
  readonly #minimap;
  readonly #places;
  readonly #names;
  readonly #weapons;
  readonly #looks;
  readonly #sprites = new Map<string, ReturnType<typeof fieldSprite>>();
  readonly #rigs = new Map<string, Rig>();
  readonly #tinted = new WeakMap<
    Uint8Array,
    { alpha: number | undefined; colour: number | undefined; data: Uint8Array }
  >();
  readonly #firstDraw = new WeakMap<Uint8Array, { tick: number; index: number }>();
  #tracking = new TrackingCamera();
  #backdrop?: { opening: View; side: number };
  #camera: { tick: number; config: number[]; prompt: number[] } | undefined;
  #gestures?: ReturnType<typeof gestureMenu>;
  #messages?: ReturnType<typeof messageBank>;
  #textures: DisplayGhost["textures"] = [];
  #notices?: ReturnType<typeof fieldNotices>;
  #weather: ReturnType<typeof weatherLayers> | undefined;
  #map?: FieldMap;
  #models: FieldModels | undefined;
  #name = "";
  constructor(
    private rom: Rom,
    private language = 1,
    private presentationSeed = Math.trunc(Math.random() * 2 ** 32),
  ) {
    this.#icons = unfold(rom.file("data/bin/icon.nsarc"));
    this.#names = placeNames(rom, language);
    this.#minimap = new Minimap(rom);
    this.#places = mapDirectory(rom);
    this.#weapons = view(rom.file("data/bin/wpnpos.bin"));
    this.#looks = new Appearances(rom, true);
  }
  gestures(memory: Memory, tricks?: number[]) {
    if (tricks) this.#gestures ??= gestureMenu(this.rom, this.language);
    this.#gestures?.(memory, tricks);
  }

  render(
    field: Field,
    memory?: Memory,
    previous?: Field,
    stage?: SceneStage,
  ): DisplayGhost & {
    backdropSide: number;
    ship: ReturnType<typeof promptPosition>;
    install: (memory: Memory) => void;
    roots: Map<string, number>;
    visitors: Map<number, number>;
    ghosts: (DisplayGhost & { id: string })[];
    hero: [number, number];
    name: string;
    minimap: ReturnType<Minimap["show"]>;
    walk: Walk | undefined;
  } {
    const { actors, place, steering, tick } = field;
    const leader = actors.find((a) => a.id === field.leader);
    if (!leader) throw Error("Missing field leader");
    const zone = this.#places.get(place.id);
    // The server can send the archive spelling. An environment alias still has its own map ID.
    if (!zone || zone.map.slice(0, 6).toLowerCase() !== place.map.toLowerCase())
      throw Error("Unknown field location");
    const { floor } = place;
    const source = floor ? `Z0${floor.environment}M01` : zone.source;
    // Zone3D selects a new lighting script every four grotto floors,
    // independently of the shared tile and stair models.
    const environment = floor ? `${source}0${(floor.level - 1) >> 2}` : zone.environment;
    const prior = place.daylight && this.#places.get(place.daylight.id);
    const mapKey = [
      stage?.light,
      source,
      environment,
      place.weather?.name,
      daylight(place.time),
      prior?.environment,
      place.daylight?.time,
    ].join("/");
    if (!this.#map || this.#name !== mapKey) {
      this.#map = new FieldMap(
        this.rom,
        source,
        environment,
        place.time,
        prior && place.daylight ? { environment: prior.environment, time: place.daylight.time } : undefined,
        stage?.light,
      );
      this.#models = undefined;
      this.#weather = place.weather && weatherLayers(this.rom, this.#map, place.weather.name);
      this.#name = mapKey;
      this.#rigs.clear();
      this.#sprites.clear();
      this.#camera = undefined;
    }
    const map = this.#map;
    const icon = (i: number) => {
      const file = this.#icons[i]?.()[0];
      if (!file) throw Error("Missing field icon");
      return file;
    };
    const shadow = map.models.get("shadow") ?? map.shadow(icon(23));
    if (place.chests.length && !map.models.has("chest27")) {
      for (const i of [27, 28]) map.chest(i, icon(i), icon(i + 2));
    }
    const bank = new FieldTextures(map.image, map.palette);
    if (this.#models) this.#models.begin(bank);
    else this.#models = new FieldModels(this.rom, bank);
    // The follow camera samples the leader before the step that moved
    // the party. Never carry the previous view through a warp or a gap.
    const last =
      previous?.place.id === place.id && previous.tick + 1 === tick && previous.leader === leader.id
        ? previous.actors.find((a) => a.id === leader.id)
        : undefined;
    // At sea the camera targets the ship (object 0xc9). Its position
    // has already been updated when the follow camera runs.
    const vehicle = field.flight?.cars[0] ?? (field.ship?.aboard ? field.ship : undefined);
    const priorFocus = last ?? (place.focus && { ...place.focus, height: leader.height });
    const focus = vehicle
      ? { ...vehicle, height: Q }
      : priorFocus &&
          Math.hypot(priorFocus.x - leader.x, priorFocus.y - leader.y, priorFocus.z - leader.z) < Q
        ? priorFocus
        : leader;
    const mounted = stage?.camera?.bones;
    const scripted =
      stage &&
      (mounted ? sceneView(stage.camera?.saved, mounted.start - 1) : sceneView(stage.camera, stage.tick));
    let base = scripted
      ? orbitCamera(scripted.target, scripted.orbit, scripted.roll, scripted.fov)
      : camera(focus, steering, zone.orbit, map, closeup(tick, field.closeup), place.swayTicks);
    const follow = stage?.camera?.follow;
    if (follow && stage) {
      const field = camera({ ...follow.focus, height: leader.height }, steering, zone.orbit, map, 0);
      const eye = followPoint(base.eye, field.eye, follow, stage.tick);
      const target = followPoint(base.target, field.target, follow, stage.tick);
      const matrix = lookAt([eye.x, eye.y, eye.z], [target.x, target.y, target.z], scripted?.roll);
      const { yaw, desired } = orbitParameters([eye.x, eye.y, eye.z], [target.x, target.y, target.z]);
      base = { ...base, ...shot(matrix, scripted?.fov ?? 15), eye, target, yaw, distance: desired };
    }
    const tracked =
      mounted &&
      stage &&
      this.#models &&
      this.#tracking.sample(stage, this.#models, base.config.slice(17, 29) as View);
    const { config, right, up, front } = tracked ? shot(tracked.matrix, stage?.camera?.fov ?? 15) : base;
    // UpdateInteractionPrompt projects before the next view is installed.
    const promptCamera =
      this.#camera?.tick === tick
        ? this.#camera.prompt
        : last && this.#camera?.tick === tick - 1
          ? this.#camera.config
          : !previous && place.displayed?.promptFocus && field.prompt
            ? camera(
                { ...place.displayed.promptFocus, height: leader.height },
                steering,
                zone.orbit,
                map,
                closeup(tick - 1, field.closeup),
                place.swayTicks,
              ).config
            : config;
    const primed = !!stage || !this.#camera;
    this.#camera = { tick, config, prompt: promptCamera };
    const lighting = (map.sceneLight ?? map.light)?.at?.(place.time);
    const diffuse = lighting?.diffuse ?? map.light?.diffuse ?? 0x7fff;
    const spriteColour = lighting?.sprite ?? map.light?.sprite ?? 0x7fff;
    // A movement update arrives before its display tick. Build the pose
    // immediately but leave the current picture's lighting untouched.
    const install = (memory: Memory) => {
      memory.write(0x04000304, Uint8Array.of(2, stage?.display?.top ? 0x82 : 0x02));
      memory.main.registers.words[0] = 0x10108;
      this.gestures(memory, field.tricks);
      memory.tables.halves[0x12] = 0x7fff;
      memory.tables.words[8] = 0x100000 | (lighting?.background ?? map.light?.background ?? 0);
      memory.tables.halves.fill(lighting?.edge ?? map.light?.edge ?? 0, 0, 8);
      const fog = lighting?.fog ?? map.light?.fog;
      memory.main.registers.halves[0x30] = 0x3039;
      if (fog && stage?.fog !== false) {
        memory.main.registers.halves[0x30] |= 0x80 | ((fog[3] ?? 0) << 6) | ((fog[4] ?? 0) << 8);
        memory.tables.words[10] = (fog[2] ?? 0) | ((fog[14] ?? 0) << 16);
        memory.tables.halves[22] = fog[5] ?? 0;
        memory.tables.words.set(fog.slice(6, 14), 12);
      }
    };
    if (memory) install(memory);
    const brightness = lighting ? (stage?.display?.light?.value ?? Q) : Q;
    if (lighting) {
      const colour = (rgb: number) => {
        const channel = (shift: number) => Math.trunc((((rgb >> shift) & 31) * brightness) / Q);
        return channel(0) | (channel(5) << 5) | (channel(10) << 10);
      };
      config[29] = lighting.primary.direction;
      config[30] = lighting.secondary.direction | 0x40000000;
      config[33] = colour(lighting.primary.colour);
      config[34] = colour(lighting.secondary.colour) | 0x40000000;
    }
    const main = { words: [] as number[], models: new Map<number, ModelDraw>() };
    let { words, models } = main;
    const roots = new Map<string, number>();
    const visitors = new Map<number, number>();
    const ghosts: (DisplayGhost & { id: string })[] = [];
    const train =
      field.flight && ["s203", "s204", "s203s", "s204s"].map((key) => this.#models?.object(key)?.body);
    const ship = field.ship && this.#models?.object("s201");
    const glint = place.gathering && this.#models?.gathering(this.#icons);
    const waves = field.ship?.wake.length ? this.#models?.wake() : undefined;
    const halo = stage?.halo !== false && actors.some((a) => a.halo) && this.#models?.object("s069");
    const wings = stage?.wings !== false && actors.some((a) => a.wings) && this.#models?.object("s023n2");
    const creatures = new Map(
      actors.flatMap((a) => {
        const model =
          a.body.kind === "monster"
            ? this.#models?.monster(a.body.species)
            : a.body.kind === "npc" && a.body.scale !== undefined
              ? this.#models?.npc(a.body.style, a.body.tint, a.activity.motionSet)
              : undefined;
        if (!("scale" in a.body) || a.body.scale === undefined) return [];
        return model ? [[a, { model, scale: a.body.scale }] as const] : [];
      }),
    );
    this.#messages ??= messageBank(this.rom, icon);
    const cast = sceneModels(stage, this.#models, actors);
    const residents = new Map<string, SceneActor>();
    const carried = new Set<number>();
    const roles = Object.values(stage?.actors ?? {});
    for (const actor of roles) {
      if (actor.attached != null) carried.add(actor.attached);
      if (actor.resident !== undefined) residents.set(`npc/${actor.resident}`, actor);
      // Role 10 can also bind a party member. Only object 0xce walks separately.
      else if (actor.kind === 10 && actor.object === 0xce) residents.set("follower", actor);
    }
    const textures = map.textures.concat(bank.textures, this.#messages);
    let image = bank.image,
      palette = bank.palette;
    const visible = fieldVisibility(config),
      { rotation: inverseView, sourcePoint: shadowSource } = fieldShadows(config);
    function transform(p: Point, yaw: number, tilt = 0) {
      const { c, s } = turn(yaw),
        lid = turn(tilt);
      // Mat3x3_Multiply and ApplyToVector shift the signed product
      // directly. Rounding instead moves a rotated lid by one unit.
      return Int32Array.of(
        c,
        0,
        -s,
        Math.floor((lid.s * s) / Q),
        lid.c,
        Math.floor((lid.s * c) / Q),
        Math.floor((lid.c * s) / Q),
        -lid.s,
        Math.floor((lid.c * c) / Q),
        p.x,
        p.y,
        p.z,
      );
    }
    function placeModel(matrix: Int32Array, scale: Point) {
      words.push(...config, 0xc19, ...matrix, 0x31b, scale.x, scale.y, scale.z);
    }
    function root(p: Point, yaw: number, scale = unit) {
      placeModel(transform(p, yaw), scale);
    }
    let upright: number[] | undefined;
    let billboard: ModelDraw | undefined;
    const player = new ModelPlayer((id) => billboard?.resources.get(id));
    let id = 0;
    function draw(
      data: Uint8Array | undefined,
      flags: number,
      hook: number,
      motion?: Uint8Array,
      time = 0,
      single = false,
      blend?: Transition,
      clips?: FieldClip[],
      margin = false,
    ) {
      if (!data) return;
      const at = words.length,
        resources = new Map([[1, data]]);
      if (motion) resources.set(2, motion);
      if (blend) resources.set(3, blend.motion);
      const clip = (handle: number, bytes: Uint8Array, time: number, weight: number) => ({
        handle,
        time,
        weight,
        texture: 0,
        tracks: tracks(bytes),
      });
      words.push(MODEL | 256, ++id);
      const record: ModelDraw["record"] = {
        model: 1,
        flags,
        hook,
        refresh: !margin && !upright,
        single: single ? { material: 0, mesh: 0 } : undefined,
        upright: margin ? [0, Q, 0] : (upright ?? [right.y, up.y, front.y]),
        joints: {
          model: 1,
          clips: motion
            ? [
                ...(blend ? [clip(3, blend.motion, blend.time, blend.weight)] : []),
                clip(2, motion, time, Q - (blend?.weight ?? 0)),
              ]
            : [],
        },
        materials: { model: 1, diffuse, specular: 0x4210c210, polygon: 0x1f008f, clips: [] },
        end: at + 2,
      };
      if (clips) animateFieldClips(record, resources, clips, place.elapsed, motion ? time : undefined);
      models.set(at, { resources, record });
    }
    // The model reader caches by resource identity. Keep just the last
    // material variant per source so steady lighting and shadows can reuse it.
    const tinted = this.#tinted;
    function fade(data: Uint8Array | undefined, alpha: number | undefined, colour?: number) {
      if (!data || (alpha === undefined && colour === undefined)) return data;
      const last = tinted.get(data);
      if (last && last.alpha === alpha && last.colour === colour) return last.data;
      const copy = Uint8Array.from(data);
      materials(copy, (d, m) => {
        if (alpha !== undefined) d.setUint8(m + 14, (d.getUint8(m + 14) & 224) | alpha);
        if (colour !== undefined) d.setUint16(m + 4, (d.getUint16(m + 4, true) & 0x8000) | colour, true);
      });
      tinted.set(data, { alpha, colour, data: copy });
      return copy;
    }
    function shade(a: Point, size: number, opacity = 31, alpha?: number) {
      root(a, 0, { x: size, y: size, z: size });
      draw(fade(shadow, alpha ?? Math.trunc((place.shadowAlpha * opacity) / 31)), 0, 0, undefined, 0, true);
    }
    const margins: { matrix: Int32Array; scale: Point; data: Uint8Array }[] = [];
    const scenery = (
      data: Uint8Array | undefined,
      matrix: Int32Array,
      scale = unit,
      alpha?: number,
      single = false,
    ) => {
      if (!data || stage?.hideZone) return;
      const staticModel = !single && !map.objects.has(data);
      const clips = map.clips.get(data);
      const visibility = visible(data, matrix, scale);
      if (visibility === "outside") return;
      const model = data;
      data = fade(model, alpha);
      if (!data) return;
      if (visibility === "margin") {
        if (staticModel && !floor && !clips) margins.push({ data, matrix, scale });
        return;
      }
      placeModel(matrix, scale);
      words.push(0x113, 1);
      const at = words.length;
      // Model3D::Draw primes the bone cache on the first visible draw.
      // Cold joins and scripted shots see primed scenery. The field clock
      // can stay still through several shots, so a first draw on that clock
      // must not be repeated each time the scene camera moves.
      let flags = 0;
      if (staticModel && !clips?.some((clip) => clip.joint)) {
        const first = this.#firstDraw.get(model);
        if (!first) this.#firstDraw.set(model, { tick, index: primed ? -1 : at });
        if (!primed && (!first || (first.tick === tick && first.index === at))) flags = 1;
      }
      draw(data, flags, staticModel ? 8 : 0, undefined, 0, single, undefined, clips);
      // The first upright hook normalizes its own transformed joint.
      // Later billboards reuse that fixed-point result for the whole pass.
      if (staticModel && !upright) {
        billboard = models.get(at);
        if (!billboard) return;
        const m = player.matrices;
        m.current.position.set(config.slice(17, 29));
        m.current.normal.set(m.current.position);
        m.multiply(matrix, true, true);
        m.scale(scale.x, scale.y, scale.z);
        upright = player.billboardAxis(billboard.record);
      }
    };
    const add = (start: number, bytes: Uint8Array, name: string, glyphs: MessageGlyph[] = []) =>
      textures.push({
        start,
        end: start + bytes.length,
        offset: 0,
        size: bytes.length,
        name,
        glyphs,
        bytes,
      });
    const drawIcon = (index: number, screen?: Point, prompt?: Field["prompt"]) => {
      const key = `icon/${index}`;
      let sprite = this.#sprites.get(key);
      if (!sprite) {
        sprite = fieldSprite(icon(index));
        this.#sprites.set(key, sprite);
      }
      const frame = prompt ? sprite.prompt(tick, prompt) : sprite.frames[0];
      if (!frame) return;
      if (screen)
        words.push(
          0x11,
          0x31c,
          Math.round(screen.x) * Q,
          Math.round(screen.y) * Q,
          screen.z,
          0x31b,
          Q,
          -Q,
          Q,
        );
      else words.push(0x11, 0x31c, -frame.width * (Q / 2), 0, 0);
      add(PALETTES + palette, sprite.palette, key);
      for (const p of frame.pieces) {
        add(image, p.pixels, `${key}/${p.pixels.byteOffset}`);
        words.push(
          SPRITE,
          image,
          palette,
          p.w | (p.h << 4) | (p.x << 16) | ((frame.height - p.y - (8 << p.h)) << 24),
          sprite.format | 65536,
          0,
          31,
          screen ? 32767 : (lighting?.container ?? map.light?.container ?? 32767),
        );
        image += p.pixels.length;
      }
      palette += sprite.palette.length;
      words.push(0x112, 1);
    };
    for (const container of place.containers ?? []) {
      const matrix = Int32Array.of(...inverseView, container.x, container.y, container.z);
      if (visible("container", matrix, unit) !== "inside") continue;
      placeModel(matrix, { x: 128, y: 128, z: 128 });
      drawIcon(container.barrel ? 31 : 34);
    }
    for (const chest of place.chests.toSorted((a, b) => Number(a.blue) - Number(b.blue))) {
      const base = chest.blue ? 29 : 27;
      const at = words.length;
      scenery(map.models.get(`chest${base}`), transform(chest, chest.yaw), unit, undefined, true);
      if (words.length > at) roots.set(`chest/${chest.id}`, at);
      const { s, c } = turn(chest.yaw);
      const hinge = {
        x: chest.x + Math.floor((-1388 * s) / Q),
        y: chest.y + 1675,
        z: chest.z + Math.floor((-1388 * c) / Q),
      };
      scenery(
        map.models.get(`chest${base + 1}`),
        transform(hinge, chest.yaw, chest.lid),
        unit,
        undefined,
        true,
      );
    }
    if (floor) {
      // Stairs and tiles both use exact quarter-turn matrices. The stored
      // facing angles are rounded and can leave nonzero diagonal entries.
      const quarter = (angle: number) => Math.round(angle / 0x1922) * 0x1922;
      for (const stair of floor.stairs) {
        scenery(map.models.get(`${stair.group}/0`), transform(stair, quarter(stair.yaw)));
      }
      const ground = map.models.get(`${map.groupOrder[11]}/0`);
      let rotation = 0;
      for (const tile of floor.cells) {
        const pos = { x: (tile.index & 15) * 0x8000, y: 0, z: (tile.index >> 4) * 0x8000 };
        rotation = quarter(tile.rotation);
        scenery(map.models.get(`${tile.variant}/0`), transform(pos, rotation));
        if (floor.environment === 4) scenery(ground, transform(pos, 0));
      }
      if (floor.environment === 5) {
        // DrawZone emits the north, west and east strips separately,
        // reusing the last tile's rotation even at overlapping corners.
        const outside = map.models.get(`${map.groupOrder[12]}/0`);
        const col = Math.trunc((leader.x + 0x4000) / 0x8000);
        const row = Math.trunc((leader.z + 0x4000) / 0x8000);
        const strip = (left: number, top: number, right: number, bottom: number) => {
          for (let z = top; z < bottom; z++)
            for (let x = left; x < right; x++)
              scenery(outside, transform({ x: x * 0x8000, y: 0, z: z * 0x8000 }, rotation));
        };
        strip(col - 4, row - 4, col + 5, 0);
        strip(col - 4, row - 4, 0, row + 2);
        if (floor.eastEdge !== undefined)
          strip(floor.eastEdge, Math.max(0, row - 4), col + 5, Math.min(16, row + 2));
      }
    }
    for (const prop of place.props) {
      const key = `${prop.group}/${prop.entry}`;
      const entry = stage?.props?.[key];
      if (entry?.visible === false) continue;
      const door = entry?.door,
        hinge = door && map.hinges.get(key);
      let { yaw, alpha } = prop;
      if (stage && door && hinge) {
        const elapsed = stage.tick - door.start;
        const span = Math.abs(hinge),
          step = mul(7951, 0x199);
        const swing = door.mode === "open" ? span : Math.min(span, elapsed * step);
        yaw += Math.sign(hinge) * (door.mode === "close" ? span - swing : swing);
        if (door.mode === "fade") {
          const faded = Math.max(0, elapsed - Math.ceil(span / step));
          if (faded) alpha = Math.max(0, (alpha ?? 31) - 3 * faded);
          if (!alpha && faded) continue;
        }
      }
      scenery(map.models.get(key), transform(entry?.position ?? prop, yaw), prop.scale, alpha);
    }
    // An arrival can open on a painted sky that ends just outside the original
    // picture. Measure the scenery once at that opening pose, even on a reload.
    let side = Infinity;
    if (tracked && mounted?.origin && zone.sky && !stage?.hideZone) {
      const { opening } = tracked;
      if (this.#backdrop?.opening !== opening) {
        const drawing = Uint32Array.from(words);
        for (let i = 0; i < drawing.length; ) {
          const op = drawing[i] ?? 0;
          if (op === MODEL_CONFIG) drawing.set(opening, i + 17);
          i += 1 + (op >>> 8);
        }
        const scenery = new Geometry().run({ drawing, models });
        this.#backdrop = { opening, side: backdropSide(scenery) };
      }
      side = this.#backdrop.side;
    }
    function drawCreature(a: FieldActor) {
      const creature = creatures.get(a);
      if (!creature) return;
      const { model, scale } = creature;
      const matrix = transform(a, a.yaw),
        size = { x: scale, y: scale, z: scale };
      if (visible(model.body, matrix, size) !== "inside") return;
      roots.set(a.id, words.length);
      placeModel(matrix, size);
      const action = model.actions[a.activity.motion ?? 0];
      const name = action?.name ?? "stand";
      const motion = model.motions.get(name);
      words.push(0x113, 0);
      const body = words.length;
      const prior = a.activity.transition;
      const before = prior && typeof prior.from === "number" && model.actions[prior.from];
      const previous = before && model.motions.get(before.name);
      const blend =
        prior && before && previous
          ? {
              motion: previous,
              time: motionTime(previous, prior.end - prior.start, before.rate, 0, prior.once),
              weight: blendWeight(tick - prior.end),
            }
          : undefined;
      draw(
        fade(model.body, a.opacity, a.body.kind === "npc" ? diffuse : undefined),
        0,
        0,
        motion,
        motion
          ? motionTime(
              motion,
              tick - a.activity.start,
              action?.rate ?? 409,
              a.body.kind === "npc" && !a.activity.named ? action?.start : 0,
              a.activity.once,
            )
          : 0,
        false,
        blend,
        model.clips.get(name),
      );
      if (!a.floating && a.body.kind === "npc") shade(a, Q);
      else if (!a.floating) {
        // The Visit guest uses unit shadow size when the replicated
        // monster has a model but no local species record.
        const base =
          a.body.kind === "monster" &&
          !a.body.missingData &&
          "shadow" in model &&
          typeof model.shadow === "number"
            ? model.shadow
            : Q;
        shade(shadowSource(models.get(body), model.slot, matrix, size, a), mul(base, scale * 15), a.opacity);
      }
    }
    const attached = cast
      .filter((c) => c.actor.parent)
      .sort((a, b) => (a.actor.parent?.order ?? 0) - (b.actor.parent?.order ?? 0));
    function children(slot: number, body: Uint8Array, opacity: number) {
      let joints: Map<string, number> | undefined;
      for (const { actor, model, motion, time, blend, clips } of attached) {
        const parent = actor.parent;
        if (parent?.slot !== slot || !parent.joint) continue;
        joints ??= attachments(body);
        const joint = joints.get(parent.joint);
        if (joint === undefined) continue;
        words.push(0x114, joint);
        draw(
          fade(model.body, Math.trunc((actor.alpha * opacity) / 31)),
          0,
          0,
          motion,
          time,
          false,
          blend,
          clips,
        );
      }
    }
    const follower = tracked?.follower;
    function drawCast(entry: (typeof cast)[number], origin: Point, yaw: number, tilt = 0) {
      const { slot, actor, model, size, motion, time, blend, clips } = entry;
      const matrix = transform(origin, yaw, tilt);
      placeModel(matrix, size);
      words.push(0x113, 0);
      const at = words.length;
      draw(fade(model.body, actor.alpha), 0, 0, motion, time, false, blend, clips);
      children(slot, model.body, actor.alpha);
      if (!actor.noShadow && actor.radius > 0)
        shade(shadowSource(models.get(at), model.slot, matrix, size, origin), actor.radius, actor.alpha);
    }
    const drawSprite = (point: Point, facing: number, path: string, role?: SceneActor, a?: FieldActor) => {
      const body = a?.body.kind === "npc" ? a.body : undefined;
      const sleeping = body?.sleepYaw !== undefined || path.endsWith("_s.spr");
      const opacity = Math.trunc(((a?.opacity ?? 31) * (role?.alpha ?? 31)) / 31);
      if (!opacity || !this.rom.paths.has(path)) return;
      const camera = tracked?.orbit ?? base;
      if (role?.attached != null) {
        const model = cast.find((c) => c.actor.object === role.attached);
        if (model) drawCast(model, spriteAttachment(point, camera), facing);
      }
      let sprite = this.#sprites.get(path);
      if (!sprite) {
        sprite = fieldSprite(this.rom.file(path));
        this.#sprites.set(path, sprite);
      }
      const yaw = (((facing - camera.yaw + (body?.sleepYaw ?? 0)) % 0x6488) + 0x6488) % 0x6488;
      const walking = role ? !!role.walk : a?.activity.kind === "walk";
      const action = sleeping ? "sleep" : walking ? "walk" : "stand";
      const elapsed =
        stage && role?.walk
          ? stage.tick - role.walk.start
          : a
            ? tick - a.activity.start
            : (stage?.tick ?? 0) - (role?.idle ?? 0);
      const pose = sprite.pose(yaw, action, elapsed, role?.walk?.rate ?? a?.activity.rate, body?.compact);
      if (!pose) return;
      const { width, height, pieces } = pose,
        scale = body?.compact ? 127 : 143;
      const top = transform({ ...point, y: point.y + height * scale }, 0);
      if (visible(height * scale, top, unit) !== "inside") return;
      if (a) roots.set(a.id, words.length);
      placeModel(top, unit);
      const pivot = Math.round(height * scale * (body?.compact ? 0.75 : 0.5));
      words.push(
        0x11,
        0x31c,
        0,
        -pivot,
        0,
        0x91a,
        ...(sleeping ? sleepingView(inverseView, yaw) : inverseView),
        0x31c,
        0,
        pivot,
        0,
        0x31c,
        (-width * scale) >> 1,
        0,
        0,
        0x31b,
        scale,
        -scale,
        scale,
      );
      add(PALETTES + palette, sprite.palette, path);
      for (const { x, y, w, h, pixels } of pieces) {
        add(image, pixels, `${path}/${pixels.byteOffset}`);
        words.push(
          NPC_PIECE,
          (image >> 3) | (sprite.format << 26) | 0x60000000 | (w << 20) | (h << 23),
          palette >> 4,
          0x3d0080c0 | (opacity << 16),
          spriteColour | (pose.flip ? 0x20000 : 0),
          x | (y << 16),
          (8 << w) | ((8 << h) << 16),
          width | (height << 16),
        );
        image += pixels.length;
      }
      palette += sprite.palette.length;
      words.push(0x112, 1);
      if (!a?.floating && !role?.noShadow) shade(point, role?.radius ?? Q, opacity);
    };
    // DrawNPC visits slots in order, interleaving models, sprites
    // and their shadows before field monsters.
    for (const a of actors) {
      if (halo && a.halo && a.halo !== true) {
        const size = { x: 266, y: 266, z: 266 };
        const matrix = transform(a.halo, a.halo.yaw);
        if (visible(halo.body, matrix, size) === "inside") {
          placeModel(matrix, size);
          words.push(0x113, 0);
          draw(halo.body, 0, 0);
        }
      }
      if (a.body.kind !== "npc") continue;
      const resident = residents.get(a.id);
      if (resident?.hidden || resident?.sprite) continue;
      // SetupEventActors exempts bound sprites (5) and borrowed models (4)
      // from the crowd mask. Explicit sprites draw in the next pass.
      if (stage?.hideResidents && resident?.kind !== (a.body.scale === undefined ? 5 : 4)) continue;
      const [x = a.x, y = a.y, z = a.z] = resident?.position ?? [];
      const point = { x, y, z };
      if (resident?.kind === 4) {
        // The NPC pass retains the contact shadow. Its borrowed model
        // and joint shadow are submitted later with the event objects.
        if (!a.floating) shade(point, Q);
        continue;
      }
      if (a.body.scale !== undefined) {
        drawCreature(a);
        continue;
      }
      const alternate = `data/ani/${a.body.style}_s.spr`;
      const path =
        a.body.sleepYaw !== undefined && this.rom.paths.has(alternate)
          ? alternate
          : `data/ani/${a.body.style}.spr`;
      drawSprite(point, resident?.rotation[1] ?? a.yaw, path, resident, a);
    }
    for (const actor of roles) {
      if (!actor.sprite || actor.hidden) continue;
      const [x = 0, y = 0, z = 0] = actor.position;
      // SetSpriteFacingInstantly drops the low byte. The attachment
      // reads this facing back from the sprite, not the motion track.
      const facing = (actor.rotation[1] ?? 0) & ~255;
      drawSprite({ x, y, z }, facing, `data/ani/${actor.sprite}`, actor);
    }
    const hero: [number, number] = [0, 0];
    for (const a of actors) if (a.body.kind === "monster") drawCreature(a);
    if (field.ship && ship) {
      // UpdateShip advances sway in binary angle units. Only the hull
      // follows the wave, leaving the camera and contact point level.
      const { scale, yaw, sway, aboard } = field.ship;
      const wave = Math.round(Q * Math.cos(((sway >> 4) * Math.PI) / 2048)) >> 4;
      const matrix = transform({ ...field.ship, y: field.ship.y + wave }, yaw);
      const size = { x: scale, y: scale, z: scale };
      if (aboard || visible(ship.body, matrix, size) === "inside") {
        if (aboard) {
          hero[0] = words.length;
          roots.set(leader.id, words.length);
        }
        placeModel(matrix, size);
        words.push(0x113, 0);
        draw(ship.body, 0, 0);
        if (aboard) hero[1] = words.length;
      }
      for (const { start, at } of field.ship.wake) {
        const model = waves?.[at ? 1 : 0];
        const action = model?.actions[0];
        if (!model || !action) continue;
        const motion = model.motions.values().next().value;
        const clips = model.clips.values().next().value;
        const duration = action.end - action.start;
        if (!motion || duration <= 0) continue;
        const age = Math.round((tick - start) * mul(7951, action.rate));
        const time = action.start + (at ? Math.min(duration, age) : age % duration);
        const point = at ?? field.ship;
        const size = at ? 200 : scale;
        root(point, point.yaw, { x: size, y: size, z: size });
        words.push(0x113, 0);
        draw(model.body, 0, 0, motion, time, false, undefined, clips);
      }
    }
    if (field.flight && train) {
      const { cars, sway, canLand } = field.flight;
      const wave = Math.round(Q * Math.cos(((sway >> 4) * Math.PI) / 2048)) >> 4;
      hero[0] = words.length;
      roots.set(leader.id, words.length);
      for (const [i, car] of cars.entries()) {
        root({ ...car, y: car.y + wave }, car.yaw, { x: 192, y: 192, z: 192 });
        words.push(0x113, 0);
        draw(train[i ? 1 : 0], 0, 0);
      }
      hero[1] = words.length;
      // The ground shadows use a stencil pass and a colour pass. Landing
      // eligibility changes their opacity, independently of the car sway.
      for (const [i, car] of cars.entries()) {
        const shadow = train[i ? 3 : 2];
        if (!shadow) continue;
        materials(shadow, (d, m) => d.setUint32(m + 16, d.getUint32(m + 16, true) & ~0x3f1f80f0, true));
        for (const pass of [0x8071, 0x3c0080f1]) {
          root({ ...car, y: -0x2ff7 }, car.yaw, { x: 150, y: 768, z: 150 });
          words.push(0x113, 0);
          const at = words.length;
          draw(shadow, 0, 0);
          const model = models.get(at);
          if (model) model.record.materials.polygon = pass | ((canLand ? 20 : 12) << 16);
        }
      }
    }
    for (const entry of cast) {
      if (entry.actor.parent || carried.has(entry.actor.object)) continue;
      const moving = follower?.object === entry.actor.object ? follower : undefined;
      drawCast(
        entry,
        moving ?? entry.position,
        moving?.yaw ?? entry.actor.rotation[1] ?? 0,
        entry.actor.rotation[0],
      );
    }
    // A public Hero has an independent set of textures and polygons.
    // The renderer uses it for depth sorting, interpolation and labels.
    const shared = actors.some((a) => a.body.kind === "ghost")
      ? textures.filter((t) => /^(shadow|s069|s023n2)\//.test(t.name))
      : [];
    const dressOrder = actors.toSorted(
      (a, b) => Number(a.id.startsWith("party/")) - Number(b.id.startsWith("party/")),
    );
    for (const member of dressOrder) {
      const party = member.id.startsWith("party/") ? Number(member.id.slice(6)) : -1;
      const slot = stage?.partySlots?.[party];
      const role = slot === undefined ? undefined : stage?.actors?.[slot];
      if (role?.hidden || (stage?.castOnly && party >= 0 && slot === undefined)) continue;
      const opacity = role ? Math.trunc(((member.opacity ?? 31) * role.alpha) / 31) : member.opacity;
      if (role && !opacity) continue;
      const a =
        follower && role?.object === follower.object
          ? { ...member, ...follower }
          : role?.placed || role?.facing
            ? {
                ...member,
                x: role.placed ? (role.position[0] ?? member.x) : member.x,
                y: role.placed ? (role.position[1] ?? member.y) : member.y,
                z: role.placed ? (role.position[2] ?? member.z) : member.z,
                yaw: role.rotation[1] ?? member.yaw,
              }
            : member;
      if (!("look" in a.body) || vehicle) continue;
      const { look } = a.body;
      const ghost = a.body.kind === "ghost";
      const imageBase = ghost ? bank.image : image;
      const paletteBase = ghost ? bank.palette : palette;
      const resolve = (action: string | number) => {
        const index = typeof action === "number" ? a.activity.motion : undefined;
        const key = JSON.stringify([look, action, index, imageBase, paletteBase, role?.tint]);
        let rig = this.#rigs.get(key);
        if (!rig) {
          rig = this.#looks.resolve(look, action, imageBase, paletteBase, index);
          if (role?.tint)
            for (const texture of rig.textures) {
              if (texture.start < PALETTES) continue;
              texture.bytes = tintPalette(texture.bytes, role.tint, false);
              texture.name += `/${role.tint}`;
            }
          if (this.#rigs.size >= 32) this.#rigs.clear();
          this.#rigs.set(key, rig);
        }
        return rig;
      };
      const rig = resolve(outfitAction(a.activity));
      const from = a.activity.transition?.from;
      const prior = typeof from === "string" ? resolve(from === "idle" ? "stand" : from) : undefined;
      if (!ghost)
        for (const t of rig.textures) {
          textures.push(t);
          if (t.start >= PALETTES) palette = (t.end - PALETTES + 31) & ~31;
          else image = t.end;
        }
      const { parts, slots, width, height } = rig;
      const spec = role && stage?.models?.[role.object];
      const archive = role?.clip && spec?.archives && this.#models?.scene(spec, parts.torso);
      const pose =
        role?.clip &&
        stage &&
        scenePose(archive, role, stage.tick, false, (name, age, once) => {
          const { motion, rate } = resolve(name);
          return { motion, time: motionTime(motion, age, rate ?? 409, 0, once) };
        });
      const motion = pose?.motion ?? rig.motion;
      const { time, blend } = pose?.motion
        ? pose
        : poseFor(a, rig, tick, prior, stage && role ? stage.tick - (role.idle ?? 0) - 1 : undefined);
      const scale = {
        x: Math.trunc(width * 0.065),
        y: Math.trunc(height * 0.065),
        z: Math.trunc(width * 0.065),
      };
      // DrawPartyMember clips the parent once for the whole outfit.
      if (
        a.id.startsWith("party/") &&
        !role &&
        !a.alwaysVisible &&
        visible(parts.torso, transform(a, a.yaw), scale) !== "inside"
      )
        continue;
      if (ghost) {
        words = [];
        models = new Map();
      } else {
        if (member === leader) hero[0] = words.length;
        roots.set(a.id, words.length);
      }
      root(a, a.yaw, scale);
      words.push(0x113, 0);
      const body = words.length;
      draw(fade(parts.torso, opacity), 1, 0, motion, time, false, blend);
      if (a.body.kind === "guest") visitors.set(Number(a.id.slice("party/".length)), id);
      const attach = (name: string) => {
        const slot = slots.get(name);
        if (slot === undefined) return false;
        words.push(0x114, slot);
        return true;
      };
      if (attach("head")) {
        const inverse = Math.round((Q * Q) / width),
          vertical = Math.round((Q * Q) / height);
        const head = height - ((height - Q) >> 1);
        words.push(0x31b, mul(inverse, head), mul(vertical, head), mul(inverse, head));
        draw(fade(parts.face, opacity), 1, 0);
        draw(fade(parts.hair, opacity), 1, 0);
        draw(fade(parts.helmet, opacity), 1, 0);
        if (parts.shield && attach("arm1L")) draw(fade(parts.shield, opacity), 1, 0);
        if (a.halo === true && halo && attach("head"))
          draw(role ? fade(halo.body, opacity) : halo.body, 0, 0);
        const category = rig.category;
        if (parts.weapon && category !== undefined && category < this.#weapons.getUint32(0, true)) {
          // Each weapon family has a resting position and an in-hand pose.
          const row = 24 + 68 * category;
          const part = this.#weapons.getInt32(row + 4, true);
          attach(part === 4 ? "arm1R" : "chest");
          const value = (i: number) => Math.trunc(Q * this.#weapons.getFloat32(row + 8 + 4 * i, true));
          const roll = turn(value(5)),
            yaw = turn(value(4)),
            pitch = turn(value(3));
          words.push(0x31c, value(0), value(1), value(2));
          if (roll.s || roll.c !== Q) words.push(0x91a, roll.c, roll.s, 0, -roll.s, roll.c, 0, 0, 0, Q);
          if (yaw.s || yaw.c !== Q) words.push(0x91a, yaw.c, 0, -yaw.s, 0, Q, 0, yaw.s, 0, yaw.c);
          if (pitch.s || pitch.c !== Q) words.push(0x91a, Q, 0, 0, 0, pitch.c, pitch.s, 0, -pitch.s, pitch.c);
          words.push(0x31b, inverse, vertical, inverse);
          draw(fade(parts.weapon, opacity), 1, 0);
        }
        if (role && slot !== undefined) children(slot, parts.torso, opacity ?? 31);
        if (a.wings && wings && attach("chest")) {
          const action = wings.actions[a.wings.flying ? 1 : 0];
          const motion = action && wings.motions.get(action.name);
          draw(
            role ? fade(wings.body, opacity) : wings.body,
            0,
            0,
            motion,
            motion ? motionTime(motion, (stage?.tick ?? tick) - a.wings.start, action.rate) : 0,
          );
        }
      }
      if (parts.legs) {
        root(a, a.yaw, scale);
        // A follower's first fade-in draw precedes sharing the torso's
        // evaluated joints with the lower body.
        const arriving =
          a.body.kind === "companion" &&
          a.opacity !== undefined &&
          (previous
            ? previous.place.id === place.id && !previous.actors.some((member) => member.id === a.id)
            : place.displayed?.arriving?.includes(a.id));
        if (arriving) draw(fade(parts.legs, opacity), 1, 0);
        else draw(fade(parts.legs, opacity), 0, 0, motion, time, false, blend);
      }
      if (!a.floating && !role?.noShadow) {
        // The other world places its shadow before its Hero is projected
        // into this view. Inverting the viewer’s camera rounds differently.
        const peer = a.body.kind === "ghost" ? a.body : undefined;
        const prior = peer && previous?.actors.find((p) => p.id === a.id);
        const cast = peer
          ? fieldShadows(
              camera(prior ?? a, peer.steering, zone.orbit, map, closeup(tick, peer.closeup), place.swayTicks)
                .config,
            ).sourcePoint
          : shadowSource;
        const source = cast(models.get(body), slots.get("waist"), transform(a, a.yaw), scale, a);
        const ladder = a.activity.ladder;
        const point = ladder?.ground === undefined ? source : { ...source, y: ladder.ground };
        shade(point, 3686, opacity, ladder?.alpha);
      }
      if (ghost) {
        ghosts.push({
          id: a.id,
          drawing: Uint32Array.from(words),
          models,
          textures: [...shared, ...rig.textures].sort((a, b) => a.start - b.start),
        });
        ({ words, models } = main);
      } else if (member === leader) hero[1] = words.length;
    }
    if (place.gathering && glint) {
      const size = { x: 266, y: 266, z: 266 };
      const motion = glint.motions.values().next().value;
      const clips = glint.clips.values().next().value;
      for (const { point, time } of gatheringTimes(place.gathering, glint, this.presentationSeed)) {
        const matrix = transform(point, 0);
        if (visible(glint.body, matrix, size) !== "inside") continue;
        placeModel(matrix, size);
        words.push(0x113, 0);
        draw(glint.body, 0, 0, motion, time, false, undefined, clips);
      }
    }
    // Switch to the orthographic field overlay. Sprite offsets stay local,
    // so the walking preview can reproject a prompt as its target moves.
    words.push(
      0x110,
      2,
      0xc17,
      Q,
      0,
      0,
      0,
      Q,
      0,
      0,
      0,
      Q,
      0,
      0,
      0,
      0x110,
      0,
      0x1016,
      32768,
      0,
      0,
      0,
      0,
      -43691,
      0,
      0,
      0,
      0,
      -Q,
      0,
      -4194304,
      4194304,
      0,
      4194304,
      0x110,
      2,
    );
    const overlay = (index: number, x: number, y: number, z: number, prompt?: Field["prompt"]) =>
      drawIcon(index, { x, y, z }, prompt);
    if (field.walkingEffect) {
      const { kind, start, repeated } = field.walkingEffect;
      const colour = kind === 0 ? 31 | (20 << 10) : kind === 3 ? 25 : 28 | (28 << 5);
      const age = tick - start + 1;
      const base = Number(repeated);
      // Overshoot on the rise is discarded before the return begins.
      const level =
        age <= 3
          ? base + (15 - base) * Math.min(1, (age * 33) / 83)
          : 15 - 14 * Math.min(1, ((age - 3) * 33) / 333);
      words.push(FADE, 0, colour, Math.trunc(level));
    }
    if (stage?.mark) {
      const { icon, view, point, x, y } = stage.mark;
      const at = view ? orbitCamera(view.target, view.orbit, view.roll, view.fov).config : config;
      const anchor = promptPosition(at, point, 0);
      if (anchor) {
        const left = icon >= 12 && icon <= 14 ? 6 : 12;
        overlay(icon, anchor.x + x - left, anchor.y + y - 76 + 24, 0);
      }
    }
    if (field.menu) overlay(45, 212, 40, -Q);
    const name = this.#names.get(place.id) ?? "";
    // The second screen still displays the markers from the preceding
    // field update. A cold start or warp has no map to carry forward.
    const minimap =
      last && previous && previous.place.floor?.instance === floor?.instance
        ? this.#minimap.show(previous, last, name)
        : this.#minimap.show(field, leader, name, true);
    const walk = fieldWalk(field, roots, minimap?.scale ?? 0);
    const prompt = field.prompt;
    if (prompt && typeof prompt.target !== "string") {
      const point = promptPosition(promptCamera, prompt.target, 0);
      if (point) overlay(promptIcon(prompt.icon), point.x - 12, point.y, 0, prompt);
    } else if (prompt && typeof prompt.target === "string") {
      const target = actors.find((a) => a.id === prompt.target),
        body = roots.get(prompt.target);
      if (target && body !== undefined) {
        const top = prompt.kind === 10 || prompt.kind === 13 ? 0x1800 : target.height;
        const height = target.y + top - (words[body + 49] ?? 0);
        const point = promptPosition(promptCamera, target, top);
        if (point && walk) walk.prompt = { body, height, sprite: words.length + 1 };
        if (point) overlay(promptIcon(prompt.icon), point.x - 12, point.y, 0, prompt);
      }
    }
    if (field.notice) {
      this.#notices ??= fieldNotices(this.rom);
      this.#notices(field.notice, words, add);
    }
    if (image > PALETTES || palette > 0x20000) throw Error("Field texture memory exhausted");
    textures.sort((a, b) => a.start - b.start);
    // Keep GPU bindings across poses that only move joints and the camera.
    if (
      textures.length !== this.#textures.length ||
      textures.some((t, i) => {
        const prior = this.#textures[i];
        return (
          t !== prior &&
          (!prior ||
            t.start !== prior.start ||
            t.bytes !== prior.bytes ||
            t.offset !== prior.offset ||
            t.end !== prior.end ||
            t.name !== prior.name)
        );
      })
    )
      this.#textures = textures;
    if ((stage ? zone.sky : place.sky) && map.light) {
      const outer = lighting?.background ?? map.sceneLight?.background ?? map.light.background ?? 0,
        inner = lighting?.inner ?? map.sceneLight?.inner ?? map.light.inner ?? 0;
      words.push(SKY, outer | (inner << 16), brightness, horizon(config, front) + map.light.offset);
    }
    if (place.weather && this.#weather) {
      const { start, sheltered } = place.weather;
      for (const tile of weatherTiles(this.#weather, config, tick - start, place.time, sheltered)) {
        words.push(...tile.config, 0xc19, ...tile.matrix, 0x31b, Q, Q, Q, 0x113, 0);
        const at = words.length;
        draw(fade(tile.layer.model, tile.layer.alpha === 31 ? undefined : tile.layer.alpha), 0, 0);
        const model = models.get(at);
        if (model) model.record.materials.polygon = tile.polygon;
      }
    }
    words.push(0x150, 1);
    for (const { data, matrix, scale } of margins) {
      placeModel(matrix, scale);
      words.push(0x113, 1);
      draw(data, 0, 8, undefined, 0, false, undefined, undefined, true);
    }
    return {
      drawing: Uint32Array.from(words),
      backdropSide: side,
      ship: field.ship?.aboard && field.menu ? promptPosition(config, field.ship, 0) : undefined,
      install,
      models,
      textures: this.#textures,
      roots,
      visitors,
      ghosts,
      hero,
      walk,
      minimap,
      name,
    };
  }
}

// Contacts acknowledge input one tick before the next picture. The client
// can refresh them on that tick without rebuilding any model or sprite.
export function fieldWalk(
  field: Field,
  roots: ReadonlyMap<string, number>,
  scale: number,
  prompt?: Walk["prompt"],
): Walk | undefined {
  const contact = field.contacts;
  if (!contact) return;
  const { pose, step, accepted, blockers, pieces, paused } = contact;
  return {
    blockers,
    pieces,
    camera: field.steering,
    scale,
    companions: (contact.followers ?? []).flatMap((id) => {
      const at = roots.get(id);
      return at !== undefined ? [at] : [];
    }),
    pose: [
      pose.x,
      pose.y,
      pose.z,
      pose.yaw,
      pose.target,
      pose.speed,
      Number(pose.moving),
      Number(step),
      accepted,
    ],
    ...(paused && { paused: true }),
    ...(prompt && { prompt }),
  };
}
