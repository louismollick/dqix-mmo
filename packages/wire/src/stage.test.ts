import { expect, test } from "bun:test";
import { cameraCue, followPoint, sceneView } from "./scene-camera.ts";
import { applyStage, foldStage, type SceneCue, type SceneStage, stageChange } from "./stage.ts";

function cue(command: number, ...args: (string | number)[]): SceneCue {
  return { command, args, participants: [] };
}

test("camera tracks take their first step on issue and resume through interruptions", () => {
  const setup = [
    cue(300),
    cue(303, 0, 1, 2),
    cue(310, 0, 3, 7),
    cue(532, 12),
    cue(304, 4, 0, 3, 10, 1, 2, 4),
    cue(311, 1, 3, 9, 4),
    cue(580, 18, 3),
  ];
  let stage: SceneStage | undefined;
  for (let tick = 0; tick <= 4; tick++) {
    const snapshot = JSON.parse(JSON.stringify(stage ?? null)) ?? undefined;
    const before = JSON.stringify(stage);
    const next = foldStage(stage, tick, tick ? [] : setup);
    expect(JSON.stringify(stage)).toBe(before);
    expect(applyStage(snapshot, stageChange(next, snapshot))).toEqual(next);
    const view = sceneView(next.camera, tick);
    const age = Math.min(tick + 1, 4);
    expect(view?.target.x).toBe(10240 * age);
    expect(view?.orbit.x).toBe(1024 * age);
    expect(view?.fov).toBe(12 + 2 * Math.min(age, 3));
    stage = next;
  }
  const borrowed = foldStage(stage, 5, [cue(572, 4, "a", "b"), cue(327, 2), cue(532, 22)]);
  expect(borrowed.camera?.bones?.slot).toBe(4);
  const restored = foldStage(JSON.parse(JSON.stringify(borrowed)), 6, [cue(531)]);
  expect(restored.camera).toEqual(stage?.camera);
  expect(sceneView(restored.camera, 6)?.roll).toBe(0);
});

test("a paired move starts target and orbit together and survives a mid-turn reconnect", () => {
  for (const direction of [[], [0], [1]]) {
    const setup = [cue(303, 1, 2, 3), cue(310, 5.75, 1, 6), cue(305, 5, 6, 7, 8), cue(311, 6, 2, 8, 8)];
    const start = foldStage(undefined, 0, setup);
    const paired = cue(322, 6, 7, 9, 1, 3, 10, 5, ...direction);
    const separate = [cue(305, 6, 7, 9, 5), cue(311, 1, 3, 10, 5, ...direction)];
    let stage = start;
    let control = start;
    for (let tick = 1; tick <= 8; tick++) {
      const previous: SceneStage = JSON.parse(JSON.stringify(stage));
      stage = foldStage(previous, tick, tick === 2 ? [paired] : []);
      control = foldStage(control, tick, tick === 2 ? separate : []);
      expect(applyStage(previous, stageChange(stage, previous))).toEqual(control);
      expect(sceneView(stage.camera, tick)).toEqual(sceneView(control.camera, tick));
    }
  }
});

test("reset freezes the applied view and a return samples the leader once", () => {
  const shot = foldStage(undefined, 0, [cue(303, 0, 0, 0), cue(310, 0, 1, 8), cue(305, 8, 0, 0, 4)]);
  const reset = foldStage(shot, 1, [cue(300)]);
  expect(sceneView(reset.camera, 9)).toEqual(sceneView(shot.camera, 0));
  const position = [33, 1, -33];
  const camera = cameraCue(reset.camera, cue(328, 4), 10, position);
  position[0] = 100;
  const follow = camera?.follow;
  if (!follow) throw Error("Missing return");
  expect(follow.focus.x).toBe(33);
  const from = { x: 0, y: 0, z: 0 };
  expect(followPoint(from, follow.focus, follow, 10)).toEqual({ x: 8, y: 0, z: -8 });
  expect(followPoint(from, follow.focus, JSON.parse(JSON.stringify(follow)), 15)).toEqual({
    x: 32,
    y: 0,
    z: -32,
  });
});

test("moving the eye keeps the target fixed across a mid-move reconnect", () => {
  let stage = foldStage(undefined, 0, [cue(300), cue(303, 0, 0, 0), cue(310, 0, 0, 10)]);
  for (let tick = 1; tick <= 5; tick++) {
    const snapshot: SceneStage = JSON.parse(JSON.stringify(stage));
    stage = foldStage(stage, tick, tick === 1 ? [cue(306, 0, 0, 6, 4)] : []);
    expect(applyStage(snapshot, stageChange(stage, snapshot))).toEqual(stage);
    const view = sceneView(stage.camera, tick);
    expect(view?.target).toEqual({ x: 0, y: 0, z: 0 });
    expect(view?.orbit.z).toBe((10 - Math.min(tick, 4)) * 4096);
    expect(stage.camera?.eye?.remaining).toBe(tick < 4 ? 4 - tick : undefined);
  }
});

test("the lighting override can select a row beyond the day cycle", () => {
  const shot = foldStage(undefined, 0, [cue(548, 4)]);
  expect(shot.light).toBe(4);
  expect(foldStage(shot, 1, [cue(548, 0)]).light).toBeUndefined();
  const night = foldStage(shot, 1, [cue(588, 0)]);
  expect(night.light).toBe(0);
  expect(foldStage(night, 2, [cue(589)]).light).toBeUndefined();
});

test("the lights fade independently of the displays and restart from the current intensity", () => {
  const first = foldStage(undefined, 0, [cue(578, 0.5, 4), cue(101, 1)]);
  expect(first.display?.light?.value).toBe(3584);
  expect(first.display?.main?.value).toBe(-16);
  const next = foldStage(JSON.parse(JSON.stringify(first)), 1, []);
  expect(next.display?.light?.value).toBe(3072);
  const interrupted = foldStage(next, 2, [cue(578, 1, 2)]);
  expect(interrupted.display?.light?.value).toBe(3584);
  expect(foldStage(interrupted, 3, []).display?.light?.value).toBe(4096);
  expect(foldStage(next, 2, [cue(578, 0)]).display?.light?.value).toBe(0);
});

test("the two display fades can be interrupted, locked and resumed independently", () => {
  const dark = foldStage(undefined, 0, [cue(101, 1), cue(109)]);
  expect(dark.display?.main?.value).toBe(-16);
  expect(dark.display?.second?.value).toBe(-16);
  expect(dark.display?.top).toBe(true);
  const light = foldStage(dark, 1, [cue(116, 0, 16), cue(100, 30), cue(110)]);
  expect(light.display?.top).toBe(false);
  expect(light.display?.main?.shown).toBe(-16);
  expect(light.display?.main?.value).toBe(16);
  expect(Math.trunc(light.display?.second?.value ?? 0)).toBe(-14);
  const free = foldStage(JSON.parse(JSON.stringify(light)), 2, [cue(121, 30)]);
  expect(free.display?.main?.shown).toBe(16);
  expect(Math.trunc(free.display?.main?.value ?? 0)).toBe(14);
  expect(Math.trunc(free.display?.second?.value ?? 0)).toBe(-13);
  expect(light.display?.main?.value).toBe(16);
  let stage = free;
  for (let tick = 3; tick <= 17; tick++) stage = foldStage(stage, tick, []);
  expect(stage.display?.main?.value).toBe(0);
  expect(stage.display?.second?.value).toBe(0);
});

test("setup binds an enemy archive to its actor object across updates and reconnect", () => {
  const actor = {
    kind: 6,
    object: 163,
    npc: null,
    radius: 0,
    alpha: 31,
    position: [1, 2, 3],
    rotation: [0, 0, 0],
    scale: [4096, 4096, 4096],
  };
  const stage = foldStage(
    undefined,
    0,
    [
      cue(566, 6, "enemy/example.mon", 7),
      cue(567, "extra.chr", 7),
      cue(566, 2, "other.chr", 3),
      cue(566, 3, "sprite.spr", 5),
      cue(566, 6, "unbound.mon", 9),
    ],
    [
      [7, actor],
      [3, { ...actor, kind: 2, object: 161 }],
      [5, { ...actor, kind: 3, object: 0 }],
    ],
  );
  expect(stage.models).toEqual({
    163: { path: "enemy/example.mon", archives: ["extra.chr"] },
    161: { path: "other.chr" },
  });
  expect(applyStage(undefined, stageChange(stage, undefined))).toEqual(stage);
  const next = foldStage(stage, 1, [cue(230, 163)]);
  const joined = applyStage(undefined, JSON.parse(JSON.stringify(stageChange(next, undefined))));
  expect(joined?.models?.[163]).toEqual({ path: "enemy/example.mon" });
  expect(foldStage(next, 2, [cue(212, 163)]).models).toEqual({ 161: { path: "other.chr" } });
});

test("moving actors keep only their current pose, clip and live model bindings", () => {
  const actor = {
    kind: 1,
    object: 160,
    npc: null,
    position: [1, 2, 3],
    rotation: [0, 0, 0],
    scale: [100, 100, 100],
    alpha: 31,
    radius: 100,
  };
  const borrowed = foldStage(
    undefined,
    0,
    [cue(545, 4, 2)],
    [
      [4, { ...actor, kind: 5, npc: 123 }],
      [4, { resident: 3 }],
    ],
  );
  expect(borrowed.actors?.[4]).toMatchObject({ resident: 3, walk: { start: 0, rate: 2 } });
  const stopped = foldStage(JSON.parse(JSON.stringify(borrowed)), 1, [cue(546, 4)]);
  expect(stopped.actors?.[4]?.resident).toBe(3);
  expect(stopped.actors?.[4]?.walk).toBeUndefined();
  const loaded = foldStage(
    undefined,
    0,
    [cue(200, "a", -1), cue(229, "b", -1), cue(570, 4, 0), cue(238, 4, 1, 2, 3), cue(210, 4, "late", 1)],
    [[4, actor]],
  );
  const mark = foldStage(loaded, 1, [cue(541, 4, 15, 2, -3)]);
  const shifted = foldStage(
    JSON.parse(JSON.stringify(mark)),
    2,
    [cue(561, 0, -5)],
    [[4, { position: [9, 8, 7] }]],
  );
  expect(shifted.mark).toMatchObject({ icon: 13, point: { x: 1, y: 2, z: 3 }, x: 2, y: -8 });
  expect(mark.mark?.y).toBe(-3);
  expect(foldStage(shifted, 3, [cue(542)]).mark).toBeUndefined();
  const linked = foldStage(
    loaded,
    1,
    [cue(235, 4, 0, "a"), cue(235, 2, 0, "b")],
    [[2, { ...actor, object: 161 }]],
  );
  expect(linked.actors?.[4]?.parent?.order).toBeLessThan(linked.actors?.[2]?.parent?.order ?? 0);
  const released = foldStage(linked, 2, [cue(236, 0)], [[0, { ...actor, object: 0 }]]);
  expect(released.actors?.[2]?.parent).toBeUndefined();
  expect(released.actors?.[4]?.parent).toBeUndefined();
  const relinked = foldStage(JSON.parse(JSON.stringify(linked)), 2, [cue(236, 4), cue(235, 4, 0, "c")]);
  expect(relinked.actors?.[4]?.parent).toEqual({ slot: 0, order: 3, joint: "c" });
  expect(loaded.actors?.[4]?.tint).toBe(3137);
  expect(loaded.actors?.[4]?.clip).toBeUndefined();
  expect(loaded.actors?.[4]?.hidden).toBeTrue();
  const start = foldStage(
    loaded,
    1,
    [cue(570, 4, 1)],
    [[4, { clip: { name: "late", start: 1, once: true } }]],
  );
  for (const mount of [cue(572, 4, "a", "b"), cue(552, -1, "a", "b", "c", 0)]) {
    const mounted = foldStage(start, 2, [mount]);
    const clip = { name: "next", start: 3, once: true };
    const next = foldStage(mounted, 3, [], [[4, { clip }]]);
    expect(next.camera?.bones?.seed).toEqual(start.actors?.[4]?.clip);
    const last = foldStage(JSON.parse(JSON.stringify(next)), 4, [], [[4, { clip: { ...clip, start: 4 } }]]);
    expect(last.camera?.bones?.seed).toEqual(clip);
    expect(foldStage(last, 5, [cue(531)]).camera?.bones).toBeUndefined();
    expect(foldStage(mounted, 3, [cue(531)]).actors?.[4]?.hidden).toBeTrue();
    expect(start.actors?.[4]?.hidden).toBeFalse();
    expect(foldStage(mounted, 3, [cue(570, 4, 1)]).actors?.[4]?.hidden).toBeFalse();
  }
  const mixed = foldStage(
    start,
    2,
    [],
    [[4, { clip: { name: "next", start: 2, once: false, blend: true } }]],
  );
  expect(mixed.actors?.[4]?.from).toEqual(start.actors?.[4]?.clip);
  const mid = foldStage(JSON.parse(JSON.stringify(mixed)), 7, []);
  expect(mid.actors?.[4]?.from).toEqual(mixed.actors?.[4]?.from);
  expect(foldStage(mid, 8, []).actors?.[4]?.from).toBeUndefined();
  expect(mid.actors?.[4]?.from).toBeDefined();
  let live = start;
  for (let tick = 2; tick <= 101; tick++) {
    const snapshot = JSON.parse(JSON.stringify(live));
    const next = foldStage(live, tick, [], [[4, { position: [tick, 5, 6] }]]);
    expect(applyStage(snapshot, JSON.parse(JSON.stringify(stageChange(next, live))))).toEqual(next);
    live = next;
  }
  expect(live.models?.[160]?.archives).toEqual(["b"]);
  expect(live.actors?.[4]?.clip?.start).toBe(1);
  expect(live.actors?.[4]?.position).toEqual([101, 5, 6]);
  expect(start.actors?.[4]?.position).toEqual([1, 2, 3]);
  expect(JSON.stringify(live).length).toBeLessThan(JSON.stringify(start).length + 10);
  const reload = foldStage(live, 102, [cue(229, "b", -1)]);
  expect(reload.actors?.[4]?.clip).toBeUndefined();
  expect(reload.actors?.[4]?.idle).toBe(102);
  expect(reload.models?.[160]?.archives).toEqual(["b"]);
  const end = foldStage(reload, 103, [cue(212, -1)], [[4, null]]);
  expect(end.models).toBeUndefined();
  expect(end.actors).toBeUndefined();
});

test("negative fractional camera steps do not change signed zero across JSON saves", () => {
  const stage = foldStage(undefined, 0, [cue(310, 1, 1, 1), cue(311, 0.9999, 0.9999, 1, 10)]);
  expect(Bun.deepEquals(stage, JSON.parse(JSON.stringify(stage)))).toBeTrue();
});

test("the zone visibility bit survives a cold join and clears independently of cast flags", () => {
  const hidden = foldStage(undefined, 0, [cue(568, 4), cue(512, 2, 1)]);
  expect(hidden.hideZone).toBeTrue();
  const next = foldStage(hidden, 1, [cue(512, 0x2000, 0)]);
  const joined = applyStage(undefined, JSON.parse(JSON.stringify(stageChange(next, undefined))));
  expect(joined?.hideZone).toBeTrue();
  const shown = foldStage(next, 2, [cue(512, 2, 0)]);
  expect(shown.hideZone).toBeUndefined();
  expect(shown.castOnly).toBeTrue();
  expect(applyStage(joined, stageChange(shown, next))).toEqual(shown);
});

test("direct party bindings use the resolved object and motion track, excluding models and NPCs", () => {
  function bind(slot: number, object: number, kind: number, npc: number | null = null) {
    const link = cue(205, slot, 8);
    link.participants.push({ slot, object, kind, npc });
    return link;
  }
  const actor = {
    kind: 5,
    object: 3,
    npc: null,
    position: [0, 0, 0],
    rotation: [0, 0, 0],
    scale: [1, 1, 1],
    alpha: 31,
    radius: 1,
  };
  const start = foldStage(
    undefined,
    0,
    [cue(568, 4), bind(7, 3, 5), bind(0, 0, 2, 0), bind(1, 161, 1)],
    [
      [7, actor],
      [0, { ...actor, kind: 2, object: 0, npc: 0 }],
      [1, { ...actor, kind: 1, object: 161 }],
    ],
  );
  expect(start.partySlots).toEqual({ 3: 7 });
  const resident = cue(566, 5, 1, 2);
  resident.participants.push({ slot: 2, object: 0, kind: 5, npc: 1 });
  const next = foldStage(
    start,
    1,
    [resident, bind(4, 161, 5), bind(5, 3, 5)],
    [
      [2, { ...actor, object: 0, npc: 1 }],
      [4, { ...actor, object: 161 }],
      [5, actor],
    ],
  );
  expect(next.partySlots).toEqual({ 3: 5 });
  const reused = foldStage(
    next,
    2,
    [bind(5, 2, 5), bind(5, 1, 5)],
    [
      [5, null],
      [5, { ...actor, object: 1 }],
    ],
  );
  expect(reused.partySlots).toEqual({ 1: 5 });
  expect(foldStage(reused, 3, [cue(203, 5)], [[5, null]]).partySlots?.[1]).toBeUndefined();
  expect(start.partySlots).toEqual({ 3: 7 });
  expect(applyStage(JSON.parse(JSON.stringify(start)), stageChange(next, start))).toEqual(next);
});

test("the scene accumulates resident and non-cast visibility flags until exit", () => {
  const bind = cue(566, 1, 7);
  bind.participants.push({ kind: 1, slot: 7, object: 2, npc: null });
  const town = foldStage(undefined, 0, [bind, cue(568, 16, 4)]);
  expect(town.castOnly).toBeTrue();
  expect(town.hideResidents).toBeUndefined();
  const next = foldStage(town, 1, [cue(568, 32)]);
  expect(applyStage(JSON.parse(JSON.stringify(town)), stageChange(next, town))).toMatchObject({
    partySlots: { 2: 7 },
    castOnly: true,
    hideResidents: true,
  });
  expect(foldStage(undefined, 0, [])).toEqual({ tick: 0 });
});

test("visibility masks select wings and halo independently of fog", () => {
  const hidden = foldStage(undefined, 0, [cue(804, 0), cue(809, 0, 3)]);
  const wings = foldStage(JSON.parse(JSON.stringify(hidden)), 1, [cue(809, 1)]);
  expect(wings.wings).toBeTrue();
  expect(wings.halo).toBeFalse();
  expect(wings.fog).toBeFalse();
  const halo = foldStage(wings, 2, [cue(809, 0, 1), cue(809, 1, 2), cue(804, 1)]);
  expect(halo.wings).toBeFalse();
  expect(halo.halo).toBeTrue();
  expect(halo.fog).toBeTrue();
});

test("an animation package is shared with shallow clones until removed", () => {
  const stage = foldStage(undefined, 0, [cue(200, "a", -1), cue(228, -1, -2), cue(229, "b", -1)]);
  expect(stage.models?.[161]?.archives).toEqual(["b"]);
  const removed = foldStage(JSON.parse(JSON.stringify(stage)), 1, [cue(230, -2)]);
  expect(removed.models?.[160]?.archives).toEqual(["b"]);
  expect(removed.models?.[161]?.archives).toBeUndefined();
  expect(removed.models?.[161]?.path).toBe("a");
});

test("a caption starts on its message tick, survives a cold attach and closes in script order", () => {
  const opening = [cue(400, 7), cue(409, 40), cue(411)];
  const stage = foldStage(undefined, 5, opening);
  expect(stage.caption).toEqual({ message: 7, duration: 40, start: 5 });
  const held = foldStage(JSON.parse(JSON.stringify(stage)), 6, []);
  expect(held.caption).toEqual(stage.caption);
  const next = foldStage(held, 7, [cue(401), ...opening]);
  expect(next.caption).toEqual({ message: 7, duration: 40, start: 7 });
  expect(applyStage(held, stageChange(next, held))).toEqual(next);
  expect(foldStage(next, 8, [cue(401)]).caption).toBeUndefined();
  expect(foldStage(next, 8, [cue(400, 8)]).caption).toBeUndefined();
  expect(foldStage(next, 8, [...opening, cue(401)]).caption).toBeUndefined();
});

test("a scripted door retains its hinge clock alongside placement and visibility", () => {
  const opening = foldStage(undefined, 2, [cue(584, 1, 2), cue(575, 1, 2, 0.5, 0, 0)]);
  const resumed = foldStage(JSON.parse(JSON.stringify(opening)), 4, [cue(584, 1, 2), cue(574, 1, 2, 1)]);
  expect(resumed.props?.["1/2"]).toEqual({
    door: { start: 2, mode: "swing" },
    position: { x: 2048, y: 0, z: 0 },
    visible: true,
  });
  const closed = foldStage(resumed, 8, [cue(563, 1, 2)]);
  expect(closed.props?.["1/2"]?.door).toEqual({ start: 8, mode: "close" });
  expect(opening.props?.["1/2"]?.door?.start).toBe(2);
});
