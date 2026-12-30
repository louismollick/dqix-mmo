import type { BattleRequest } from "@dqix/wire/battle";
import { lineupRows, type MenuRequest, nativePages, slots, tactics } from "@dqix/wire/menu";
import {
  type Character,
  type ClientMessage,
  type CreateHero,
  choices,
  stickButtons,
} from "@dqix/wire/messages";
import { validEdit } from "@dqix/wire/profile";
import { audiences, reasons, type Target } from "@dqix/wire/social";
import type { Input } from "./console.ts";

type Press = Extract<ClientMessage, { type: "input" }>;

function integer(n: unknown, limit: number): n is number {
  return typeof n === "number" && Number.isInteger(n) && n >= 0 && n < limit;
}

function target(value: unknown): Target | undefined {
  if (!value || typeof value !== "object") return;
  if ("id" in value && typeof value.id === "string" && value.id.length === 36) return { id: value.id };
  if ("name" in value && typeof value.name === "string" && value.name.trim() && value.name.length <= 24)
    return { name: value.name.trim() };
}

const actionId = /^[a-zA-Z0-9_-]{1,64}$/;

function validRequest(id: unknown, revision: unknown) {
  return (
    typeof id === "string" && actionId.test(id) && typeof revision === "string" && revision.length === 36
  );
}

export function validCharacter(value: object): value is Character {
  const fields: Record<string, unknown> = { ...value };
  const { name } = fields;
  return (
    Object.entries(choices).every(([key, count]) => integer(fields[key], count)) &&
    Array.isArray(name) &&
    name.length > 0 &&
    name.length <= 8 &&
    name.every((glyph) => integer(glyph, 256))
  );
}
export function validCreation(value: unknown, stored = false): value is CreateHero {
  if (!value || typeof value !== "object") return false;
  const fields: Record<string, unknown> = { ...value };
  const { revision, id } = fields;
  return (
    fields.type === "createHero" &&
    validRequest(id, revision) &&
    (stored || Object.keys(fields).length === Object.keys(choices).length + 4) &&
    validCharacter(value)
  );
}

function validBattle(value: object): value is BattleRequest {
  const { id, revision, type, commands, coOp }: Record<string, unknown> = { ...value };
  if (!validRequest(id, revision)) return false;
  const count = Object.keys(value).length;
  if (type === "flee") return count === 3;
  if (type === "battleMenu" && "page" in value) {
    if (count === 4) return value.page === "misc" || value.page === "examine";
    return (
      count === 5 && value.page === "misc" && "tactic" in value && tactics.some((t) => t === value.tactic)
    );
  }
  if (
    type !== "submitTurn" ||
    count !== 4 + Number(coOp !== undefined) ||
    !Array.isArray(commands) ||
    commands.length > 4
  )
    return false;
  function valid(row: unknown, joint = false) {
    if (!row || typeof row !== "object") return false;
    const { kind, id, member, slot, target }: Record<string, unknown> = { ...row };
    if (target !== undefined && !integer(target, 256)) return false;
    const n = Object.keys(row).length - Number(target !== undefined);
    if (joint) return n === 1 && integer(id, 4096);
    if (!integer(member, 4)) return false;
    if (kind === "attack" || kind === "defend" || kind === "coup") return n === 2;
    if (kind === "spell" || kind === "ability") return n === 3 && integer(id, 4096);
    return kind === "item" && n === 4 && integer(id, 32768) && integer(slot, 16);
  }
  return commands.every((row: unknown) => valid(row)) && (coOp === undefined || valid(coOp, true));
}

function validMenu(value: object): value is MenuRequest {
  const { id, revision, action }: Record<string, unknown> = { ...value };
  if (!validRequest(id, revision) || !action || typeof action !== "object" || Object.keys(value).length !== 4)
    return false;
  const {
    kind,
    count,
    recipient,
    equip,
    by,
    cell,
    page,
    from,
    to,
    member,
    slot,
    item,
    tactic,
    row,
    target,
    colour,
    music,
    effects,
    trick,
    choice,
    sort,
    index,
    changes,
    choices: spend,
    action: spell,
  }: Record<string, unknown> = { ...action };
  const fields = Object.keys(action).length;
  function location(place: unknown, destination = false) {
    if (!place || typeof place !== "object") return false;
    const { member, item, index }: Record<string, unknown> = { ...place };
    const size = Object.keys(place).length;
    if (member === "bag") return !destination && size === 2 && integer(item, 32768);
    return (
      size === 3 &&
      integer(member, 4) &&
      integer(index, 8) &&
      (integer(item, 32768) || (destination && item === null))
    );
  }
  switch (kind) {
    case "buy":
      return (
        fields === 5 &&
        integer(item, 32768) &&
        integer(count, 132) &&
        count > 0 &&
        (recipient === "bag" || integer(recipient, 4)) &&
        Array.isArray(equip) &&
        equip.length <= count &&
        equip.every((id) => integer(id, 4))
      );
    case "sell":
      return (
        fields === 3 &&
        integer(count, 100) &&
        count > 0 &&
        (location(from) ||
          (!!from &&
            typeof from === "object" &&
            Object.keys(from).length === 2 &&
            "member" in from &&
            from.member === "wardrobe" &&
            "item" in from &&
            integer(from.item, 32768)))
      );
    case "itemCategory":
      return fields === 2 && (page === "everyday" || page === "important");
    case "allocate":
      return (
        fields === 3 &&
        integer(member, 4) &&
        Array.isArray(spend) &&
        spend.length <= 5 &&
        spend.every(
          (c) =>
            c &&
            typeof c === "object" &&
            Object.keys(c).length === 2 &&
            integer(c.tree, 256) &&
            integer(c.points, 101),
        )
      );
    case "mapChoice":
      return (
        fields === 4 &&
        integer(sort, 3) &&
        integer(index, 99) &&
        (choice === "keep" || choice === "discard" || choice === "follow")
      );
    case "setColour":
      return fields === 3 && integer(member, 4) && integer(colour, 16);
    case "setProfile":
      return fields === 2 && validEdit(changes) && Object.keys(changes).length > 0;
    case "setVolume":
      return fields === 3 && integer(music, 6) && music > 0 && integer(effects, 6) && effects > 0;
    case "assignTrick":
      return fields === 3 && integer(slot, 7) && integer(trick, 32);
    case "nativePage":
      return fields === 2 && nativePages.some((p) => p === page);
    case "nativeColour":
      return fields === 2 && integer(member, 4);
    case "nativeSpell":
      return fields === 3 && integer(member, 4) && integer(spell, 4096);
    case "leaveShop":
    case "openMenu":
    case "closeMenu":
    case "healAll":
      return fields === 1;
    case "sortBag":
      return fields === 2 && (by === "type" || by === "name");
    case "sortGear":
      return (
        fields === 4 &&
        integer(member, 4) &&
        slots.some((s) => s === slot) &&
        (by === "type" || by === "name" || by === "equippable")
      );
    case "moveGear":
    case "discardGear":
      return (
        slots.some((s) => s === slot) &&
        integer(item, 32768) &&
        (kind === "moveGear"
          ? fields === 5 && integer(cell, 272) && (to === null || integer(to, 32768))
          : fields === 3)
      );
    case "organise":
      return fields === 2 && (member === "all" || integer(member, 4));
    case "nativeItem":
    case "discard":
      return fields === 2 && location(from);
    case "transfer":
      return fields === 3 && location(from) && (to === "bag" || location(to, true));
    case "use":
      return fields === 3 && location(from) && (target === "party" || integer(target, 4));
    case "cast":
      return (
        fields === 4 &&
        integer(member, 4) &&
        integer(spell, 4096) &&
        (target === "party" || integer(target, 4))
      );
    case "equip":
    case "unequip":
      return (
        integer(member, 4) &&
        slots.some((s) => s === slot) &&
        (kind === "equip" ? fields === 4 && integer(item, 32768) : fields === 3)
      );
    case "setLineup":
      return fields === 3 && integer(member, 4) && lineupRows.some((r) => r === row);
    case "setTactics":
      return fields === 3 && integer(member, 4) && tactics.some((t) => t === tactic);
    default:
      return false;
  }
}

export function parseMessage(
  text: string | Buffer,
): ClientMessage | { type: "invalidAction"; id: string } | undefined {
  if (typeof text !== "string" || text.length > 1024) return;
  let value: unknown;
  try {
    value = JSON.parse(text);
  } catch {
    return;
  }
  if (!value || typeof value !== "object" || !("type" in value)) return;
  if (value.type === "pick" || value.type === "advance" || value.type === "choose") {
    if (!("id" in value) || typeof value.id !== "string" || value.id.length > 64) return;
    const { id, type } = value;
    if (
      actionId.test(id) &&
      "revision" in value &&
      typeof value.revision === "string" &&
      value.revision.length <= 64 &&
      /^[a-z0-9]+-[0-9]+$/.test(value.revision) &&
      id.startsWith(`${value.revision}_`)
    ) {
      const revision = value.revision;
      if (type === "pick" && Object.keys(value).length === 4 && "row" in value && integer(value.row, 36))
        return { type, id, revision, row: value.row };
      if (type === "advance" && Object.keys(value).length === 3) return { type, id, revision };
      if (
        type === "choose" &&
        Object.keys(value).length === 4 &&
        "option" in value &&
        typeof value.option === "string" &&
        value.option.length <= 32 &&
        /^[a-z0-9-]+$/.test(value.option)
      )
        return { type, id, revision, option: value.option };
    }
    return { type: "invalidAction", id };
  }
  if (value.type === "menus" && Object.keys(value).length === 1) return { type: "menus" };
  if (
    value.type === "createHero" ||
    value.type === "menu" ||
    value.type === "submitTurn" ||
    value.type === "flee" ||
    value.type === "battleMenu"
  ) {
    if (value.type === "menu") {
      if (validMenu(value)) return value;
    } else if (value.type === "createHero") {
      if (validCreation(value)) return value;
    } else if (validBattle(value)) return value;
    if ("id" in value && typeof value.id === "string" && value.id.length <= 64)
      return { type: "invalidAction", id: value.id } as const;
    return;
  }
  if (value.type === "chat") {
    if (!("text" in value) || typeof value.text !== "string") return;
    const line = value.text.replace(/[\p{Cc}\p{Zl}\p{Zp}\p{Bidi_Control}]/gu, " ").trim();
    if (!line || [...line].length > 160) return;
    if ("room" in value) {
      if ("to" in value || typeof value.room !== "string" || value.room.length > 64) return;
      return { type: "chat", text: line, room: value.room };
    }
    if (!("to" in value)) return;
    const to = target(value.to);
    return to ? { type: "chat", text: line, to } : undefined;
  }
  if (text.length > 256) return;
  if (
    value.type === "continue" &&
    "turn" in value &&
    typeof value.turn === "string" &&
    value.turn.length === 36
  )
    return { type: value.type, turn: value.turn };
  if (value.type === "online") return { type: value.type };
  if (value.type === "leave") {
    if (Object.keys(value).length === 1) return { type: "leave" };
    if (
      Object.keys(value).length === 3 &&
      "id" in value &&
      typeof value.id === "string" &&
      actionId.test(value.id) &&
      "revision" in value &&
      typeof value.revision === "string" &&
      value.revision.length === 36
    )
      return { type: "leave", id: value.id, revision: value.revision };
    return;
  }
  if (
    value.type === "ask" &&
    "kind" in value &&
    (value.kind === "invite" || value.kind === "visit") &&
    "to" in value
  ) {
    const to = target(value.to);
    return to ? { type: "ask", kind: value.kind, to } : undefined;
  }
  if (
    value.type === "answer" &&
    "id" in value &&
    typeof value.id === "string" &&
    value.id.length === 36 &&
    "accept" in value &&
    typeof value.accept === "boolean"
  )
    return { type: "answer", id: value.id, accept: value.accept };
  if (value.type === "inspect" && "id" in value && typeof value.id === "string" && value.id.length === 36)
    return { type: value.type, id: value.id };
  if (value.type === "rotate") return { type: "rotate" };
  if (value.type === "privacy" && "audience" in value) {
    const audience = audiences.find((a) => a === value.audience);
    if (audience) return { type: "privacy", audience };
  }
  if (value.type === "request" && "code" in value) {
    if (typeof value.code !== "string" || "id" in value || value.code.length > 12) return;
    return { type: "request", code: value.code.trim().replace("-", "").toUpperCase() };
  }
  if ("id" in value && typeof value.id === "string" && value.id.length === 36) {
    const id = value.id;
    if (value.type === "request") return { type: "request", id };
    if (value.type === "friend" && "action" in value) {
      const { action } = value;
      if (action === "accept" || action === "decline" || action === "cancel" || action === "remove")
        return { type: "friend", action, id };
    }
    if (value.type === "protect" && "mode" in value) {
      const { mode } = value;
      if (mode === "mute" || mode === "block" || mode === "allow") return { type: "protect", id, mode };
    }
    if (value.type === "report" && "reason" in value) {
      const reason = reasons.find((r) => r === value.reason);
      if (reason) return { type: "report", id, reason };
    }
  }
  if (
    value.type === "skip" &&
    "stage" in value &&
    (value.stage === "before" ||
      value.stage === "after" ||
      value.stage === "offering" ||
      value.stage === "descent")
  )
    return { type: "skip", stage: value.stage };
  if (value.type === "heartbeat") {
    if (!("held" in value)) return { type: "heartbeat" };
    if (value.held === true) return { type: "heartbeat", held: true };
    return;
  }
  if (value.type === "listen") return { type: "listen" };
  if (
    value.type !== "input" ||
    !("buttons" in value) ||
    !integer(value.buttons, 4096) ||
    !("number" in value) ||
    !integer(value.number, 2 ** 32) ||
    value.number === 0
  )
    return;
  const input = { type: "input", buttons: value.buttons, number: value.number } as const;
  if ("angle" in value) {
    if (!integer(value.angle, 128) || "touch" in value || (value.buttons & 240) !== stickButtons(value.angle))
      return;
    return { ...input, angle: value.angle };
  }
  if (!("touch" in value)) return input;
  const t = value.touch;
  if (!t || typeof t !== "object" || !("x" in t) || !integer(t.x, 256) || !("y" in t) || !integer(t.y, 192))
    return;
  return { ...input, touch: { x: t.x, y: t.y } };
}

/** A down and up received in one packet still need separate game frames. */
export class Controls {
  #pending: Press[] = [];
  #last = 0;
  #holdEdge = false;
  silent = false;
  #blocked = 0;
  #blockedTouch = false;
  number = 0;
  age = 0;
  #stanceTail = 0;
  // B can be released just after the game sampled it. Wait for the
  // sampling tick and the following two ticks before dropping its pose.
  get stance() {
    return !!(this.held.buttons & ~this.#blocked & 2) || this.#stanceTail > 0;
  }
  held: Input = { buttons: 0 };

  queue(press: Press, skipping = false) {
    if (press.number <= this.#last) return false;
    // During a scene jump the only input that matters is what's still held
    // when the game returns control. Never replay a tap across the jump.
    if (skipping) this.release();
    const tail = this.#pending.at(-1);
    const before = this.#pending.at(-2) ?? this.held;
    if (
      tail &&
      tail.buttons === press.buttons &&
      !!tail.touch === !!press.touch &&
      (!tail.touch || (before.touch && before.buttons === tail.buttons))
    )
      this.#pending.pop();
    if (this.#pending.length >= 30) return false;
    this.#last = press.number;
    this.#pending.push(press);
    return true;
  }

  release(reserveTick = false) {
    this.#stanceTail = 0;
    this.#blocked = 0;
    this.#blockedTouch = false;
    this.#pending.length = 0;
    this.#holdEdge = reserveTick;
    this.held = { buttons: 0 };
  }

  get idle() {
    return !this.#pending.length && !this.#holdEdge && !this.held.buttons && !this.held.touch;
  }

  advance() {
    if (this.#stanceTail) this.#stanceTail--;
    this.age++;
    // A heartbeat can resume movement. Replaying a held A, X or pen after
    // an idle tick would be a fresh press, so wait for its real release.
    if (this.silent) {
      this.#blocked = this.held.buttons & ~240;
      this.#blockedTouch = !!this.held.touch;
      return { buttons: 0 };
    }
    // The game can sample buttons and touch every other tick. Keep each
    // edge for both phases so a batched tap or release can't disappear.
    const holding = this.#holdEdge;
    this.#holdEdge = false;
    const press = !holding && this.#pending.shift();
    if (press) {
      this.#holdEdge = press.buttons !== this.held.buttons || !!press.touch !== !!this.held.touch;
      if (this.held.buttons & ~this.#blocked & 2) this.#stanceTail = 3;
      this.#blocked &= press.buttons;
      this.#blockedTouch &&= !!press.touch;
      this.number = press.number;
      this.age = 0;
      this.held = { buttons: press.buttons, touch: press.touch, angle: press.angle };
    }
    if (!this.#blocked && !this.#blockedTouch) return this.held;
    return {
      buttons: this.held.buttons & ~this.#blocked,
      angle: this.held.angle,
      touch: this.#blockedTouch ? undefined : this.held.touch,
    };
  }
}
