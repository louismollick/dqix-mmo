import type { BattleEvent } from "@dqix/wire/battle-events";
import type { Allocation } from "@dqix/wire/facts";
import type { RewardAction } from "@dqix/wire/room";
import { type Member, readName } from "@dqix/world/hero";
import { required } from "@dqix/world/records";
import type { World } from "./load.ts";

type Menu = Extract<BattleEvent, { kind: "skillMenu" }>;
const stats = ["hp", "maxHp", "mp", "maxMp", "attack", "defense", "agility"] as const;

// Keep the tentative points with this viewer. Only confirming the final
// question submits an allocation to the room, which validates it again.
export class SkillSelection {
  readonly allocation: Allocation;
  #row = 0;
  #confirm?: Menu["confirm"];
  constructor(
    private world: Pick<World, "trees" | "skillIcons">,
    private person: Member,
    readonly member: number,
    language: number,
  ) {
    const job = person.vocation;
    this.allocation = {
      language,
      remaining: person.remainingSkillPoints,
      selected: 0,
      skills: Array.from(required(world.trees[job]), (id) => {
        const points = required(person.skillPoints[id]);
        return { id, points, added: 0, maxed: points === 100 };
      }),
      status: {
        name: readName(person.nameGlyphs) ?? "",
        level: required(person.levels[job]),
        revocations: required(person.revocations[job]),
        stats: stats.map((k) => person.stat(k)),
      },
    };
  }
  menu(phase: "panel" | "icon" | "list" = "list"): Menu {
    const { id, points } = required(this.allocation.skills[this.#row]);
    const icon = this.world.skillIcons.indexOf(id);
    return {
      kind: "skillMenu",
      vocation: this.person.vocation,
      panel: {
        language: this.allocation.language,
        member: this.member,
        skill: id,
        points,
        ...(phase !== "panel" && icon >= 0 && { icon }),
      },
      ...(phase === "list" && { allocation: structuredClone(this.allocation) }),
      ...(this.#confirm && { confirm: { ...this.#confirm } }),
    };
  }

  press(edge: number): RewardAction | undefined {
    const a = this.allocation;
    const ok = edge & 0x601;
    if (this.#confirm) {
      const { selected, spend } = this.#confirm;
      if (edge & 2 || (ok && selected)) this.#confirm = undefined;
      else if (ok) {
        const choices = spend
          ? a.skills.flatMap(({ id, added }) => (added ? [{ tree: id, points: added }] : []))
          : [];
        return choices.length
          ? { kind: "allocate", member: this.member, choices }
          : { kind: "pass", member: this.member };
      } else if (edge & 192) this.#confirm.selected = 1 - selected;
      return;
    }
    const row = a.skills[a.selected];
    if (edge & 192) {
      const size = a.skills.length + 1;
      a.selected = (a.selected + (edge & 64 ? size - 1 : 1)) % size;
      if (a.selected < a.skills.length) this.#row = a.selected;
    } else if (ok && !row) this.#confirm = { spend: true, selected: 0 };
    else if (edge & 2 && !row?.added) this.#confirm = { spend: false, selected: 0 };
    else if (ok && !a.remaining) a.selected = a.skills.length;
    else if (row && edge & 34 && row.added) {
      row.added--;
      a.remaining++;
    } else if (row && edge & 0x611 && a.remaining && row.points + row.added < 100) {
      row.added++;
      a.remaining--;
    }
  }
}
