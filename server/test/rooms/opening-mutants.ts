import { readFileSync } from "node:fs";
import { join } from "node:path";

// A direct source mutation reaches the actual call sites before the replay
// instruments them. Each child loads one change in memory, never on disk.
export const mutations = [
  {
    name: "keeping residents from the old heap",
    file: "world/src/field/scene.ts",
    edits: [
      [
        "trip.people = townspeople(hero, data, room, trip.random);",
        "const old = trip.people; trip.people = townspeople(hero, data, room, trip.random); for(const p of trip.people){const a=old.find(x=>x.npc===p.npc); if(a)p.actor=a.actor;}",
      ],
    ],
    caught: "restored NPC poses",
  },
  {
    name: "the speaker turning back during a question",
    file: "world/src/field/scene.ts",
    edits: [["local.actor.facing = local.actor.yaw =", "local.actor.yaw ="]],
    caught: "speaker faces reader",
  },
  {
    name: "zero patrol milliseconds during events",
    file: "world/src/counters.ts",
    edits: [["idlePeople(t, s.frames && s.frames % 3 ? 33 : 34, 2, owned)", "idlePeople(t, 0, 2, owned)"]],
    caught: "server patrol milliseconds",
  },
  {
    name: "one patrol millisecond at a prompt",
    file: "world/src/fields.ts",
    edits: [["idlePeople(t, ms, frame.ticks, owned)", "idlePeople(t, 1, frame.ticks, owned)"]],
    caught: "server patrol milliseconds",
  },
  {
    name: "freezing the room at a script message",
    file: "server/src/next/session.ts",
    edits: [["!fightFor(room, s.hero) && s.trip", "!fightFor(room, s.hero) && s.trip && !s.showing?.page"]],
    caught: "connected script page scheduled",
    scheduler: true,
  },
  {
    name: "reversing the last patrol delay and destination draws",
    file: "world/src/field/idle.ts",
    edits: [
      [
        "const target = destination(a, p, r);",
        "const early = r.seed === Number(process.env.DQIX_LAST_PAIR) ? pause(r) : undefined; const target = destination(a, p, r);",
      ],
      ["a.wait = a.flags & 8 ? 0 : pause(r);", "a.wait = a.flags & 8 ? 0 : early ?? pause(r);"],
    ],
    caught: "field draw and caller",
  },
] as const;

const id = process.env.DQIX_OPENING_MUTATION;
if (id !== undefined) {
  const fault = mutations[Number(id)];
  if (!fault) throw Error("Unknown opening mutation");
  const file = join(import.meta.dir, "../../..", fault.file);
  Bun.plugin({
    name: fault.name,
    setup(build) {
      build.onLoad({ filter: new RegExp(`/${fault.file}$`) }, ({ path }) => {
        if (path !== file) throw Error("Wrong mutation target");
        let contents = readFileSync(file, "utf8");
        for (const [from, to] of fault.edits) {
          if (contents.split(from).length !== 2) throw Error("Missing or ambiguous mutation");
          contents = contents.replace(from, to);
        }
        return { contents, loader: "ts" };
      });
    },
  });
}
