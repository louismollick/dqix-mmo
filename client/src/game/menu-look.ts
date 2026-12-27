import type { LookReply, Member, MenuLook } from "@dqix/wire/menu";
import type { Decoder, DisplayGhost } from "@dqix/wire/stream";

// A look is valid across navigation and repeat opens until the actual
// outfit changes. Only a reply to the currently selected piece can show.
export class MenuLooks {
  #cache = new Map<string, DisplayGhost>();
  #next = 0;
  #pending: { id: number; key: string; revision: string } | undefined;
  #selected = "";
  #member: number | undefined;
  angle = 0;
  #target = 0;
  #last = 0;
  rotate(step: number) {
    this.#target -= (step * Math.PI) / 16;
  }
  turn(now: number, held: number) {
    const elapsed = Math.max(0, Math.min(50, now - this.#last));
    this.#last = now;
    const distance = (elapsed * Math.PI) / 960;
    if (held) this.#target -= (held & 512 ? -1 : 1) * distance;
    if (this.angle === this.#target) return false;
    this.angle += Math.max(-distance, Math.min(distance, this.#target - this.angle));
    return true;
  }
  constructor(private send: (request: MenuLook) => void) {}

  show(m: Member, piece: MenuLook["piece"], revision?: string) {
    if (m.id !== this.#member) this.angle = this.#target = 0;
    this.#member = m.id;
    const current = `${m.id}/${m.appearance}`;
    const key = piece ? `${current}/${piece.item}` : current;
    this.#selected = key;
    const model = this.#cache.get(key);
    if (!model && revision && (this.#pending?.key !== key || this.#pending.revision !== revision)) {
      const id = ++this.#next;
      this.#pending = { id, key, revision };
      this.send({ type: "menuLook", id, revision, member: m.id, piece });
    }
    return model ?? this.#cache.get(current);
  }
  hide() {
    this.#selected = "";
  }
  receive({ id, model }: LookReply, decoder: Decoder) {
    if (this.#pending?.id !== id) return false;
    const { key } = this.#pending;
    this.#pending = undefined;
    if (!model || key !== this.#selected) return false;
    if (this.#cache.size >= 48) this.#cache.delete(this.#cache.keys().next().value ?? "");
    this.#cache.set(key, decoder.look(Uint8Array.from(atob(model), (ch) => ch.charCodeAt(0))));
    return true;
  }
}
