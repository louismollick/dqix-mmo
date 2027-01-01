import { latin1, type Rom, view } from "@dqix/rom/rom";
import { namedArchive, unfold } from "@dqix/rom/unfold";
import { captionCue, foldStage, type SceneStage } from "@dqix/wire/stage";
import type { Effect } from "@dqix/wire/stream";
import { period } from "./clock.ts";
import type { Controls, Cursor } from "./dialogue.ts";
import { type EventState, eventLayout, startEvent, updateEvent } from "./event.ts";
import { follower } from "./field/follow.ts";
import { type Places, phases, removeNpc, type Trip } from "./field/trip.ts";
import type { Hero } from "./hero.ts";
import { jingleClock } from "./jingles.ts";
import { records, required } from "./records.ts";
import { advanceClips, type Cursors, poses } from "./scene-actors.ts";
import { animationTicks, type GroundHeight } from "./stage.ts";
import type { HeroRules } from "./stats.ts";
import { eventPage } from "./story.ts";
import { localized } from "./tables.ts";
export type Showing = {
  stage?: SceneStage;
  cursors?: Cursors;
  state: EventState;
  dismiss?: true;
  page?: Cursor & { index: number; since?: number };
  shared: boolean;
};

function name(file: DataView, offset: number) {
  const bytes = new Uint8Array(file.buffer, file.byteOffset, file.byteLength);
  const start = file.getUint32(8, true) + offset;
  return latin1(bytes.subarray(start, bytes.indexOf(0, start)));
}

type ChapterEntry = {
  list: DataView;
  path: string;
  map: number;
  chapter: number;
  step: number;
  done: number | undefined;
  layout: ReturnType<typeof eventLayout>;
};
const lists = new WeakMap<Rom, Map<number, ChapterEntry>>();
function chapterIndex(rom: Rom) {
  const cached = lists.get(rom);
  if (cached) return cached;
  const index = new Map<number, ChapterEntry>();
  for (const prefix of ["event/eventlist6", "event/evl_quest", "evspt_lv5/eventlist_lv5"]) {
    const list = view(required(unfold(rom.file(`data/${prefix}.bin`))[0]?.()[0]));
    let row = 0;
    for (const { op, args } of records(list)) {
      if (op !== 102) continue;
      const id = required(args[5]);
      const path = `data/${prefix.split("/")[0]}/ev${String(id).padStart(5, "0")}`;
      // 02071208 uses the ordinal within this list, even if the script
      // supplies a different completion number. A negative value opts out.
      const base = id < 0x5208 ? 0 : id < 0x9c40 ? 0x21c : 0x302;
      const done = required(args[17]) < 0 ? undefined : 0x38e + base + row;
      const layout = eventLayout(args[21] ?? 0);
      const chapter = required(args[0]) & 255;
      const step = required(args[1]) & 255;
      index.set(id, { list, path, map: required(args[4]), chapter, step, done, layout });
      row++;
    }
  }
  lists.set(rom, index);
  return index;
}

export function sceneLayout(rom: Rom, id: number) {
  return chapterIndex(rom).get(id)?.layout;
}

// 021bd704 starts a fresh line at the landed leader. A queued battle,
// transfer or chained event takes over before this placement.
export function regroupAfterEvent(rom: Rom, id: number, trip: Trip) {
  if (trip.scene.type !== "field" || !sceneLayout(rom, id)?.regroup) return;
  trip.companions = trip.companions.map(() => ({ ...follower(trip.leader, trip.leader.yaw), alpha: 0 }));
}

export function chapterPath(rom: Rom, id: number) {
  if (id === 0xffff) return "data/event_lv5/inevent";
  return required(chapterIndex(rom).get(id)).path;
}

// Only immutable program inputs are cached. The suspended machine, including the
// current message and its closing delay, travels in the owner's seat.
export function chapters(
  rom: Rom,
  language: number,
  controls: Controls,
  cycle: Places["cycle"],
  introductions?: Places["introductions"],
) {
  const index = chapterIndex(rom);
  const jingle = jingleClock(rom);
  function load(id: number) {
    const path = chapterPath(rom, id);
    const list = index.get(id)?.list;
    const stem = path.slice(path.lastIndexOf("/") + 1);
    const file = view(required(namedArchive(rom.file(`${path}.gp2`))(`${stem}.stb`)));
    const lines = localized(rom, path, language);
    const table = view(lines),
      base = table.getUint32(4, true);
    const messages = new Set<number>();
    const continuations: number[] = [];
    for (const { args } of records(table)) {
      messages.add(required(args[0]));
      const start = base + required(args[1]);
      if (latin1(lines.subarray(start, lines.indexOf(0, start))).endsWith("<ADD>"))
        continuations.push(required(args[0]));
    }
    // Only the cinematic script archive hides the ordinary wing rig on
    // entry. Other events retain its field visibility until command 809.
    return { list, file, continuations, table, messages, hideWings: path.startsWith("data/evspt_lv5/") };
  }
  const scripts = new Map<number, ReturnType<typeof load>>();
  const configs = new Map<string, DataView[]>();
  let monsters: ReturnType<typeof namedArchive> | undefined;
  const gestures = "mp0200ne.chr";
  const locomotion = "mp0200n.chr";
  let outfit: ReturnType<typeof namedArchive> | undefined;
  function motion(path: string) {
    const cached = configs.get(path);
    if (cached) return cached;
    let bytes: Uint8Array | undefined;
    if (rom.paths.has(path)) bytes = rom.file(path);
    else if (path === gestures || path === locomotion) {
      outfit ??= namedArchive(rom.file("data/pack_lv5/chara_mp.gp2"));
      bytes = outfit(path);
    } else if (path.startsWith("data/enemy/") && path.endsWith(".mon")) {
      monsters ??= namedArchive(rom.file("data/pack_lv5/enemy.gp2"));
      bytes = monsters(path.slice(11));
    }
    const parts = bytes
      ? unfold(bytes)
          .flatMap((p) => p())
          .filter((b) => b.length >= 20 && view(b).getUint16(16, true) === 100)
          .map((b) => view(b))
      : [];
    configs.set(path, parts);
    return parts;
  }
  function lengths(file: DataView, s: EventState, trip: Trip) {
    for (const [slot, actor] of Object.entries(s.actors)) {
      for (const animation of actor.animations) {
        const { id, args } = animation;
        if ((id !== 210 && id !== 224) || typeof animation.ticks === "number") continue;
        // A queued clip can gain an archive while waiting for the current motion.
        delete animation.ticks;
        const clip = name(file, required(args[1]).bits);
        // Actors sharing a model also share its additional motion archives.
        const model = s.models[actor.object];
        const refs = [model, ...(s.archives[actor.object] ?? [])];
        for (const [object, other] of Object.entries(s.models)) {
          if (Number(object) !== actor.object && other === model)
            refs.push(...(s.archives[Number(object)] ?? []));
        }
        const paths = refs.flatMap((ref) => (ref === undefined ? [] : [`data/${name(file, ref)}`]));
        // A later track binding can change the kind without replacing the
        // party member's outfit. Check both field rigs as well as added clips.
        const member = s.cast[Number(slot)];
        let complete =
          model === undefined &&
          paths.length > 0 &&
          member?.object === actor.object &&
          [0, 1, 9, 11, 12, 13].includes(member.kind);
        if (complete) paths.push(gestures, locomotion);
        else if (model === undefined && (args[2]?.bits ?? 0) & 1) {
          if ([1, 9, 11, 12, 13].includes(actor.kind)) paths.push(gestures);
          if (actor.kind === 4) {
            const resource = trip.people.find((p) => p.npc === actor.residentNpc)?.resource;
            if (resource) paths.push(`data/chara_sub/${resource}.chr`);
          }
        }
        for (const path of paths) {
          const parts = motion(path);
          if (!parts.length) complete = false;
          for (const config of parts) {
            try {
              animation.ticks = animationTicks(config, clip, 33);
              break;
            } catch (error) {
              if (!(error instanceof Error && error.message === "Missing animation clip")) throw error;
            }
          }
          if (animation.ticks !== undefined) break;
        }
        if (complete && animation.ticks === undefined) animation.ticks = null;
      }
    }
  }
  function scriptFor(id: number) {
    let script = scripts.get(id);
    if (!script) {
      script = load(id);
      scripts.set(id, script);
    }
    return script;
  }
  function play(
    id: number,
    previous: Showing | undefined,
    h: Hero,
    rules: HeroRules,
    party: "solo" | "host" | "guest",
    trip: Trip,
    playing: boolean,
    height?: GroundHeight,
    finish?: (e: Effect) => void,
  ) {
    const script = scriptFor(id);
    const { list, file, continuations, table, messages } = script;
    const follower = h.order.findIndex((_, i) => !!h.party(i).npcKind);
    const state =
      previous?.state ??
      startEvent(id, list, file, {
        ...(id === 0xffff && { entry: required(introductions?.get(h.map)) }),
        modelLoadTicks: 5,
        leader: required(h.order[0]),
        lighting: phases[period(h, cycle)],
        dayThresholds: [cycle.night, cycle.morning, cycle.day, cycle.evening],
        // Role 10 checks the field-only companion before the party (02160da8).
        ...(trip.follower
          ? { companion: { object: 0xce, kind: h.followerKind } }
          : follower >= 0 && {
              companion: { object: required(h.order[follower]), kind: h.party(follower).npcKind },
            }),
        fieldNpcs: Object.fromEntries(
          trip.people.map(({ npc, actor }) => [npc, { point: actor.point, yaw: actor.yaw }]),
        ),
        continuations,
        ...(party !== "solo" && { wireless: party }),
      });
    state.musicSlot ??= playing;
    let page = previous?.page;
    let input: Parameters<typeof updateEvent>[2] = state.task ? "resume" : "tick";
    if (page && state.message !== null && (previous?.dismiss || page.prompt === "time")) {
      if (page.prompt === "time" && page.ticks > 2) page = { ...page, ticks: page.ticks - 2 };
      else if ((page.prompt === "time" || page.prompt === "page") && table.getUint8(page.next)) {
        page = {
          ...eventPage(h, table, controls, state.message, page),
          index: page.index + 1,
          since: state.tick,
        };
      } else {
        input = page.prompt === "close" || page.prompt === "page" ? "dismiss" : "closed";
        page = undefined;
      }
    }
    const message = state.message;
    const before = previous?.cursors && { ...state.actors };
    let readClips: ReturnType<typeof advanceClips> | undefined;
    const { tick, cues, effects } = updateEvent(file, state, input, h, 33 * 33514, rules, {
      ...(height && { height }),
      measure: () => {
        lengths(file, state, trip);
        if (before) readClips = advanceClips(state, previous?.cursors, before);
      },
      jingle: (song, queued) => jingle(song, queued, state.musicSlot),
      messages,
    });
    for (const effect of effects) if (effect.type === "removeNpc") removeNpc(trip, effect.id);
    const cursors = readClips?.();
    // Detaching a parent also releases the stowed weapon. This can be
    // the final command before another event takes over the same model.
    for (const { command, participants } of cues) {
      if (command !== 236 && command !== 556) continue;
      const member = participants[0];
      if (!member || ![0, 1, 4, 9].includes(member.kind) || member.object < 0 || member.object >= 4) continue;
      const mask = 1 << member.object;
      const detached = trip.detachedWeapons ?? 0;
      trip.detachedWeapons = command === 236 ? detached | mask : detached & ~mask;
    }
    // 02163dec changes the collision parent as well as the drawn model.
    // The field reload samples the floor beneath each newly placed NPC.
    for (const cue of cues)
      if (cue.command === 574) {
        const [group, entry, on] = cue.args;
        if (typeof group !== "number" || typeof entry !== "number" || typeof on !== "number")
          throw Error("Invalid placement visibility");
        trip.visibility[group] ??= {};
        trip.visibility[group][entry] = !!on;
      }
    if (state.dayRunning !== undefined) trip.clockRunning = state.dayRunning;
    if (!state.frames.length) {
      const flag = index.get(id)?.done;
      if (flag !== undefined) h.flags.set(flag);
    }
    // This text has no reply. Only the script can replace or close it.
    if (captionCue(cues)) state.message = null;
    if (state.message === null || state.closing) page = undefined;
    else if (!page || message !== state.message)
      page = { ...eventPage(h, table, controls, state.message), index: 0, since: tick };
    // Publish only presentation commands, never the following rule calls.
    const displayTick = previous?.stage ? previous.stage.tick + 1 : tick;
    const presentation = cues.filter(
      (c) => (c.command >= 100 && c.command <= 738) || c.command === 804 || c.command === 809,
    );
    // 551 loads the introduction's model before the camera binds to it.
    // Send the same resolved path and object as an ordinary model load.
    for (const [i, cue] of presentation.entries()) {
      if (cue.command !== 551) continue;
      const { model } = required(introductions?.get(h.map));
      presentation[i] = { command: 200, args: [`map/${model}.chr`, required(cue.args[0])], participants: [] };
    }
    // The script machine consumes 512 as a flag write. Publish only the
    // resulting change in zone visibility, after all writes for this tick.
    const hideZone = !!(state.flags04 & 2);
    if (hideZone !== !!previous?.stage?.hideZone)
      presentation.push({ command: 512, args: [2, Number(hideZone)], participants: [] });
    const changes = poses(file, state, previous?.stage?.actors, displayTick, cursors);
    for (const { command, args } of cues) {
      if (command !== 566 || (args[0] !== 4 && args[0] !== 5)) continue;
      const resident = trip.people.findIndex((person) => person.npc === args[1]);
      const slot = Number(args[2]);
      if (resident >= 0 && state.actors[slot]) changes.push([slot, { resident }]);
    }
    const stage = foldStage(
      previous?.stage ?? {
        tick: -1,
        ...(script.hideWings && { wings: false }),
        ...(trip.lockedDisplay && { display: trip.lockedDisplay }),
      },
      displayTick,
      presentation,
      changes,
      // The room drops the stage on the final tick, so there is no
      // stage delta for the listener to fold on that one update.
      state.frames.length ? undefined : finish,
    );
    delete trip.lockedDisplay;
    return { state, stage, ...(cursors && { cursors }), shared: party === "host", ...(page && { page }) };
  }
  function hold(id: number, showing: Showing): Showing {
    const stage = required(showing.stage);
    const tick = stage.tick + 1;
    const { cursors: before, ...rest } = showing;
    const cursors = advanceClips(showing.state, before)();
    const changes = poses(scriptFor(id).file, showing.state, stage.actors, tick, cursors);
    return { ...rest, ...(cursors && { cursors }), stage: foldStage(stage, tick, [], changes) };
  }
  return {
    play,
    hold,
    // 021bbfc4 checks the event header only after reaching its zone. The
    // chapter and step setters preserve substep and flags, then the zone
    // reloads with this same event queued before its script starts.
    transfer(id: number, map: number, hero: Hero) {
      const entry = index.get(id);
      if (!entry) return;
      if (entry.map && entry.map !== map) return entry.map;
      if (entry.done !== undefined && hero.flags.has(entry.done)) return;
      const { chapter, step } = entry;
      if (id >= 0x9c40 || !chapter || chapter > 19 || !step) return;
      const current = hero.story;
      if (chapter * 1000 + step <= current.chapter * 1000 + current.step) return;
      hero.story = { ...current, chapter, step };
      return map;
    },
    eventList: (id: number) => index.get(id)?.list,
  };
}
