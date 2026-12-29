import { latin1, type Rom, view } from "@dqix/rom/rom";
import { namedArchive, unfold } from "@dqix/rom/unfold";
import { type EventState, startEvent, updateEvent } from "./event.ts";
import type { Hero } from "./hero.ts";
import { records, required } from "./records.ts";
import { animationTicks } from "./stage.ts";
import type { HeroRules } from "./stats.ts";
import { localized } from "./tables.ts";

export type Showing = { state: EventState; dismiss?: true; shared: boolean };

function name(file: DataView, offset: number) {
  const bytes = new Uint8Array(file.buffer, file.byteOffset, file.byteLength);
  const start = file.getUint32(8, true) + offset;
  return latin1(bytes.subarray(start, bytes.indexOf(0, start)));
}

// Only immutable program inputs are cached. The suspended machine, including the
// current message and its closing delay, travels in the owner's seat.
export function chapters(rom: Rom, language: number) {
  const index = new Map<number, { list: DataView; path: string }>();
  for (const prefix of ["event/eventlist6", "event/evl_quest", "evspt_lv5/eventlist_lv5"]) {
    const list = view(required(unfold(rom.file(`data/${prefix}.bin`))[0]?.()[0]));
    for (const { op, args } of records(list)) {
      if (op !== 102) continue;
      const id = required(args[5]);
      const path = `data/${prefix.split("/")[0]}/ev${String(id).padStart(5, "0")}`;
      index.set(id, { list, path });
    }
  }
  function load(id: number) {
    const { list, path } = required(index.get(id));
    const stem = path.slice(path.lastIndexOf("/") + 1);
    const file = view(required(namedArchive(rom.file(`${path}.gp2`))(`${stem}.stb`)));
    const lines = localized(rom, path, language);
    const table = view(lines),
      base = table.getUint32(4, true);
    const continuations: number[] = [];
    for (const { args } of records(table)) {
      const start = base + required(args[1]);
      if (latin1(lines.subarray(start, lines.indexOf(0, start))).endsWith("<ADD>"))
        continuations.push(required(args[0]));
    }
    return { list, file, continuations };
  }
  const scripts = new Map<number, ReturnType<typeof load>>();
  const configs = new Map<string, DataView>();
  function lengths(file: DataView, s: EventState) {
    s.animationLengths ??= {};
    const frames = s.animationLengths;
    for (const actor of Object.values(s.actors)) {
      for (const { id, args } of actor.animations) {
        if (id !== 210 && id !== 224) continue;
        const key = required(args[1]).bits;
        if (frames[key] !== undefined) continue;
        const clip = name(file, key);
        for (const ref of [s.models[actor.object], ...(s.archives[actor.object] ?? [])]) {
          if (ref === undefined) continue;
          const path = `data/${name(file, ref)}`;
          if (!rom.paths.has(path)) continue;
          let config = configs.get(path);
          if (!config) {
            const block = unfold(rom.file(path))
              .flatMap((p) => p())
              .find((b) => b.length >= 20 && view(b).getUint16(16, true) === 100);
            if (!block) continue;
            config = view(block);
            configs.set(path, config);
          }
          try {
            frames[key] = animationTicks(config, clip, 33);
            break;
          } catch (error) {
            if (!(error instanceof Error && error.message === "Missing animation clip")) throw error;
          }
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
  ) {
    let script = scripts.get(id);
    if (!script) {
      script = load(id);
      scripts.set(id, script);
    }
    const { list, file, continuations } = script;
    const state =
      previous?.state ??
      startEvent(id, list, file, {
        modelLoadTicks: 5,
        continuations,
        ...(party !== "solo" && { wireless: party }),
      });
    updateEvent(
      file,
      state,
      state.task ? "resume" : previous?.dismiss ? "dismiss" : "tick",
      h,
      33 * 33514,
      rules,
    );
    lengths(file, state);
    return { state, shared: party === "host" };
  }
  return { play, eventList: (id: number) => index.get(id)?.list };
}
