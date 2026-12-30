import { latin1, type Rom, view } from "@dqix/rom/rom";
import { namedArchive, unfold } from "@dqix/rom/unfold";
import { SoundClock } from "@dqix/sound/clock";
import { Loader } from "@dqix/sound/load";
import type { Controls } from "./dialogue.ts";
import { type EventState, startEvent, updateEvent } from "./event.ts";
import type { Trip } from "./field/trip.ts";
import type { Hero } from "./hero.ts";
import { records, required } from "./records.ts";
import { animationTicks } from "./stage.ts";
import type { HeroRules } from "./stats.ts";
import { type EventQuestion, eventQuestion } from "./story.ts";
import { localized } from "./tables.ts";

// Measure the sequence on the same silent driver as the original. Only the
// remaining time belongs to a suspended event. One script tick spans two frames.
export function jingleClock(rom: Rom) {
  const loader = new Loader(rom, false);
  const lengths = new Map<number, number>();
  return (id: number, queued: boolean) => {
    let ticks = lengths.get(id);
    if (ticks === undefined) {
      const clock = new SoundClock(loader);
      clock.receive({ type: "start", archive: "bgm", ...loader.archive("bgm").song(id) });
      ticks = 0;
      while (clock.playing) {
        if (++ticks > 12000) throw Error("Event jingle never ended");
        clock.frame();
        clock.frame();
      }
      lengths.set(id, ticks);
    }
    // QueueJingle starts on the next manager pass. UpdateJingle holds its
    // busy flag for another 500 ms after the last sound driver update.
    return queued ? ticks + 2 + Math.ceil(500 / 33) : ticks;
  };
}

export type Showing = { state: EventState; dismiss?: true; question?: EventQuestion; shared: boolean };

function name(file: DataView, offset: number) {
  const bytes = new Uint8Array(file.buffer, file.byteOffset, file.byteLength);
  const start = file.getUint32(8, true) + offset;
  return latin1(bytes.subarray(start, bytes.indexOf(0, start)));
}

const lists = new WeakMap<
  Rom,
  Map<number, { list: DataView; path: string; map: number; done: number | undefined }>
>();
function chapterIndex(rom: Rom) {
  const cached = lists.get(rom);
  if (cached) return cached;
  const index = new Map<number, { list: DataView; path: string; map: number; done: number | undefined }>();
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
      index.set(id, { list, path, map: required(args[4]), done });
      row++;
    }
  }
  lists.set(rom, index);
  return index;
}

export function chapterPath(rom: Rom, id: number) {
  return required(chapterIndex(rom).get(id)).path;
}

// Only immutable program inputs are cached. The suspended machine, including the
// current message and its closing delay, travels in the owner's seat.
export function chapters(rom: Rom, language: number, controls: Controls) {
  const index = chapterIndex(rom);
  const jingle = jingleClock(rom);
  function load(id: number) {
    const { list, path } = required(index.get(id));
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
    return { list, file, continuations, table, messages };
  }
  const scripts = new Map<number, ReturnType<typeof load>>();
  const configs = new Map<string, DataView[]>();
  let monsters: ReturnType<typeof namedArchive> | undefined;
  function motion(path: string) {
    const cached = configs.get(path);
    if (cached) return cached;
    let bytes: Uint8Array | undefined;
    if (rom.paths.has(path)) bytes = rom.file(path);
    else if (path.startsWith("data/enemy/") && path.endsWith(".mon")) {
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
  function lengths(file: DataView, s: EventState) {
    s.animationLengths ??= {};
    const frames = s.animationLengths;
    for (const actor of Object.values(s.actors)) {
      for (const { id, args } of actor.animations) {
        if (id !== 210 && id !== 224) continue;
        const key = required(args[1]).bits;
        if (frames[key] !== undefined) continue;
        const clip = name(file, key);
        // Actors sharing a model also share its additional motion archives.
        const model = s.models[actor.object];
        const refs = [model, ...(s.archives[actor.object] ?? [])];
        for (const [object, other] of Object.entries(s.models)) {
          if (Number(object) !== actor.object && other === model)
            refs.push(...(s.archives[Number(object)] ?? []));
        }
        for (const ref of refs) {
          if (ref === undefined) continue;
          const path = `data/${name(file, ref)}`;
          for (const config of motion(path)) {
            try {
              frames[key] = animationTicks(config, clip, 33);
              break;
            } catch (error) {
              if (!(error instanceof Error && error.message === "Missing animation clip")) throw error;
            }
          }
          if (frames[key] !== undefined) break;
        }
      }
    }
  }
  function play(
    id: number,
    previous: Showing | undefined,
    h: Hero,
    rules: HeroRules,
    party: "solo" | "host" | "guest",
    trip: Trip,
  ) {
    let script = scripts.get(id);
    if (!script) {
      script = load(id);
      scripts.set(id, script);
    }
    const { list, file, continuations, table, messages } = script;
    const state =
      previous?.state ??
      startEvent(id, list, file, {
        modelLoadTicks: 5,
        leader: required(h.order[0]),
        fieldNpcs: Object.fromEntries(
          trip.people.map(({ npc, actor }) => [npc, { point: actor.point, yaw: actor.yaw }]),
        ),
        continuations,
        ...(party !== "solo" && { wireless: party }),
      });
    updateEvent(
      file,
      state,
      state.task ? "resume" : previous?.dismiss ? (previous.question ? "closed" : "dismiss") : "tick",
      h,
      33 * 33514,
      rules,
      { measure: () => lengths(file, state), jingle, messages },
    );
    if (state.dayRunning !== undefined) trip.clockRunning = state.dayRunning;
    if (!state.frames.length) {
      const flag = required(index.get(id)).done;
      if (flag !== undefined) h.flags.set(flag);
    }
    const question =
      state.message === null || state.closing ? undefined : eventQuestion(h, table, controls, state.message);
    return { state, shared: party === "host", ...(question && { question }) };
  }
  return { play, map: (id: number) => index.get(id)?.map, eventList: (id: number) => index.get(id)?.list };
}
