// Convert the two original quest recordings into separate playback and observation files.
// Keep raw captures intact so a reviewer can check every projection.
import { mkdirSync, readFileSync, writeFileSync } from "node:fs";
import { join } from "node:path";
import type { Observation, Route } from "../../test/joined/quests.ts";

const { DQIX_JOINED_TRIAL: staged, DQIX_REVIEW_TRIAL: review } = process.env;
const destination = process.argv[2];
if (!staged || !review || !destination)
  throw Error("Set both joined trial directories and pass a new directory");
const effects = JSON.parse(readFileSync(join(review, "staged-effects.json"), "utf8"));
const inputs: Route[] = [];
const observed: Observation[][] = [];
for (const dir of [staged, review]) {
  const bytes = (file: string) => readFileSync(join(dir, file)).toString("base64");
  type Recording = Omit<Route, "steps" | "start" | "rows" | "talk"> & {
    steps: (Route["steps"][number] & {
      label: string;
      trace: Observation["trace"];
      effects?: Observation["effects"];
    })[];
  };
  const routes: Recording[] = JSON.parse(readFileSync(join(dir, "walks.json"), "utf8"));
  for (const { name, quest, npc, target, prior, contactRadius, steps } of routes) {
    inputs.push({
      name,
      quest,
      npc,
      target,
      prior,
      ...(contactRadius !== undefined && { contactRadius }),
      start: bytes(`${name}-input.sav`),
      rows: bytes(`${name}-rows.bin`),
      talk: bytes(`${name}-talk.bin`),
      steps: steps.map(({ action, minute, elapsed, gather }) => ({ action, minute, elapsed, gather })),
    });
    observed.push(
      steps.map(({ label, trace, effects: events }) => ({
        label,
        trace,
        effects: events ?? effects[name][label],
        card: bytes(`${name}-${label}.sav`),
      })),
    );
  }
}
mkdirSync(destination);
writeFileSync(join(destination, "quests.inputs.json"), JSON.stringify(inputs));
writeFileSync(join(destination, "quests.observed.json"), JSON.stringify(observed));
