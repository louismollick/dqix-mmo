import type { ClientMessage } from "@dqix/wire/messages";
import type { Input } from "./console.ts";

type Press = Extract<ClientMessage, { type: "input" }>;

function integer(n: unknown, limit: number): n is number {
  return typeof n === "number" && Number.isInteger(n) && n >= 0 && n < limit;
}

export function parseMessage(text: string | Buffer): ClientMessage | undefined {
  if (typeof text !== "string" || text.length > 256) return;
  let value: unknown;
  try {
    value = JSON.parse(text);
  } catch {
    return;
  }
  if (!value || typeof value !== "object" || !("type" in value)) return;
  if (value.type === "heartbeat") return { type: "heartbeat" };
  if (value.type === "listen") return { type: "listen" };
  if (
    value.type !== "input" ||
    !("buttons" in value) ||
    !integer(value.buttons, 4096) ||
    !("number" in value) ||
    !integer(value.number, 2 ** 32)
  )
    return;
  const input = { type: "input", buttons: value.buttons, number: value.number } as const;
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
  #penDown = false;
  number = 0;
  held: Input = { buttons: 0 };

  queue(press: Press) {
    if (press.number <= this.#last) return false;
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

  advance() {
    // The game samples the touch panel every other tick. Hold a tap for
    // both phases, even if the click and release arrived together.
    const holding = this.#penDown;
    this.#penDown = false;
    if (holding && !this.#pending[0]?.touch) return this.held;
    const press = this.#pending.shift();
    if (press) {
      this.#penDown = !!press.touch && !this.held.touch;
      this.number = press.number;
      this.held = { buttons: press.buttons, touch: press.touch };
    }
    return this.held;
  }
}
