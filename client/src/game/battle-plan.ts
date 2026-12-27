import type { BattleMove, BattlePrompt, BattleRequest, Command } from "@dqix/wire/battle";
import { wrap } from "./menu-choice.ts";

const kinds = ["attack", "spell", "defend", "ability", "item", "coup"] as const;
type Page = "party" | "member" | "list" | "target" | "joint" | "sent";
export const confirm = 0x601,
  cancel = 0x802;

// The only mutable state is the unfinished round. An attachment or prompt
// change discards it. IDs and eligibility always come from the server.
export class BattlePlan {
  page: Page = "party";
  root = 0;
  command = 0;
  row = 0;
  target = 0;
  error = 0;
  readonly chosen: Command[] = [];
  private remembered = new Map<string, number>();
  constructor(readonly prompt: BattlePrompt) {
    // The game remembers the opener row when returning from a native submenu.
    if (prompt.commands[prompt.partyRow]) this.root = prompt.partyRow;
  }
  get member() {
    const id = this.prompt.order[Math.min(this.chosen.length, this.prompt.order.length - 1)];
    return this.prompt.members.find((m) => m.id === id);
  }
  get joint() {
    return (
      this.chosen.length === 4 && !!this.prompt.coOp.length && this.chosen.every((c) => c.kind === "coup")
    );
  }
  get kind() {
    return kinds[this.command] ?? "attack";
  }
  get list(): readonly BattleMove[] {
    const m = this.member;
    if (this.joint) return this.prompt.coOp;
    if (!m) return [];
    switch (this.kind) {
      case "spell":
        return m.spells;
      case "ability":
        return m.abilities;
      case "item":
        return m.items;
      default: {
        const move = m[this.kind];
        return move ? [move] : [];
      }
    }
  }
  get selected() {
    return this.list[this.row];
  }
  get enemy() {
    return this.selected?.scope === "enemy" || this.selected?.scope === "group";
  }
  // The native ally list keeps disabled rows in place, including the dead.
  get targets() {
    const move = this.selected;
    if (!move?.targets || this.enemy) return move?.targets ?? [];
    return this.prompt.members
      .filter(
        (m) =>
          m.control !== "absent" &&
          (move.scope !== "otherAlly" || m.id !== this.member?.id) &&
          (move.scope !== "ownParty" || m.control !== "remote"),
      )
      .map((m) => m.id);
  }
  get position() {
    return this.page === "party"
      ? this.root
      : this.page === "member"
        ? this.command
        : this.page === "target"
          ? this.target
          : this.row;
  }
  // Equipment starts on a fresh page even if the last page of held items is short.
  get slot() {
    return !this.joint && this.kind === "item" ? (this.member?.items[this.row]?.slot ?? 0) : this.row;
  }
  get pages() {
    return Math.ceil(
      (this.kind === "item" && !this.joint ? (this.member?.items.at(-1)?.slot ?? 0) + 1 : this.list.length) /
        4,
    );
  }
  get visible() {
    const page = Math.floor(this.slot / 4);
    if (this.joint) return this.list.map((_, i) => i);
    return this.list.flatMap((_, i) =>
      Math.floor((this.kind === "item" ? (this.member?.items[i]?.slot ?? 0) : i) / 4) === page ? [i] : [],
    );
  }
  select(i: number) {
    if (this.page === "party") this.root = i;
    else if (this.page === "member") this.command = i;
    else if (this.page === "target") this.target = i;
    else this.row = i;
  }
  private move(keys: number) {
    const step = keys & 0x60 ? -1 : 1,
      across = !!(keys & 48);
    switch (this.page) {
      case "party":
        if (!across) this.root = wrap(this.root + step, this.prompt.commands.length);
        break;
      case "member":
        this.command = across
          ? (this.command + 3) % 6
          : 3 * Math.floor(this.command / 3) + wrap(this.command + step, 3);
        break;
      case "target": {
        const n = this.targets.length;
        if (!this.enemy) {
          if (!across) this.target = wrap(this.target + step, n);
          break;
        }
        if (across) {
          this.target = wrap(this.target + step, n);
          break;
        }
        const groups = this.prompt.enemies.map((e) => e.group);
        const order = [...new Set(groups)];
        const group = order[wrap(order.indexOf(groups[this.target] ?? -1) + step, order.length)];
        if (group !== undefined) this.target = groups.indexOf(group);
        break;
      }
      case "joint":
        if (!across) this.row = wrap(this.row + step, this.list.length);
        break;
      case "list": {
        const rows = this.visible;
        if (across) {
          const offset = this.slot % 4;
          const next = wrap(Math.floor(this.slot / 4) + step, this.pages);
          if (this.kind === "item") {
            const items = this.member?.items ?? [];
            this.row = items.findLastIndex((i) => i.slot <= next * 4 + offset);
          } else this.row = Math.min(next * 4 + offset, this.list.length - 1);
        } else this.row = rows[wrap(rows.indexOf(this.row) + step, rows.length)] ?? 0;
        break;
      }
    }
  }
  private back() {
    if (this.page === "target") this.page = this.joint ? "joint" : this.kind === "attack" ? "member" : "list";
    else if (this.page === "list") this.page = "member";
    else if (this.page === "joint" || this.page === "member") {
      this.page = this.chosen.pop() ? "member" : "party";
      this.command = 0;
    }
  }
  private finish(): BattleRequest {
    const { revision } = this.prompt;
    const move = this.selected;
    const target = this.targets[this.target];
    const coOp = this.joint && move ? { id: move.id, ...(target !== undefined && { target }) } : undefined;
    this.page = "sent";
    return {
      type: "submitTurn",
      id: crypto.randomUUID(),
      revision,
      commands: this.chosen,
      ...(coOp && { coOp }),
    };
  }
  press(keys: number): BattleRequest | undefined {
    if (this.page === "sent") return;
    if (this.error) {
      if (keys & (confirm | cancel)) this.error = 0;
      return;
    }
    if (keys & cancel) {
      this.back();
      return;
    }
    if (keys & 240) {
      this.move(keys);
      return;
    }
    if (!(keys & confirm)) return;
    if (this.page === "party") {
      const option = this.prompt.commands[this.root];
      if (!option) return;
      if (option === "fight") {
        if (!this.prompt.order.length) return this.finish();
        this.page = "member";
        return;
      }
      this.page = "sent";
      const base = { id: crypto.randomUUID(), revision: this.prompt.revision };
      return option === "flee" ? { type: "flee", ...base } : { type: "battleMenu", ...base, page: option };
    }
    const m = this.member;
    if (!m) return;
    const kind = this.kind;
    const key = m.id + kind;
    if (this.page === "member") {
      this.row = 0;
      if (kind === "coup" && m.coup?.disabled) return;
      if (kind !== "attack" && kind !== "defend") {
        if (!this.list.length) {
          this.error = kind === "item" ? 30024 : 30023;
          return;
        }
        if (kind === "spell" || kind === "ability") {
          const saved = this.remembered.get(key) ?? m[kind];
          this.row = Math.max(
            0,
            this.list.findIndex((a) => a.id === saved),
          );
        }
        this.page = "list";
        return;
      }
    }
    const move = this.selected;
    if (!move) return;
    if (move.disabled) {
      if (move.disabled === "mp") this.error = 30020;
      if (move.disabled === "gold") this.error = 34;
      if (move.disabled === "target") this.error = 39;
      return;
    }
    if (!this.joint && (kind === "spell" || kind === "ability")) this.remembered.set(key, move.id);
    if (this.page !== "target" && move.targets?.length) {
      this.target = 0;
      this.page = "target";
      return;
    }
    if (this.page === "target" && !move.targets?.includes(this.targets[this.target] ?? -1)) return;
    if (this.joint) return this.finish();
    const target = this.targets[this.target];
    const base = { member: m.id, ...(target !== undefined && { target }) };
    if (kind === "item") {
      const item = m.items[this.row];
      if (!item) return;
      this.chosen.push({ ...base, kind, id: item.id, slot: item.slot });
    } else if (kind === "spell" || kind === "ability") this.chosen.push({ ...base, kind, id: move.id });
    else this.chosen.push({ ...base, kind });
    this.command = this.row = this.target = 0;
    if (this.joint) this.page = "joint";
    else if (this.chosen.length === this.prompt.order.length) return this.finish();
    else this.page = "member";
  }
}
