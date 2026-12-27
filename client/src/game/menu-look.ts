import type { LookReply, Member, MenuLook } from "@dqix/wire/menu";
import type { Decoder, DisplayGhost } from "@dqix/wire/stream";

// A look is valid across navigation and repeat opens until the actual
// outfit changes. Only a reply to the currently selected piece can show.
export class MenuLooks {
  #cache = new Map<string, DisplayGhost>();
  #next = 0;
  #pending: { id: number; key: string; revision: string } | undefined;
  #selected = "";
  angle = 0;
  constructor(private send: (request: MenuLook) => void) {}

  show(m: Member, piece: MenuLook["piece"], revision?: string) {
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
