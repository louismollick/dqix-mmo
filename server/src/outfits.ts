import { MODEL_CONFIG } from "@dqix/wire/commands";
import type { MenuLook, MenuState } from "@dqix/wire/menu";
import { MODEL } from "@dqix/wire/model";
import { encodeLook } from "@dqix/wire/stream";
import { Console } from "./console.ts";
import { slices } from "./creation.ts";
import type { Game } from "./game.ts";
import { modelOf } from "./ghost.ts";
import { mayOpen, openMenu, readMenu, slots } from "./menu.ts";

function appearance(c: Console, member: number) {
  const word = (at: number) => c.view.getUint32(at, true);
  return word(word(0x020f33d8 + 8 + member * 4) + 0x150) + 0x488;
}

// Overlay 5 draws a perspective character, then its flat equipment windows.
// Only the character's model commands and their named textures leave here.
function portrait(c: Console) {
  if (c.memory[0x01ffd364] !== 5) return;
  const at = c.view.getUint32(c.game.gDrawn.value, true);
  const words = new Uint32Array(c.memory.buffer, at + 4, c.view.getUint32(at, true));
  let start = -1,
    end = 0;
  for (let i = 0; i < words.length; ) {
    const header = words[i] ?? 0;
    const next = i + 1 + (header >>> 8);
    if (header === MODEL_CONFIG && words[i + 12] === 0xfffff000 && start < 0) start = i;
    if ((header & 255) === MODEL) end = next;
    i = next;
  }
  if (start < 0 || end <= start) return;
  const model = modelOf(words.subarray(start, end), c);
  if (model) return Buffer.from(encodeLook(model)).toString("base64");
}

// One reusable, isolated fitting room. Never tick or copy a Visit seat.
// If the first request after startup is from a Visit, boot a solo console
// from a portable save. Once dressed, only the 28 appearance bytes vary.
export class Outfits {
  #tail = Promise.resolve();
  #cache = new Map<string, string>();
  #room: { c: Console; start: Uint8Array; at: number; solo: boolean } | undefined;

  request(game: Game, state: MenuState, request: MenuLook, active: () => boolean) {
    const { member, piece } = request;
    if (
      !state.open ||
      request.revision !== state.revision ||
      !state.menu.members.some((m) => m.id === member && m.selectable)
    )
      return;
    if (
      piece &&
      !state.menu.wardrobe
        .find((w) => w.slot === piece.slot)
        ?.stacks.some(
          (s) => s.item === piece.item && s.count && s.choices.some((v) => v.member === member && !v.refusal),
        )
    )
      return;
    const source = game.console;
    const from = appearance(source, member);
    const packed = source.memory.slice(from, from + 28);
    if (piece) new DataView(packed.buffer).setInt16(2 * slots[piece.slot], piece.item, true);

    const key = Buffer.from(packed).toString("base64");
    const job = this.#tail.then(async () => {
      if (!active()) return;
      const hit = this.#cache.get(key);
      if (hit) return hit;
      const pause = slices();
      this.#room ??= await this.prepare(game, pause);
      const { c, start, at, solo } = this.#room;
      if (!active()) return;
      c.restore(start);
      c.memory.set(packed, at);
      await pause();
      c.fieldMenu = {
        ready: true,
        closing: false,
        ticks: 0,
        route: {
          ticks: 0,
          path: solo
            ? [[1, 1]]
            : [
                [1, 1],
                [2, 0],
              ],
        },
      };
      for (let i = 0; i < 135 && active(); i++) {
        c.frame({ buttons: 0 });
        const data = portrait(c);
        if (data) {
          if (this.#cache.size >= 32) this.#cache.delete(this.#cache.keys().next().value ?? "");
          this.#cache.set(key, data);
          return data;
        }
        await pause();
      }
    });
    this.#tail = job.then(
      () => {},
      () => {
        this.#room = undefined;
      },
    );
    return job;
  }

  private async prepare(game: Game, pause: ReturnType<typeof slices>) {
    const source = game.console;
    let c: Console;
    if (source.receiveParty) {
      const row = game.db
        .query<{ save: Uint8Array | null }, [string]>("SELECT save FROM heroes WHERE id=?")
        .get(game.hero);
      if (!row?.save) throw Error("No saved field");
      c = new Console(source.models.program, { save: row.save, bootTime: 0 });
      for (let i = 0; i < 2400 && !mayOpen(c); i++) {
        c.frame({ buttons: i % 24 < 4 ? 1 : 0 });
        await pause();
      }
      c.frame(openMenu);
      for (let i = 0; i < 60 && !c.fieldMenu?.ready; i++) {
        c.frame({ buttons: 0 });
        await pause();
      }
    } else c = source.copy();
    const members = readMenu(c)?.members.filter((m) => m.selectable);
    if (!members?.[0] || c.game.field_root() <= 0) throw Error("No equipment stage");
    return { c, start: c.state(), at: appearance(c, members[0].id), solo: members.length === 1 };
  }
}
