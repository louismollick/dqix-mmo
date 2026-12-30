import { readProgram } from "@dqix/rom/program";
import type { Rom } from "@dqix/rom/rom";
import { string } from "@dqix/rom/strings";
import { unfold } from "@dqix/rom/unfold";
import { type Piece, terrain } from "@dqix/rom/walk";
import { regions } from "../battle/entry.ts";
import { grottoTables } from "../battle/grotto.ts";
import { required } from "../battle/types.ts";
import { archive } from "../field/archive.ts";
import { collision, pieces } from "../field/collision.ts";
import { distribution, sample } from "../field/loot.ts";
import { mapList, zone as readZone } from "../field/map.ts";
import type { Member } from "../hero.ts";
import { localized, rows } from "../tables.ts";
import type { grottoEntry } from "./entry.ts";
import type { readMap } from "./maps.ts";

type Exports = Record<
  (typeof grottoEntry)[number] | "_ZN9GameState11GetInstanceEv",
  (...xs: number[]) => number
> & { memory: WebAssembly.Memory };
export type Reward =
  | { kind: "regular"; quality?: number; seed?: number }
  | { kind: "legacy"; id: number; level: number };
function integer(n: number, lo: number, hi: number) {
  if (!Number.isInteger(n) || n < lo || n > hi) throw RangeError("Invalid grotto parameter");
  return n;
}
function placements(rom: Rom, environment: number) {
  const file = required(required(unfold(rom.file(`data/map/Z0${environment}M01.ambl`))[1])()[0]);
  const script = Buffer.from(file),
    pool = script.readUInt32LE(4);
  const tiles = [];
  for (const { op, arg } of rows(script)) {
    if (op !== 126) continue;
    const tile = Buffer.alloc(16);
    tile.writeUInt16LE(arg(0));
    for (let j = 0; j < 9; j++) tile[2 + j] = arg(2 + j);
    script.copy(tile, 11, pool + arg(1), pool + arg(1) + 5);
    tiles.push(tile);
  }
  return Buffer.concat(tiles);
}

function levelLabel(rom: Rom, language: number) {
  const table = Buffer.from(localized(rom, "data/bin/strstd", language, "nat"));
  const count = table.readUInt16LE(0) & 4095;
  for (let i = 0; i < count; i++) {
    const at = 4 + 8 * i;
    if (table.readUInt32LE(at) !== 1011) continue;
    const start = 4 + count * 8 + table.readUInt32LE(at + 4);
    return table.subarray(start, table.indexOf(0, start) + 1);
  }
  throw Error("Missing level label");
}

// All linked functions are synchronous. The instance holds immutable ROM
// tables and scratch only. Each operation writes its inputs, including RNG.
export function generation(rom: Rom, code: WebAssembly.Module, language = 1) {
  const data = Buffer.from(localized(rom, "data/tmap/tdata", language, "pac"));
  const list = mapList(rom),
    boss = grottoTables(rom);
  const loot = distribution(
    required(archive(rom, "data/scenario/treasure.nsarc").find((f) => f.name === "randTD.bin")).read(),
  );
  const tiles = Array.from({ length: 5 }, (_, i) => {
    const map = `Z0${i + 1}M01`,
      path = `data/map/${map}.amdj`;
    const zone = readZone(rom, list, map),
      meshes = collision(rom, zone);
    // GetBMDJStructByIndex follows the prepended groups, including the
    // models without collision. Preserve these holes in the index.
    const models = archive(rom, path)
      .filter((f) => f.name.endsWith(".bmdj"))
      .reverse()
      .map((f) => {
        const group = required(zone.groups.find((g) => f.name.includes(g.name)));
        return meshes.find((m) => m.group === group.id)?.member;
      });
    return { map, models, file: required(rom.paths.get(path)), placement: placements(rom, i + 1) };
  });
  const encounters = new Map<number, number[]>();
  const file = required(required(unfold(rom.file("data/prm/encmons.bin"))[0])()[0]);
  for (const { op, args, arg } of rows(file)) {
    if (op !== 102 || arg(0) < 40101 || arg(0) > 40512) continue;
    if (arg(1)) throw Error("Conditional floor monsters");
    encounters.set(
      arg(0),
      args
        .slice(2)
        .flatMap((word) => [word >>> 16, word & 65535])
        .filter(Boolean),
    );
  }
  const resources = 0x100000,
    table = 0x105000,
    label = 0x108000,
    detail = 0x109000,
    active = 0x10a000;
  const generator = 0x10b000,
    layout = 0x10c000,
    grid = layout + 256,
    features = 0x10d000,
    models = 0x10e000,
    positions = 0x114000,
    zone = 0x110000;
  const object = 0x112000,
    member = 0x113000;
  const env: Record<string, (...args: number[]) => number | undefined> = {
    _Z16GetGameResourcesv: () => resources,
    func_0200fb08: () => language,
    _Z13GetGameString11eGameString: (id) => {
      if (id !== 1011) throw Error("Missing map string");
      return label;
    },
    // The field overlay is already represented by the supplied tables.
    func_020a1df8: () => undefined,
    func_020a1e54: () => undefined,
  };
  for (const { name } of WebAssembly.Module.imports(code))
    env[name] ??= () => {
      throw Error(`Unexpected grotto dependency ${name}`);
    };
  const g = new WebAssembly.Instance(code, { env }).exports as Exports;
  const m = Buffer.from(g.memory.buffer);
  const main = required(readProgram(rom).find((x) => x.name === "main"));
  const [, base, end, at] = required(regions[0]);
  m.set(main.bytes.subarray(base - main.base, end - main.base), at);
  const state = at + 0x20eef30 - base;
  const G = g._ZN9GameState11GetInstanceEv(),
    info = g._ZN9GameState15GetGrottoStructEv(G);
  m.set(data, table);
  m.set(levelLabel(rom, language), label);
  m.writeUInt32LE(table + 4, resources + 0x448c);
  m.writeUInt32LE(table, G + 0x63e0);
  m.writeUInt32LE(object, G + 8);
  m.writeUInt32LE(0, G + 0x3ac);
  m.writeUInt32LE(0x100, object);
  m.writeUInt32LE(member, object + 0x150);
  // The linked tile builder only follows the next pointer in each model.
  m.writeUInt32LE(models, zone + 0x41c);
  m.writeUInt32LE(positions, zone + 0x420);
  for (let i = 0; i < 17; i++) m.writeUInt32LE(models + (i + 1) * 88, models + i * 88 + 84);
  const ahead = Array.from({ length: 7 }, (_, i) => ({
    hi: m.readInt16LE(at + 0x7074 + 4 * i),
    lo: m.readInt16LE(at + 0x7076 + 4 * i),
    x: m.readInt8(at + 0x7056 + 2 * i),
    z: m.readInt8(at + 0x7057 + 2 * i),
  }));
  const name = (p: number) => m.toString("latin1", p, m.indexOf(0, p)).replaceAll("<1>", "'");
  function entrance(location: number) {
    let p = data.readUInt32LE(36) + 2;
    integer(location, 1, data.readUInt16LE(p - 2));
    for (let i = 1; i < location; i++) p += 20 + data.readUInt16LE(p + 2);
    const a = p + 4,
      b = a + data.readUInt16LE(p + 2);
    return {
      image: data.toString("latin1", a, b),
      map: data.readUInt32LE(b),
      point: { x: data.readInt32LE(b + 4), y: data.readInt32LE(b + 8), z: data.readInt32LE(b + 12) },
    };
  }
  function reward(hero: Member, cycles: bigint, request: Reward, clearedLevel?: number) {
    for (let j = 0; j < 13; j++) m.writeUInt16LE(required(hero.levels[j]), member + 0x16c + j * 2);
    m.set(hero.revocations, member + 0x186);
    m[info + 9] = clearedLevel === undefined ? 0 : 2;
    m[info + 7] = clearedLevel ?? 0;
    m.writeUInt32LE(Number(((cycles + 64n) >> 6n) & 65535n), state);
    if (request.kind === "regular")
      g._ZN19TreasureMapMetadata24InitialiseAsNonLegacyMapEji(
        detail,
        request.quality ?? 0,
        request.seed ?? 0,
      );
    else g._ZN19TreasureMapMetadata25InitialiseAsLegacyBossMapEjj(detail, request.id, request.level);
    return { bytes: Array.from(m.subarray(detail, detail + 28)), random: m.readUInt32LE(state) };
  }
  function populateRegular(seed: number, quality: number) {
    g._ZN23DetailedTreasureMapData14RegularMapData8PopulateEth(
      detail,
      integer(seed, 0, 65535),
      integer(quality, 2, 248),
    );
  }
  function questDetails(seed: number, quality: number) {
    populateRegular(seed, quality);
    return {
      environment: m.readUInt8(detail + 4),
      prefix: m.readUInt8(detail + 22),
      suffix: m.readUInt8(detail + 23),
      localeRank: m.readUInt8(detail + 24),
    };
  }
  function regular(seed: number, quality: number) {
    populateRegular(seed, quality);
    return {
      seed,
      quality,
      environment: m.readUInt8(detail + 4),
      floors: m.readUInt8(detail + 5),
      rank: m.readUInt8(detail + 6),
      boss: m.readUInt8(detail + 7),
      monster: m.readUInt16LE(detail + 8),
      level: m.readUInt8(detail + 25),
      name: name(detail + 27),
      title: name(detail + 99),
      popup: name(detail + 163),
      random: m.readUInt32LE(state),
    };
  }
  function legacy(id: number, level: number, turns: number) {
    m.fill(0, detail, detail + 452);
    g._ZN23DetailedTreasureMapData17LegacyBossMapData8PopulateEhht(
      detail,
      integer(id, 1, 13),
      integer(level, 1, 99),
      integer(turns, 0, 999),
    );
    return {
      id,
      level,
      turns,
      monster: m.readUInt16LE(detail + 2),
      name: name(detail + 112),
      title: name(detail + 248),
      popup: name(detail + 312),
    };
  }
  function mapLabel(map: ReturnType<typeof readMap>) {
    // The menu keeps markup and splits the name from its localized level.
    if (map.kind === "regular") {
      populateRegular(map.seed, map.quality);
      return {
        name: string(m, detail + 27),
        level: string(m, detail + 91),
        rank: m.readUInt8(detail + 25),
        bossId: m.readUInt8(detail + 7),
      };
    }
    legacy(map.boss, map.level, map.turns);
    return {
      name: string(m, detail + 112),
      level: string(m, detail + 240),
      rank: map.level,
      bossId: map.boss,
    };
  }
  function floor(seed: number, number: number) {
    integer(number, 1, 16);
    m[info + 108] = 8;
    m.writeUInt16LE(integer(seed, 0, 65535), info + 134);
    m.fill(0, layout, layout + 140);
    m.writeUInt32LE(grid, layout);
    m.writeUInt32LE(grid + 256, layout + 4);
    m.writeUInt32LE(generator, active + 0x254);
    const width = g._ZN17ActiveGrottoClass27CalculateAndStoreFloorWidthEi(active, number);
    const height = g._ZN17ActiveGrottoClass28CalculateAndStoreFloorHeightEi(active, number);
    g._ZN17ActiveGrottoClass17CalculateFloorMapEiiiP8FloorMap(active, number, width, height, layout);
    const tile = (p: number) => ({ x: m.readUInt8(layout + p), z: m.readUInt8(layout + p + 1) });
    const stairs = (p: number, t: number) => ({
      ...tile(t),
      point: {
        x: m.readInt32LE(layout + p),
        y: m.readInt32LE(layout + p + 4),
        z: m.readInt32LE(layout + p + 8),
      },
      yaw: m.readInt32LE(layout + p + 12),
    });
    return {
      number,
      width,
      height,
      up: stairs(56, 16),
      down: stairs(108, 18),
      cells: Array.from(m.subarray(grid, grid + 256)),
      adjacency: Array.from(m.subarray(grid + 256, grid + 512)),
      chests: Array.from({ length: m.readUInt32LE(layout + 136) }, (_, i) => tile(124 + 2 * i)),
      random: m.readUInt32LE(state),
    };
  }
  function populate(map: ReturnType<typeof regular>, number: number, seconds: number) {
    integer(number, 1, map.floors);
    const result = floor(map.seed, number);
    m[info + 6] = map.rank;
    const rank = g._ZNK17ActiveGrottoClass19GetFloorMonsterRankEi(active, number);
    const script = 40000 + map.environment * 100 + rank;
    const monsters = [...required(encounters.get(script)), 0x26, 0x27, 0x28];
    const tile = required(tiles[map.environment - 1]);
    m.writeUInt32LE(features + 64, features + 48);
    m.writeUInt32LE(tile.placement.length / 16, features + 52);
    m.set(tile.placement, features + 64);
    m.fill(0, positions, positions + 256 * 72);
    g.BuildGrottoTileMap_02019728(zone, number, features, 0, layout);
    function place({ x, z }: { x: number; z: number }, stairs: boolean) {
      if (stairs) m.writeUInt32LE(map.seed, state);
      const facing = g._Z39GenerateGrottoObjectPositionOrientationPviiPiS0_PK24TileFeaturePlacementDatab(
        zone,
        x,
        z,
        zone + 4,
        zone + 8,
        0,
        +stairs,
      );
      const adj = required(result.adjacency[x + 16 * z]);
      const listed = m.subarray(at + 0x6e44, at + 0x6e44 + 15).includes(adj);
      const y = map.environment !== 2 ? 0 : stairs ? (listed ? 0x666 : 0) : listed ? 0 : -0x4cc;
      return {
        x,
        z,
        point: { x: m.readInt32LE(zone + 4), y, z: m.readInt32LE(zone + 8) },
        yaw: required((stairs ? [0x3243, 0x1921, 0, 0x4b65] : [0x3244, 0x1922, 0, 0x4b66])[facing]),
      };
    }
    const up = place(result.up, true),
      down = place(result.down, true);
    const pieces: Piece[] = [];
    for (let i = 0; i < 256; i++) {
      const p = positions + 72 * i;
      const member = tile.models[(m.readUInt32LE(p) - models) / 88];
      if (member !== undefined)
        pieces.push([
          member,
          0,
          m.readInt32LE(p + 60),
          0,
          m.readInt32LE(p + 68),
          m.readInt32LE(p + 56),
          0,
          tile.file,
          i,
        ]);
    }
    pieces.push([required(tile.models[4]), 0, up.point.x, 0, up.point.z, up.yaw, 0, tile.file, 256]);
    // Place every box before drawing ranks. The clock joins the seed
    // only for contents. Even a previously opened box consumes its roll.
    m.writeUInt32LE(map.seed + number, state);
    const random = { seed: (map.seed + number + seconds) >>> 0 };
    const chests = result.chests
      .map((c) => place(c, false))
      .map((c) => {
        const rank = g._ZN17ActiveGrottoClass18RandomizeChestRankEi(active, number);
        return { ...c, rank, loot: sample(loot, rank, random) };
      });
    return {
      ...result,
      up,
      down,
      chests,
      rank,
      script,
      monsters,
      random: random.seed,
      pieces,
      asset: tile.map,
    };
  }
  function ground(asset: string, tiles?: Piece[]) {
    return terrain(rom, asset, tiles ?? pieces(collision(rom, readZone(rom, list, asset)), 0));
  }
  return {
    mapLabel,
    unknown: string(main.bytes, 0x020ef6ca - main.base),
    hiddenRate: string(main.bytes, 0x020ef6d3 - main.base),
    regular,
    questDetails,
    legacy,
    reward,
    entrance,
    floor,
    populate,
    boss,
    ahead,
    maps: list.maps,
    ground,
  };
}
export type Generation = ReturnType<typeof generation>;
