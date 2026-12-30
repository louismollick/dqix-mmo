import { expect, test } from "bun:test";
import type { SoundMessage } from "@dqix/sound/messages";
import { ArtReader } from "@dqix/wire/art";
import type { BattleFact } from "@dqix/wire/battle-events";
import { MODEL_CONFIG, SKY } from "@dqix/wire/commands";
import { BITS, COLOURS, formatOf, heightOf, PALETTES, widthOf } from "@dqix/wire/ghost";
import { FRAME_MS } from "@dqix/wire/messages";
import { MODEL, type ModelRecord, readModel } from "@dqix/wire/model";
import { type Drawing, ModelResources } from "@dqix/wire/model/drawing";
import { TextureReader, type Textures, textureBytes } from "@dqix/wire/textures";
import { area } from "@dqix/world/field/trip";
import { required } from "@dqix/world/records";
import { alone } from "@dqix/world/room";
import { importCard } from "@dqix/world/save";
import { BattleAssets } from "../../client/src/game/battle/assets.ts";
import { BattlePlayer } from "../../client/src/game/battle/player.ts";
import { BattleScene } from "../../client/src/game/battle/scene.ts";
import { sky } from "../../client/src/game/battle/stage.ts";
import { battleViewport, pick, projectTarget } from "../../client/src/game/battle/targets.ts";
import { BattleTimeline } from "../../client/src/game/battle/timeline.ts";
import { GameSound } from "../../client/src/game/game-sound.ts";
import { Geometry } from "../../client/src/render/geometry.ts";
import { battlePrompt, type Command, submitTurn } from "../src/battle.ts";
import { BattleEvents } from "../src/battle-events.ts";
import { type Console, loadProgram } from "../src/console.ts";
import { Soundtrack } from "../src/next/music.ts";
import { shownBy } from "../src/picture.ts";
import { firstPrompt } from "./encounter.ts";
import { roomBattle } from "./rooms/sound-fight.ts";
import { loadRules } from "./rooms/strides.ts";

const { DQIX_ROM = "", DQIX_BASE_SAVE, DQIX_QUESTS } = process.env;
const trial = test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE || !DQIX_QUESTS);
const word = (c: Console, at: number) => c.view.getUint32(at, true);

function observe(charge = false, single = false) {
  let events: BattleEvents | undefined;
  const facts: BattleFact[] = [];
  let tick = 0;
  const { c, save, entry, fieldPlayer } = firstPrompt(loadProgram(DQIX_ROM, ""), (c) => {
    if (single)
      for (let slot = 0; slot < 4; slot++) {
        const member = word(c, word(c, 0x020f33e0 + slot * 4) + 0x150);
        if (member) c.view.setUint8(member + 0x2f4, c.view.getUint8(member + 0x2f4) & ~4);
      }
    if (events) facts.push(...events.read(tick++));
    else events = new BattleEvents(c);
    if (charge)
      for (let slot = 0; slot < 4; slot++) {
        const stats = word(c, word(c, 0x020f33e0 + slot * 4) + 0x138);
        if (stats) c.view.setUint8(stats + 0x3b, c.view.getUint8(stats + 0x3b) | 8);
      }
    events.begin();
  });
  const reader = events;
  if (!reader) throw Error("Missing observation");
  facts.push(...reader.read(tick++));
  const prompt = battlePrompt(c);
  if (!prompt) throw Error("Missing turn");
  expect(facts[0]?.kind).toBe("begin");
  const step = (run: () => void) => {
    reader.begin();
    run();
    const batch = reader.read(tick++);
    facts.push(...batch);
    return batch;
  };
  for (let i = 0; i < 12; i++) step(() => c.frame({ buttons: 0 }));
  return { c, save, entry, fieldPlayer, step, prompt, facts, currentTick: () => tick - 1 };
}

trial(
  "the original reports a joint action once, with every participant in order",
  () => {
    const { c, prompt, step, facts } = observe(true);
    const choice = prompt.coOp[1];
    if (!choice) throw Error("Missing joint action");
    const commands = prompt.order.map(
      (member): Command => (member === 3 ? { member, kind: "coup", target: 192 } : { member, kind: "coup" }),
    );
    const turn = submitTurn(c, prompt, { commands, coOp: { id: choice.id } });
    if (!("input" in turn)) throw Error(turn.reason);
    step(() => c.frame(turn.input));
    for (let i = 0; i < 4000 && !battlePrompt(c); i++) step(() => c.frame({ buttons: 0 }));
    const joint = facts.filter((f) => f.kind === "act" && f.actors.length > 1);
    expect(joint).toHaveLength(1);
    expect(joint[0]).toMatchObject({ actors: prompt.order });
    expect(facts.map((f) => f.seq)).toEqual(facts.map((_, i) => i));
  },
  60000,
);

trial(
  "a reinforcement keeps its identity when the target list changes",
  () => {
    const { c, step, prompt, facts } = observe();
    const moves = word(c, word(c, 0x020f33e0 + 192 * 4) + 0x148) + 0x18;
    for (let i = 0; i < 6; i++) c.view.setUint16(moves + 2 * i, 0xf2, true);
    const commands = prompt.order.map((member): Command => ({ member, kind: "defend" }));
    const result = submitTurn(c, prompt, { commands });
    if (!("input" in result)) throw Error(result.reason);
    step(() => c.frame(result.input));
    for (let i = 0; i < 4000 && !battlePrompt(c); i++) step(() => c.frame({ buttons: 0 }));
    const next = battlePrompt(c);
    const joins = facts.filter((f) => f.kind === "summon");
    expect(joins).toHaveLength(1);
    const actor = joins[0]?.actor;
    if (!actor) throw Error("Missing reinforcement");
    expect(actor.id).toBeGreaterThan(199);
    expect(next?.enemies.map((e) => e.id)).toContain(actor.slot);
  },
  60000,
);

trial(
  "pointing at an enemy on either screen submits the combatant the original hits",
  () => {
    const { c, step, prompt, facts, currentTick } = observe();
    const player = new BattlePlayer();
    for (const fact of facts) player.accept(fact);
    const state = player.state;
    if (!state) throw Error("Missing formation");
    const scene = new BattleScene(c.models.program.rom);
    const offered = prompt.enemies.map((enemy) => enemy.id);
    const pieces = scene.frame(state, currentTick());
    let picked: number | undefined;
    for (const viewport of [battleViewport(390, 844), battleViewport(1280, 720)]) {
      const targets = pieces.flatMap(({ actor, drawing }) => {
        if (!actor || !offered.includes(actor.slot)) return [];
        const target = projectTarget(new Geometry().run(drawing), actor, viewport);
        return target ? [target] : [];
      });
      expect(targets.length).toBe(offered.length);
      for (const target of targets) {
        const id = pick(targets, target.x, target.y, offered);
        expect(id).toBe(target.slot);
        if (id === offered[1]) picked = id;
      }
    }
    if (picked === undefined) throw Error("No second target");
    const target = picked;
    const commands = prompt.order.map(
      (member): Command => (member === 2 ? { member, kind: "attack", target } : { member, kind: "defend" }),
    );
    const result = submitTurn(c, prompt, { commands });
    if (!("input" in result)) throw Error(result.reason);
    step(() => c.frame(result.input));
    for (let i = 0; i < 4000 && !battlePrompt(c); i++) step(() => c.frame({ buttons: 0 }));
    const hit = facts.find((f) => f.kind === "hit" && f.source === 2 && f.target >= 192);
    expect(hit).toMatchObject({ intended: target, target });
  },
  60000,
);

test.skipIf(!DQIX_ROM)(
  "every battle map resolves its authored layers and lighting in every period",
  () => {
    const { rom } = loadProgram(DQIX_ROM, "");
    const assets = new BattleAssets(rom);
    let count = 0;
    for (const path of rom.paths.keys()) {
      const map = /^data\/map\/(B\d\dM\d\d)\.amdj$/.exec(path)?.[1];
      if (!map) continue;
      for (let period = 0; period < 4; period++) {
        const { light, pieces } = assets.stage(map, period);
        expect(pieces.length).toBeGreaterThan(0);
        expect(light.fog.density.length).toBe(8);
        expect(
          [
            light.outer,
            light.inner,
            light.ambient,
            light.edge,
            light.diffuse,
            light.fog.offset,
            ...light.lights,
          ].every(Number.isInteger),
        ).toBe(true);
      }
      count++;
    }
    expect(count).toBeGreaterThan(0);
  },
  60000,
);

// The original packs everything into shared banks. Each local piece binds its
// own bank, so compare the referenced bytes in place of the two addresses.
function meshes(drawing: Drawing, textures: Textures) {
  return new Geometry().run(drawing).meshes.flatMap((draw) => {
    if (!draw) return [];
    const { image, palette, ...mesh } = draw;
    const format = formatOf(image);
    if (format === 5) throw Error("Compressed textures need a second bank");
    const length = (widthOf(image) * heightOf(image) * (BITS[format] ?? 0)) >> 3;
    const colours = PALETTES + (palette << (format === 2 ? 3 : 4));
    return [
      {
        ...mesh,
        params: image >>> 16,
        dots: textureBytes(textures, (image & 65535) * 8, length),
        colours: textureBytes(textures, colours, 2 * (COLOURS[format] ?? 0)),
      },
    ];
  });
}

trial(
  "the command camera, stage lights and enemy idle time match after the opening orbit",
  () => {
    const { c, facts, step, currentTick } = observe();
    const player = new BattlePlayer();
    for (const fact of facts) player.accept(fact);
    const state = player.state;
    if (!state?.lineup) throw Error("Missing command line-up");
    const scene = new BattleScene(c.models.program.rom);
    const art = new ArtReader(c.models.program.rom);
    const models = new ModelResources(art);
    const textures = new TextureReader(art);
    const map = c.models.program.rom.paths.get(`data/map/${state.map}.amdj`);
    const enemy = state.actors.find((a) => a.slot >= 192)?.rig;
    if (!enemy || !("file" in enemy)) throw Error("Missing enemy rig");
    for (let i = 0; i < 240; i++) step(() => c.frame({ buttons: 0 }));
    for (let i = 0; i < 6; i++) {
      step(() => c.frame({ buttons: 0 }));
      const tick = currentTick();
      const { drawing: original, bindings = [] } = shownBy(c, tick);
      const configs: Uint32Array<ArrayBuffer>[] = [];
      const timing = (record: ModelRecord) =>
        [record.joints, record.materials].map((source) => source.clips.map(({ time }) => time));
      const times: ReturnType<typeof timing>[] = [];
      const idle: number[][] = [];
      const sky: Uint32Array<ArrayBuffer>[] = [];
      let at = 0;
      for (let i = 0; i < original.length; ) {
        const command = original[i] ?? 0;
        if (command === MODEL_CONFIG) at = i;
        if (command === SKY) sky.push(original.slice(i, i + 4));
        if ((command & 255) === MODEL) {
          const handles = new Set<number>();
          const enemies = new Set<number>();
          const record = readModel(original, i, (id, ref) => {
            if (ref.file === map) handles.add(id);
            if (ref.file === enemy.file) enemies.add(id);
          });
          if (enemies.has(record.model) || handles.has(record.model) || record.single)
            configs.push(original.slice(at, i));
          if (enemies.has(record.model)) idle.push(record.joints.clips.map((clip) => clip.time));
          if (handles.has(record.model)) {
            times.push(timing(record));
          }
        }
        i += 1 + (command >>> 8);
      }
      const local = scene.frame(state, tick);
      const reference = meshes(
        { drawing: original, models: models.resolve(original) },
        bindings.map((b) => textures.resolve(b)),
      );
      expect(reference.length).toBeGreaterThan(0);
      expect(local.flatMap(({ drawing }) => meshes(drawing, drawing.textures))).toEqual(reference);
      const stage = scene.lighting;
      if (!stage) throw Error("No stage");
      const firstActor = local.findIndex((x) => x.actor);
      expect(configs.length).toBeGreaterThan(0);
      const layers = local.slice(0, firstActor);
      expect(idle.length).toBeGreaterThan(0);
      expect(
        local
          .filter(({ actor }) => actor && actor.slot >= 192)
          .flatMap(({ drawing }) =>
            Array.from(drawing.models.values(), ({ record }) => record.joints.clips.map((clip) => clip.time)),
          ),
      ).toEqual(idle);
      expect(
        local.flatMap(({ drawing }) =>
          Array.from(drawing.models.keys(), (at) => drawing.drawing.slice(0, at)),
        ),
      ).toEqual(configs);
      expect(layers.flatMap((x) => Array.from(x.drawing.models.values(), (m) => timing(m.record)))).toEqual(
        times,
      );
      expect(stage.sky ? [local.at(-1)?.drawing.drawing.slice(-4)] : []).toEqual(sky);
      expect(stage.fog.color).toBe(word(c, 0x04000358));
      expect(stage.fog.offset).toBe(word(c, 0x0400035c) & 32767);
      expect(stage.fog.density).toEqual(new Uint32Array(c.memory.buffer, 0x04000360, 8).slice());
    }
  },
  60000,
);

trial("the sky spans the same area when it reuses an actor's drawing slot", () => {
  const { c, facts, currentTick } = observe();
  const player = new BattlePlayer();
  for (const fact of facts) player.accept(fact);
  if (!player.state) throw Error("Missing battle");
  const scene = new BattleScene(c.models.program.rom);
  const actor = scene.frame(player.state, currentTick() + 10).find((p) => p.actor);
  if (!actor || !scene.lighting) throw Error("Missing actor or stage lighting");
  const gradient = sky(scene.lighting, Array.from(actor.drawing.drawing.slice(1, 29)));
  const reused = new Geometry();
  reused.run(actor.drawing);
  const vertices = (geometry: Geometry) => {
    const { positions, vertexCount } = geometry.run(gradient);
    return positions.slice(0, 4 * vertexCount);
  };
  expect(vertices(reused)).toEqual(vertices(new Geometry()));
});

trial(
  "entrance order and opening shot draw once and survive a seek between camera updates",
  () => {
    const { c, facts } = observe();
    const scene = new BattleScene(c.models.program.rom);
    const cameras = new Set<string>();
    const orbit = facts.find((f) => f.kind === "orbit");
    if (!orbit) throw Error("Missing opening orbit");
    const tick = orbit.tick + 31;
    for (let shot = 0; shot < 3; shot++) {
      const draws: string[] = [];
      const player = new BattlePlayer(undefined, (_, count, reason) => {
        draws.push(reason);
        if (reason === "shuffle") return count - 1;
        if (reason === "party") return 0;
        expect(count).toBe(3);
        return shot;
      });
      for (const fact of facts) {
        if (fact.tick > tick) break;
        player.accept(fact);
      }
      const state = player.state;
      if (!state?.orbit) throw Error("Lost opening orbit");
      const first = scene.frame(state, tick);
      const camera = first[0]?.drawing.drawing.slice(1, 29);
      if (!camera) throw Error("Missing map camera");
      cameras.add(camera.join());
      const party = state.actors.filter((actor) => actor.slot < 4);
      expect(first.flatMap((p) => p.actor?.id ?? [])).toEqual(party.map((actor) => actor.id));
      const saved = structuredClone(state);
      scene.frame(state, tick + 10);
      expect(scene.frame(state, tick)[0]?.drawing.drawing.slice(1, 29)).toEqual(camera);
      expect(scene.frame(saved, tick)[0]?.drawing.drawing.slice(1, 29)).toEqual(camera);
      const leader = party[0];
      if (!leader) throw Error("Missing leader");
      const depth = (at: number) =>
        scene.frame(state, at).find((p) => p.actor?.id === leader.id)?.drawing.drawing[50];
      const before = depth(tick);
      expect(before).toBeDefined();
      player.accept({ kind: "rows", back: leader.backRow ? 0 : 1 << leader.slot, tick, seq: state.next });
      expect(depth(tick)).toBe(before);
      expect(depth(tick + 1)).not.toBe(before);
      const enemies = state.actors.filter((actor) => actor.slot >= 192);
      expect(draws).toEqual([
        ...Array(Math.floor(enemies.length / 2)).fill("shuffle"),
        "orbit",
        ...Array(party.length > 1 ? party.length : 0).fill("party"),
      ]);
    }
    expect(cameras.size).toBe(3);
  },
  60000,
);

test.skipIf(!DQIX_ROM)("binding a battle shadow leaves the source archive unchanged", () => {
  const { rom } = loadProgram(DQIX_ROM, "");
  const archive = rom.file("data/bin/icon.nsarc");
  const original = new Uint8Array(archive);
  const assets = new BattleAssets(rom);
  assets.shadow(0, 20);
  assets.shadow(1, 21);
  expect(archive.every((byte, i) => byte === original[i])).toBe(true);
});

// Keep the same allocation from contact through the return to the field.
// Only a prepare may rebind a rotating slot to a different player.
function voices(field: number) {
  const ids = new Map([[field, 0]]);
  return (original: SoundMessage[], heard: SoundMessage[]) => {
    const started = new Set<number>();
    expect(heard).toHaveLength(original.length);
    for (const [i, m] of original.entries()) {
      if (m.type !== "prepare") continue;
      const start = heard[i];
      if (start?.type !== "prepare") throw Error("Missing voice");
      if (m.archive === "bgm") expect(start.player).toBe(1);
      else expect(start.player).toBeGreaterThan(1);
      expect(started.has(start.player)).toBeFalse();
      started.add(start.player);
      ids.set(m.player, start.player);
    }
    expect(heard).toEqual(
      original.map((m) => ("player" in m ? { ...m, player: required(ids.get(m.player)) } : m)),
    );
  };
}
for (const mode of ["single", "double", "defend"] as const)
  test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE || !DQIX_QUESTS || !process.env.DQIX_STORY_TRIAL)(
    `ordinary battle sounds, ${mode} against the original`,
    () => {
      const { c, save, step, prompt, facts, currentTick, entry, fieldPlayer } = observe(
        false,
        mode === "single",
      );
      const { data, loaded } = loadRules(DQIX_ROM);
      const { hero } = importCard(save);
      const trip = required(loaded.field.open(hero, { seed: 1, hi: 2, lo: 3 }) ?? undefined);
      const room = alone("a", hero.seal(), trip);
      const here = area(data, hero.map);
      const scene = new BattleScene(data.rom);
      const messages: SoundMessage[] = [];
      const sound = new GameSound(data.rom, (m) => messages.push(...m));
      const timeline = new BattleTimeline(
        () => scene,
        (e) => sound.impact(e),
      );
      const track = new Soundtrack(data);
      sound.frame(0, required(track.update(required(room.seats[0]), here, false, 0)));
      messages.length = 0;
      const { contact, win, back } = roomBattle(room, data, loaded.field);
      const compare = voices(fieldPlayer);
      sound.frame(0, required(track.update(contact, here, false, 1000)));
      expect(entry.length).toBeGreaterThan(0);
      compare(entry, messages.splice(0));
      function show(batch: BattleFact[]) {
        const now = (currentTick() + 0.1) * FRAME_MS;
        timeline.receive(batch, now);
        timeline.advance(now);
        sound.frame(now);
      }
      timeline.receive(facts, 0);
      timeline.advance((currentTick() + 0.1) * FRAME_MS);
      let hitRequests = 0,
        resultRequests = 0;
      const victory: SoundMessage[][] = [],
        exit: SoundMessage[][] = [];
      for (let round = 0; round < (mode === "defend" ? 3 : 1); round++) {
        const turn = round ? required(battlePrompt(c) ?? undefined) : prompt;
        const commands = turn.order.map(
          (member): Command =>
            mode === "defend" ? { member, kind: "defend" } : { member, kind: "attack", target: 192 },
        );
        const result = submitTurn(c, turn, { commands });
        if (!("input" in result)) throw Error(result.reason);
        show(step(() => c.frame(result.input)));
        for (let i = 0; i < 1700 && !battlePrompt(c); i++) {
          const batch = step(() => c.frame({ buttons: i > 600 && i % 20 < 4 ? 1 : 0 }));
          show(batch);
          const original = c.sound.messages;
          if (batch.some((f) => f.kind === "hit")) {
            hitRequests += messages.length;
            compare(original, messages.splice(0));
          } else expect(messages).toEqual([]);
          if (mode === "defend") continue;
          if (
            (!victory.length && hitRequests === 20 && original[0]?.type === "stop") ||
            (victory.length > 0 && victory.length < 21)
          )
            victory.push(original.slice());
          if (
            exit.length ||
            (victory.length && original[0]?.type === "unload" && original[0].archive === "se_btl")
          )
            exit.push(original.slice());
          if (exit.length === 7) break;
        }
      }
      expect(hitRequests).toBe(mode === "defend" ? 35 : 20);
      // The room commits a round in one step. Compare the song changes
      // from its own reward and exit updates against the two native windows.
      if (mode !== "defend") {
        expect(victory).toHaveLength(21);
        expect(exit).toHaveLength(7);
        let frame = currentTick();
        for (const [seat, window] of [
          [win, victory],
          [back, exit],
        ] as const) {
          const score = required(track.update(seat, here, false, required(win.music?.battle?.victory)));
          for (const [i, reference] of window.entries()) {
            sound.frame((++frame + 0.1) * FRAME_MS, i === 0 ? score : undefined);
            resultRequests += messages.length;
            compare(reference, messages.splice(0));
          }
        }
        expect(resultRequests).toBe(15);
      }
      const reconnect = new BattleTimeline(
        () => scene,
        (e) => sound.impact(e),
      );
      reconnect.receive(facts, 0);
      reconnect.advance((currentTick() + 1) * FRAME_MS);
      expect(messages).toEqual([]);
    },
    60000,
  );
