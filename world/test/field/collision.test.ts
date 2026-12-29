import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { homedir } from "node:os";
import { join } from "node:path";
import { latin1, type Rom } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";
import { type Piece, type Point, type Pose, resolve, STEP, step, stickYaw, terrain } from "@dqix/rom/walk";
import { archive } from "../../src/field/archive.ts";
import { collision, ledges, pieces, snap } from "../../src/field/collision.ts";
import { companion, walkCompanion } from "../../src/field/follow.ts";
import { mapList, zone } from "../../src/field/map.ts";
import { readSpecies, type Species } from "../../src/field/monsters.ts";
import { focus } from "../../src/field/prompts.ts";
import { fieldStep } from "../../src/field/roam.ts";
import { changeArea, sceneStep } from "../../src/field/scene.ts";
import { graph, readPaths } from "../../src/field/spawn.ts";
import { area, arrive, ground, readPlaces } from "../../src/field/trip.ts";
import { Hero, slotSize } from "../../src/hero.ts";
import { field } from "../kit/items.ts";
import { counterStory, program, ready, state } from "../kit/reference.ts";
import { restore } from "../restore.ts";

const save = process.env.DQIX_BASE_SAVE;
const heap = 0x800000,
  scene = heap + 0x100,
  ctx = scene + 0x6c,
  arc = heap + 0x3100,
  slots = heap + 0x4000,
  data = heap + 0x10000,
  raw = 0x1000000;
const live = 0x020fb3f0,
  object = data + 512;

// Use the reference archive, script, placement, mesh and collision routines.
// Only model drawing and the asynchronous file queue are omitted.
function reference(c: ReturnType<typeof ready>, rom: Rom) {
  const g = c.game as typeof c.game & {
    _ZN13SafeAllocator11CreateTypeAEPvj(heap: number, start: number, size: number): void;
    _ZN13SafeAllocator5ResetEv(heap: number): void;
    _ZN15LightingManager11GetInstanceEv(): number;
    RunZoneFeatureScript_0201e1d0(data: number, length: number, context: number, heap: number): void;
    _ZN10NarcHandle10InitializeEPKcPKh(handle: number, signature: number, file: number): number;
    _ZNK10NarcHandle14GetFileByIndexEj(handle: number, index: number): number;
    _ZN10NarcHandle7DestroyEv(handle: number): number;
    _ZN6Zone3D13func_02014900EPKvjPN12ZoneFeatures13Opcode64EntryE(
      zone: number,
      script: number,
      size: number,
      placement: number,
    ): number;
    func_0201f144(group: number, i: number): number;
    func_02015134(scene: number, slot: number, entry: number): number;
    func_020177d4(scene: number, group: number, heap: number): void;
    func_020181fc(scene: number): void;
    GetGroundHeight_02018fbc(scene: number, position: number): number;
    UpdateGameObjectCollision_ov017_0219344c(
      obj: number,
      wall: number,
      prev: number,
      steps: number,
      npc: number,
      obstacle: number,
    ): number;
  };
  const { memory: m, view: v } = c;
  const w = (p: number) => v.getInt32(p, true),
    h = (p: number) => v.getInt16(p, true),
    set = (p: number, n: number) => v.setInt32(p, n, true);
  const name = (p: number) => latin1(m.subarray(p, m.indexOf(0, p)));
  const light = g._ZN15LightingManager11GetInstanceEv();
  const hero = w(state + 8 + 4 * w(state + 0x3ac)),
    body = m.slice(hero, hero + 0x200);
  g._ZN13SafeAllocator11CreateTypeAEPvj(heap, heap + 0x30000, 0x500000);
  function load(map: string, id: number, phase: number) {
    m.fill(0, scene, data);
    g._ZN13SafeAllocator5ResetEv(heap);
    set(scene + 0x68, heap);
    set(light + 0x98, phase);
    const feature = archive(rom, `data/map/${map}.ambl`)
      .find((f) => f.name.endsWith(".bmbl"))
      ?.read();
    if (!feature) throw Error(map);
    m.set(feature, data);
    g.RunZoneFeatureScript_0201e1d0(data, feature.length, ctx, heap);
    let slot = slots;
    const sources = new Map<number, { member: number; path: string }>();
    for (const key of rom.paths.has(`data/map/${map}.amdj`) ? [map] : [`${map}a`, `${map}b`]) {
      const path = `data/map/${key}.amdj`,
        files = archive(rom, path);
      m.set(rom.file(path), raw);
      if (!g._ZN10NarcHandle10InitializeEPKcPKh(arc, 0x20ef13a, raw)) throw Error(path);
      for (const f of files) {
        if (!f.name.endsWith(".bmdj")) continue;
        for (let i = 0; i < w(ctx + 4); i++) {
          const placement = w(ctx) + 88 * i;
          if (!f.name.includes(name(placement + 16))) continue;
          const script = g._ZNK10NarcHandle14GetFileByIndexEj(arc, f.index);
          if (!g._ZN6Zone3D13func_02014900EPKvjPN12ZoneFeatures13Opcode64EntryE(scene, script, 0, placement))
            throw Error(f.name);
          const group = w(scene + 0x41c);
          set(group + 64, slot);
          for (let j = 0; j < w(group + 8); j++, slot += 24) {
            if (slot + 24 > data) throw Error("Resource overflow");
            const entry = g.func_0201f144(group + 4, j),
              file = w(entry + 4);
            if (m[file + 3] !== 65) continue;
            if (!g.func_02015134(scene, slot, entry)) throw Error(name(file));
            if (!w(slot + 4)) continue;
            const member = files.find((f) => f.name === name(file).replace(/\.imd$/i, ".col2"));
            if (!member) throw Error(name(file));
            sources.set(slot, { member: member.index, path });
          }
          g.func_020177d4(scene, group, heap);
        }
      }
      if (!g._ZN10NarcHandle7DestroyEv(arc)) throw Error(path);
    }
    g.func_020181fc(scene);
    // The overlay reads its list from the active zone singleton. Test bare
    // terrain separately from the interactive chests of the boot save.
    set(live + 0x824, w(scene + 0x824));
    set(live + 0x82c, w(scene + 0x82c));
    m[live + 0x477] = 0;
    v.setUint16(live, id, true);
    const result: Piece[] = [];
    for (let i = 0; i < w(scene + 0x82c); i++) {
      const e = w(w(scene + 0x824) + 4 * i),
        source = sources.get(w(e + 36));
      if (!source) throw Error(map);
      let flags = h(e + 2);
      for (let p = w(e + 40); p; p = w(p + 40)) flags |= h(p + 2) & 4;
      const row: Piece = [source.member, 0, w(e + 8), w(e + 12), w(e + 16), h(e + 6), flags];
      const file = rom.paths.get(source.path);
      if (file !== undefined && source.path !== `data/map/${map}.amdj`) row.push(file);
      result.push(row);
    }
    return result;
  }
  function contact(previous: Point | null, next: Point, shape?: Species["body"]) {
    m.set(body, object);
    if (shape) {
      v.setInt16(object, 32, true);
      v.setInt16(object + 4, 112, true);
      set(object + 0x64, shape.radius);
      set(object + 0x68, shape.height);
    }
    for (const [at, p] of [
      [data, previous ?? next],
      [object + 68, next],
    ] as const) {
      set(at, p.x);
      set(at + 4, p.y);
      set(at + 8, p.z);
    }
    m.fill(0, object + 0x114, object + 0x11c);
    g.UpdateGameObjectCollision_ov017_0219344c(object, +!!previous, previous ? data : 0, +!!previous, 0, 0);
    const wall =
      v.getUint8(object + 0xe0) & 64 ? [w(object + 0x108), w(object + 0x10c), w(object + 0x110)] : [];
    return [
      w(object + 68),
      w(object + 72),
      w(object + 76),
      w(object + 0x114) >>> 0,
      w(object + 0x118) >>> 0,
      h(object + 0xac),
      ...wall,
    ];
  }
  function height(p: Point) {
    set(data, p.x);
    set(data + 4, p.y);
    set(data + 8, p.z);
    return g.GetGroundHeight_02018fbc(live, data);
  }
  return { load, contact, height };
}

test.skipIf(!save || !process.env.DQIX_ROM)(
  "all map meshes at all times and single steps at spawns, exits, doors and cupboards",
  () => {
    if (!save) throw Error("Missing field save");
    const p = program(),
      ref = reference(ready(p, readFileSync(save)), p.rom),
      list = mapList(p.rom),
      paths = readPaths(p.rom);
    const species = [...readSpecies(p.rom).values()];
    let probe = 0;
    const offsets = ledges(p.rom, p.modules);
    const result = (hit: ReturnType<typeof resolve>) => {
      if (!hit) throw Error("No contact");
      const n = hit.wallNormal;
      return [
        hit.x,
        hit.y,
        hit.z,
        ...(hit.surface ?? [0, 0]),
        hit.drop ? 81 : 0,
        ...(n ? [n.x, n.y, n.z] : []),
      ];
    };
    for (const [map, id] of list.authored) {
      const z = zone(p.rom, list, map),
        meshes = collision(p.rom, z);
      for (let phase = 3; phase >= 0; phase--)
        expect(pieces(meshes, phase), `${map} phase ${phase}`).toEqual(ref.load(map, id, phase));
      if (!meshes.length) continue;
      const geom = { ...terrain(p.rom, map, pieces(meshes, 0)), ledges: offsets };
      const points = [
        z.start.point,
        ...z.exits.map((e) => e.center),
        ...z.features
          .filter((f) => f.data.type === "door" || f.data.type === "cupboard")
          .map((f) => f.center),
      ];
      for (const pt of [...points, ...graph(paths(map)).nodes.map((n) => n.point)]) {
        expect(snap(geom, pt), `${map} ${JSON.stringify(pt)}`).toBe(ref.height(pt));
      }
      for (const point of points) {
        const previous = { ...point, yaw: 0, target: 0, moving: false, speed: 0 };
        for (const [dx, dz] of [
          [0, 0],
          [0, STEP],
          [0, -STEP],
          [STEP, 0],
          [-STEP, 0],
        ] as const) {
          const next = { x: point.x + dx, y: point.y, z: point.z + dz };
          const actual = resolve(geom, next, [], previous, 0, undefined);
          expect(result(actual), `${map} at ${JSON.stringify(next)}`).toEqual(ref.contact(previous, next));
          const monster = species[probe++ % species.length];
          if (!monster) throw Error("Missing monster");
          // Roaming monsters don't supply a fallback. Also probe the
          // same shape with a previous position to exercise corner stops.
          for (const prior of [null, previous]) {
            const hit = resolve(geom, next, [], prior, 0, undefined, next.y, true, monster.body);
            expect(
              result(hit),
              `${map} ${probe} ${JSON.stringify(monster.body)} at ${JSON.stringify(next)}`,
            ).toEqual(ref.contact(prior, next, monster.body));
          }
        }
      }
    }
  },
  30000,
);

type Route = Point & { frame: number; id: number; stick: number; inputs: number[] };

const party = process.env.DQIX_PARTY_SAVES;
test.skipIf(!party || !process.env.DQIX_ROM)(
  "continuous terrain walks from both recordings match MoveFieldPartyMember every update",
  () => {
    if (!party) throw Error("Missing field save");
    const p = program(),
      c = ready(p, readFileSync(join(party, "p1.sav"))),
      g = c.game as typeof c.game & {
        g_keyManager: WebAssembly.Global<"i32">;
        ResetFollowTrail_02039d24(member: number): void;
        MoveFieldPartyMember_ov017_0218e210(index: number, collision: number): void;
      };
    for (let i = 0; i < 60; i++) c.frame({ buttons: 0 });
    if (!c.fieldStep) c.frame({ buttons: 0 });
    const ref = reference(c, p.rom),
      list = mapList(p.rom),
      offsets = ledges(p.rom, p.modules);
    const { view: v, memory: m } = c,
      w = (at: number) => v.getInt32(at, true),
      h = (at: number) => v.getInt16(at, true),
      set = (at: number, n: number) => v.setInt32(at, n, true);
    const leader = w(state + 8 + 4 * w(state + 0x3ac)),
      resources = w(state),
      follower = w(state + 20),
      clean = m.slice(leader, leader + 0x300),
      other = m.slice(follower, follower + 0x300);
    expect(m[follower + 0x1c8]).toBe(h(leader + 4));
    // Compare the movement phase in isolation. No NPCs, pots, chests or prompt
    // phase on either side. Directions from the two movies are already world-relative.
    m[live + 0x476] = 0;
    set(w(state + 0x3b0) + 112, 0);
    set(resources, w(resources) | 0x100);
    set(g.g_keyManager.value, 128);
    for (const movie of [1, 2]) {
      const file = join(homedir(), ".local/share/dqix-mmo-next/fixtures/field", `walk${movie}.json`);
      const routes: Route[] = JSON.parse(readFileSync(file, "utf8"));
      let updates = 0;
      for (const { frame, id, x, y, z, stick, inputs } of routes) {
        const map = list.maps.get(id);
        if (!map) throw Error("Missing route map");
        const meshes = pieces(collision(p.rom, zone(p.rom, list, map)), 0);
        expect(meshes).toEqual(ref.load(map, id, 0));
        const geom = { ...terrain(p.rom, map, meshes), exits: [], prompts: [], ledges: offsets };
        const yaw = stickYaw(stick);
        let pose: Pose = { x, y, z, yaw, target: yaw, moving: true, speed: STEP / 2 };
        let member = companion({ ...pose, moving: false, speed: 0 });
        for (const [object, body, position] of [
          [leader, clean, pose],
          [follower, other, member.pose],
        ] as const) {
          m.set(body, object);
          set(object + 68, x);
          set(object + 72, y);
          set(object + 76, z);
          set(object + 84, yaw);
          v.setInt16(object + 174, yaw, true);
          v.setInt16(object + 178, position.speed, true);
          m[object + 190] = m[object + 192] = Number(position.moving);
        }
        g.ResetFollowTrail_02039d24(follower);
        for (const [tick, input] of inputs.entries()) {
          set(g.gInput.value + 56, stickYaw(input) + 1);
          // Enabling control on landing is deferred until the next movement phase.
          if (m[leader + 0x253]) m[leader + 0x252] = 1;
          g.MoveFieldPartyMember_ov017_0218e210(h(leader + 4), 1);
          pose = step(pose, 128, geom, [], 0, input);
          g.MoveFieldPartyMember_ov017_0218e210(h(follower + 4), 1);
          walkCompanion(member, pose, geom, false);
          for (const [body, at] of [
            [pose, leader],
            [member.pose, follower],
          ] as const)
            expect(
              [
                body.x,
                body.y,
                body.z,
                body.yaw,
                body.target,
                body.speed,
                Number(body.moving),
                body.fall ?? 0,
              ],
              `${map} movie ${movie} from ${frame} + ${tick} object ${h(at + 4)}`,
            ).toEqual([
              w(at + 68),
              w(at + 72),
              w(at + 76),
              w(at + 84),
              h(at + 174),
              h(at + 178),
              v.getUint8(at + 190),
              h(at + 172),
            ]);
          if (tick % 67 === 0) member = JSON.parse(JSON.stringify(member));
          updates++;
        }
      }
      expect(updates).toBe(movie === 1 ? 106194 : 107785);
    }
  },
  60000,
);

test.skipIf(!process.env.DQIX_ROM || !process.env.DQIX_CARTRIDGE)(
  "sailing from moorings through collisions and shore prompts",
  () => {
    const { p, c } = field(),
      { view: v, memory: m } = c;
    const g = c.game as typeof c.game & {
      InitShip_020a75a0(at: number): void;
      SetFacingInstantly_02033874(at: number, yaw: number): void;
      UpdateShip_020a75ec(at: number): void;
      UpdateGameObjectCollisionAtCurrentPosition_ov017_02193428(at: number, walls: number): void;
      func_020a7ce0(at: number): void;
      func_020a7d74(at: number, map: number, kind: number): number;
      _ZNK9GameState12GetTickCountEv(state: number): number;
    };
    const places = readPlaces(p.rom, p.modules),
      sea = area(places, 10000),
      ref = reference(c, p.rom);
    ref.load(sea.name, sea.id, 0);
    // Unload the residents of the boot map before taking quick saves at sea.
    m.fill(0, 0x21075f4 + 12, 0x21075f4 + 12 + 32 * 4);
    const at = object,
      map = data,
      kind = data + 4;
    const w = (p: number) => v.getInt32(p, true),
      put = (p: number, n: number) => v.setInt32(p, n, true),
      short = (p: number, n: number) => v.setInt16(p, n, true);
    const ticks = g._ZNK9GameState12GetTickCountEv(state);
    let geom: ReturnType<typeof ground> | undefined,
      landings = 0,
      collisions = 0,
      steps = 0;
    for (const [name] of places.list.authored) {
      for (const f of zone(p.rom, places.list, name).features) {
        if (f.data.type !== "mooring" || !f.data.landing) continue;
        const { point, yaw } = f.data.landing;
        const heading = (yaw + 38604) % 25736;
        g.InitShip_020a75a0(at);
        short(at + 0xb0, 0xc9);
        short(at + 0xb4, 0x106);
        short(at + 0xb6, 10);
        m[at + 0xe0] = 0;
        put(at, w(at) & ~0x180);
        for (const a of [live + 0x2774, at + 0x44, at + 0x144]) {
          put(a, point.x);
          put(a + 4, point.y);
          put(a + 8, point.z);
        }
        put(live + 0x2780, yaw);
        put(live + 0x2794, 10000);
        m[live + 0x2788] = 1;
        g.SetFacingInstantly_02033874(at, yaw);
        short(at + 0xb2, 0);
        m[at + 0xbe] = 0;
        const start = p.writeQuickSave(m);
        if (!start) throw Error("No card");
        const hero = Hero.read(start.subarray(slotSize));
        let trip = arrive(hero, places, sea, {
          random: { seed: 15 },
          field: { hi: 68, lo: 73 },
          clock: { index: 1, seconds: 37 },
          tick: 23,
          cooldown: 1,
          repel: null,
        });
        geom ??= ground(hero, places, sea, trip);
        for (let i = 0; i < 100; i++) {
          g.UpdateShip_020a75ec(at);
          m[at + 0xbe] = 1;
          short(at + 0xae, heading);
          put(live + 0x2780, heading);
          put(at + 0x134, 1);
          g.UpdateGameObjectCollisionAtCurrentPosition_ov017_02193428(at, 1);
          g.func_020a7ce0(at);
          const land = g.func_020a7d74(at, map, kind);
          fieldStep(
            hero,
            places,
            sea,
            trip,
            geom,
            { yaw: heading },
            { ticks, ms: 33, trueMs: 33, stamp: i * 33 },
            new Set(),
          );
          if (!trip.ship) throw Error("Missing voyage");
          const { pose, pushes } = trip.ship;
          expect(
            [
              pose.x,
              pose.y,
              pose.z,
              pose.yaw,
              pose.speed,
              pushes,
              hero.seaSteps,
              trip.pending?.kind === "shore" ? trip.pending.map : null,
            ],
            String(steps),
          ).toEqual([
            w(at + 68),
            w(at + 72),
            w(at + 76),
            w(at + 84),
            v.getInt16(at + 178, true),
            w(at + 0x138),
            w(live + 0x2794),
            land ? (w(kind) === 1 ? 0x76c : w(map)) : null,
          ]);
          expect(pose.surface).toEqual([w(at + 0x114) >>> 0, w(at + 0x118) >>> 0]);
          if ((m[at + 0xe0] ?? 0) & 64) collisions++;
          steps++;
          if (land) {
            landings++;
            break;
          }
          if (i === 20) trip = restore(trip);
        }
        if (!hero.position) throw Error("Missing quick position");
        hero.setPosition({ ...trip.leader, facing: hero.position.facing });
        start.set(hero.seal(), slotSize);
        const end = p.writeQuickSave(m);
        if (!end) throw Error("No card");
        expect(Buffer.compare(start, end)).toBe(0);
      }
    }
    expect([landings, collisions, steps]).toEqual([145, 6753, 13031]);
  },
);

test.skipIf(!process.env.DQIX_ROM || !process.env.DQIX_CARTRIDGE || !process.env.DQIX_STORY_TRIAL)(
  "landing, boarding and returning to sea at every mooring",
  () => {
    const { p, c } = field(),
      { view: v, memory: m } = c;
    const g = c.game as typeof c.game & {
      InitShip_020a75a0(at: number): void;
      RunMapListScript_0201c724(id: number, out: number, script: number, length: number): void;
      PlaceShipOnZoneEntry_020a6aac(resources: number, map: number, previous: number): void;
      func_ov017_02198618(resources: number): void;
      func_ov017_02199360(resources: number): void;
      ResetInteractionPrompt_ov017_0219a674(prompt: number): void;
    };
    const places = readPlaces(p.rom, p.modules),
      sea = area(places, 10000),
      ref = reference(c, p.rom);
    const list = unfold(p.rom.file("data/map/maplist9.bin"))[0]?.()[0];
    if (!list) throw Error("Missing map script");
    const w = (p: number) => v.getInt32(p, true),
      put = (p: number, n: number) => v.setInt32(p, n, true),
      h = (p: number) => v.getInt16(p, true);
    const resources = w(state),
      prompt = resources + 0x36b4,
      leader = w(state + 8 + w(state + 0x3ac) * 4);
    const story = { ...counterStory(p, "M03D0"), rows: [] },
      now = { year: 2009, month: 1, day: 1, hour: 0, minute: 0 };
    const xyz = (p: number) => ({ x: w(p), y: w(p + 4), z: w(p + 8) });
    const ship = () => ({
      map: v.getUint16(live + 0x2786, true),
      feature: h(live + 0x2784),
      point: xyz(live + 0x2774),
      yaw: w(live + 0x2780),
      atSea: !!m[live + 0x2788],
    });
    let boarded = 0,
      landed = 0;
    for (const [name, id] of places.list.authored) {
      const ports = zone(p.rom, places.list, name).features.filter((f) => f.data.type === "mooring");
      if (!ports.length) continue;
      const room = area(places, id);
      ref.load(name, id, 0);
      put(live + 0x6c + 0x3c + 10 * 4, w(ctx + 0x3c + 10 * 4));
      m.set(list, raw);
      g.RunMapListScript_0201c724(id, live + 12, raw, list.length);
      expect(places.list.origins.get(id)).toEqual({ x: w(live + 0x44), z: w(live + 0x48) });
      g.InitShip_020a75a0(object);
      put(state + 0x32c, object);
      for (const f of ports) {
        if (f.data.type !== "mooring" || !f.data.landing) throw Error("Missing ship coordinates");
        const { point } = f.data.landing;
        put(live + 0x2774, point.x + 23);
        put(live + 0x2778, point.y);
        put(live + 0x277c, point.z - 79);
        m[live + 0x2788] = 1;
        const start = p.writeQuickSave(m);
        if (!start) throw Error("Missing card");
        const hero = Hero.read(start.subarray(slotSize));
        hero.map = sea.id;
        let trip = arrive(hero, places, sea, {
          random: { seed: 15 },
          field: { hi: 68, lo: 73 },
          clock: { index: 1, seconds: 37 },
          tick: 23,
          cooldown: 1,
          repel: null,
        });
        trip.pending = { kind: "shore", map: id };
        const decline = restore(trip);
        sceneStep(hero, places, sea, decline, story, { type: "shipReply", accept: false }, now);
        expect(decline.pending).toBeNull();
        expect(hero.ship.atSea).toBeTrue();
        trip = restore(trip);
        sceneStep(hero, places, sea, trip, story, { type: "shipReply", accept: true }, now);
        changeArea(hero, places, room, trip, story, now);
        g.PlaceShipOnZoneEntry_020a6aac(resources, id, sea.id);
        expect(hero.ship).toEqual(ship());
        const { x, y, z, yaw } = trip.leader;
        expect({ x, y, z, yaw }).toEqual({ ...xyz(leader + 68), yaw: w(leader + 84) });
        landed++;
        // Stand at each mooring, even when a different one was nearest.
        v.setInt16(live + 0x2784, f.data.id, true);
        hero.moveShip({ map: id, feature: f.data.id, x: point.x, z: point.z });
        Object.assign(trip.leader, f.center);
        put(leader + 68, f.center.x);
        put(leader + 72, f.center.y);
        put(leader + 76, f.center.z);
        g.ResetInteractionPrompt_ov017_0219a674(prompt);
        g.func_ov017_02198618(resources);
        const action = focus(hero, trip, room.layout, undefined, []);
        expect(action?.kind === "board" ? action.index : null).toEqual(
          m[prompt] === 11 ? (w(prompt + 8) - w(ctx + 36)) / 116 : null,
        );
        if (action?.kind !== "board") continue;
        trip.pending = action;
        trip = restore(trip);
        sceneStep(hero, places, room, trip, story, { type: "interact" }, now);
        g.func_ov017_02199360(resources);
        expect(hero.ship).toEqual(ship());
        trip = restore(trip);
        changeArea(hero, places, sea, trip, story, now);
        expect(trip.ship?.previous).toEqual(ship().point);
        if (!boarded) {
          hero.flags.set(0x2b);
          const geom = ground(hero, places, sea, trip);
          fieldStep(
            hero,
            places,
            sea,
            trip,
            geom,
            { yaw: null, examine: true },
            { ticks: 2, ms: 33, trueMs: 33, stamp: 1 },
            new Set(),
          );
          expect(trip.pending).toEqual({ kind: "cabin" });
          trip = restore(trip);
          sceneStep(hero, places, sea, trip, story, { type: "shipReply", accept: true }, now);
          changeArea(hero, places, area(places, 0x170c), trip, story, now);
          expect(trip.ship).toBeNull();
          expect(hero.ship.atSea).toBeTrue();
        }
        boarded++;
      }
    }
    expect([boarded, landed]).toEqual([204, 204]);
  },
);
