import { expect, test } from "bun:test";
import { readFileSync as read } from "node:fs";
import { Rom } from "@dqix/rom/rom";
import { type Contact, encounter } from "../../src/battle/encounter.ts";
import { rules } from "../../src/battle/tables.ts";
import { contact, encounterGroups, readEncounters } from "../../src/field/encounters.ts";
import { Hero, slotSize } from "../../src/hero.ts";
import { probe } from "./probe.ts";

type Case = {
  name: string;
  travel: number | null;
  contact: Pick<Contact, "lead" | "origin" | "group" | "bias">;
  seeds: { public: string; field: number; cycles: string };
  formation: {
    lead: number;
    groups: { monster: number; count: number }[];
    surprise: 0 | 1 | 2;
    public: string;
  };
  field: [number, string][];
  picker: [string, string][];
};

const dir = process.env.DQIX_REVIEW_TRIAL;
if (dir) {
  const romBytes = read(process.env.DQIX_ROM ?? "");
  const rom = new Rom((i, n) => romBytes.subarray(i, i + n));
  const data = readEncounters(rom);
  const p = probe(read(new URL("../../build/rules.wasm", import.meta.url)));
  const lib = rules(
    rom,
    p.code,
    JSON.parse(read(new URL("../../build/rules.json", import.meta.url), "utf8")),
  );
  const cases: Case[] = JSON.parse(read(`${dir}/contacts.json`, "utf8"));
  if (cases.length !== 6) throw Error("Missing contact cases");
  for (const c of cases)
    test(`${c.name} rolls surprise and selects its formation from contact`, () => {
      // The visiting party fights on the host's map, using the local Hero's deftness.
      const h = Hero.read(read(`${dir}/${c.name}.sav`).subarray(slotSize));
      if (c.travel !== null) h.map = c.travel;
      const { lead, origin, group, bias } = c.contact;
      const hit = contact(data, encounterGroups(data, h.map, h.story), lead, group, origin, bias);
      const field: Case["field"] = [];
      const result = encounter(
        lib,
        lib.party([h]),
        hit,
        { ...c.seeds, cycles: BigInt(c.seeds.cycles) },
        p.attach,
        (source, seed) => {
          field.push([
            seed,
            source === "surprise" ? "RollSurpriseSide_ov017_021970a0" : "RollScriptedBattleId_ov017_021b8a34",
          ]);
        },
      );
      expect(field).toEqual(c.field);
      expect(p.draws).toEqual(c.picker);
      expect({
        lead: result.lead,
        groups: result.groups,
        surprise: result.surprise,
        public: result.seeds.public,
      }).toEqual(c.formation);
    });
}
