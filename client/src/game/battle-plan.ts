import type { BattleMove, BattlePrompt, BattleRequest, Command } from "@dqix/wire/battle";
import { stepRow, wrap } from "./menu-choice.ts";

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
    if (this.joint) this.page = "joint";
  }
  get member() {
    if (this.vote) return this.prompt.members.find((m) => m.control !== "remote" && m.control !== "absent");
    const id = this.prompt.order[Math.min(this.chosen.length, this.prompt.order.length - 1)];
    return this.prompt.members.find((m) => m.id === id);
  }
  // A Visit votes after the four players have submitted their own coups.
  private get vote() {
    return !this.prompt.order.length && !!this.prompt.coOp.length;
  }
  get joint() {
    return (
      this.vote ||
      (this.chosen.length === 4 && !!this.prompt.coOp.length && this.chosen.every((c) => c.kind === "coup"))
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
  private move(keys: number, repeat: boolean) {
    // The native cursor uses the vertical direction on diagonals.
    const across = !(keys & 192);
    const step = keys & (across ? 32 : 64) ? -1 : 1;
    switch (this.page) {
      case "party":
        if (!across) this.root = stepRow(this.root, step, this.prompt.commands.length, repeat);
        break;
      case "member": {
        const col = Math.floor(this.command / 3),
          row = this.command % 3;
        this.command = across
          ? 3 * stepRow(col, step, 2, repeat) + row
          : 3 * col + stepRow(row, step, 3, repeat);
        break;
      }
      case "target": {
        const n = this.targets.length;
        if (!this.enemy) {
          if (!across) this.target = stepRow(this.target, step, n, repeat);
          break;
        }
        if (across) {
          this.target = stepRow(this.target, step, n, repeat);
          break;
        }
        const groups = this.targets.map((id) => this.prompt.enemies.find((e) => e.id === id)?.group);
        const order = [...new Set(groups)];
        const current = order.indexOf(groups[this.target]);
        const next = stepRow(current, step, order.length, repeat);
        if (next !== current) this.target = groups.indexOf(order[next]);
        break;
      }
      case "joint":
        if (!across) this.row = stepRow(this.row, step, this.list.length, repeat);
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
        } else {
          // Down into a gap before equipment wraps even on a held press.
          const gap = this.kind === "item" && rows.length < 4 && Math.floor(this.slot / 4) + 1 < this.pages;
          this.row =
            rows[stepRow(rows.indexOf(this.row), step, rows.length, repeat && !(gap && step > 0))] ?? 0;
        }
        break;
      }
    }
  }
  private back() {
    if (this.page === "target") this.page = this.joint ? "joint" : this.kind === "attack" ? "member" : "list";
    else if (this.page === "list") this.page = "member";
    else if (this.page === "joint" && this.vote) return;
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
  press(keys: number, repeat = false): BattleRequest | undefined {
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
      this.move(keys, repeat);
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
