import type { ActionReply, PickRow } from "@dqix/wire/messages";
import type { NativeList } from "@dqix/wire/picture";
import type { HeldButtons } from "./dialogue.ts";

/** Move the arrow over the existing picture. Directions still run through
 * the real list so descriptions, held repeats and paging stay native. */
export class ListCursor {
  private list: NativeList | undefined;
  private move: { row: number; number: number; since?: number } | undefined;
  private nativePress = 0;
  private blocked: string | undefined;
  private id = "";

  // Use the physical edges even when dialogue or another menu took the release.
  constructor(private keys: HeldButtons) {}

  show(list: NativeList | undefined, input: number, frame: number) {
    if (list?.revision !== this.list?.revision) {
      this.move = undefined;
      this.blocked = undefined;
    }
    this.list = list;
    // The game samples every other tick. The press can be acknowledged
    // one tick before the new page exists, so wait for the release.
    if (list && input > this.nativePress) this.nativePress = 0;
    if (this.move && input >= this.move.number) {
      this.move.since ??= frame;
      // Reversing direction can bring the old sprite back under our
      // prediction before the game has processed the second direction.
      if ((list?.drawn === this.move.row && list.cursor === this.move.row) || frame - this.move.since >= 5)
        this.move = undefined;
    }
  }
  get cursor() {
    const list = this.list;
    if (!this.move || !list || list.drawn === this.move.row) return undefined;
    const from = list.rows[list.drawn],
      to = list.rows[this.move.row];
    if (from && to) return { second: list.second, x: from[0], y: from[1], toX: to[0], to: to[1] };
    return undefined;
  }
  get active() {
    return !!this.list;
  }
  reply(reply: ActionReply) {
    if (reply.id !== this.id) return;
    this.id = "";
    if (reply.reason && this.blocked !== undefined) {
      this.move = undefined;
      this.blocked = undefined;
    }
  }
  input(
    buttons: number,
    number: number,
    touch?: { x: number; y: number },
  ): PickRow | "move" | "block" | undefined {
    const pressed = buttons & this.keys.edges;
    const list = this.list;
    if (!touch && !buttons) return;
    if (list && this.blocked === list.revision) return "block";
    // A native command can replace every row under the arrow.
    // Keep subsequent presses in the same native queue until it catches up.
    // The list can disappear for several frames while a page redraws.
    if (this.nativePress) {
      this.nativePress = number;
      return;
    }
    if (!list) return;
    if (touch) {
      if (!this.keys.tapped) return;
      // Keep native single-tap vs second-tap behaviour. Predict only the arrow.
      const row = list.touch?.findIndex(
        ([x, y, w, h]) => touch.x >= x && touch.x < x + w && touch.y >= y && touch.y < y + h,
      );
      if (row !== undefined && row >= 0 && row !== (this.move?.row ?? list.cursor)) {
        this.move = { row, number };
        return "move";
      }
      return;
    }
    const row = this.move?.row ?? list.cursor;
    // A held direction must not turn a confirm into a raw A on another row.
    if (buttons & 1 && list.pick) {
      if (!(pressed & 1) || this.id) return "block";
      // When both edges arrive together the game can move first, e.g.
      // Down+A on Deposit selects Withdrawal. Keep the two in one poll.
      if (pressed & 240) {
        this.nativePress = number;
        return;
      }
      this.blocked = list.revision;
      this.id = `${list.revision}_${crypto.randomUUID()}`;
      return { type: "pick", revision: list.revision, row, id: this.id };
    }
    const direction = [64, 128, 32, 16].indexOf(pressed);
    const next = direction < 0 ? undefined : list.rows[row]?.[2 + direction];
    if (next === undefined || next < 0) {
      // B, Select, X and Y can close, sort or open another window.
      // Left/right and L/R can also turn pages.
      if (pressed & 0xc06 || (list.paged && pressed & 0x330)) this.nativePress = number;
      return;
    }
    this.move = { row: next, number };
    return "move";
  }
}
