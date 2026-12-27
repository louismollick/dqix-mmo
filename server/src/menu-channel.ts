import type { MenuRequest, MenuState, MenuUpdate } from "@dqix/wire/menu";
import type { ActionReply } from "@dqix/wire/messages";
import type { Input } from "./console.ts";
import type { Game } from "./game.ts";
import { closeMenu, menuRevision, openMenu, readMenu, submitMenu } from "./menu.ts";

type Send = (message: MenuUpdate | ActionReply) => void;

// Each attachment gets its own revisions. A tab that lost ownership can
// replay a receipt, but cannot spend a choice on a different game or Visit.
export class MenuChannel {
  #state: MenuState | null = null;
  #hash: bigint | null = null;
  #room: string | undefined;
  #request: MenuRequest | undefined;
  #started = false;
  #answer: ActionReply | undefined;
  #cancel: MenuRequest | undefined;
  #cancelled: ActionReply | undefined;
  constructor(
    private game: Game,
    private send: Send,
  ) {}

  openState(revision: string) {
    if (this.#state?.open && this.#state.revision === revision && !this.#request && !this.changed(this.#room))
      return this.#state;
  }
  receive(request: MenuRequest) {
    const previous = this.game.receipts.find(request.id);
    if (previous) {
      this.send({ ...previous, state: this.#state });
      return;
    }
    if (this.#request) {
      if (request.id === this.#request.id || request.id === this.#cancel?.id) return;
      if (
        request.action.kind === "closeMenu" &&
        this.game.console.fieldMenu?.waiting &&
        !this.#cancel &&
        this.#state?.revision === request.revision
      ) {
        this.#cancel = request;
        return;
      }
      // A refused second command has no journal input of its own.
      const reply: ActionReply = { type: "actionReply", id: request.id, reason: "busy", state: null };
      this.game.db.transaction(() => this.game.receipts.write(reply))();
      this.send(reply);
      return;
    }
    this.#request = request;
  }
  private changed(room?: string) {
    const c = this.game.console;
    return room !== this.#room || this.#hash !== menuRevision(c) || !!this.#state?.open !== !!c.fieldMenu;
  }
  private refresh(room?: string) {
    const c = this.game.console;
    this.#hash = menuRevision(c);
    this.#room = room;
    const menu = this.#hash === null ? null : readMenu(c);
    this.#state = menu
      ? {
          revision: crypto.randomUUID(),
          language: c.view.getUint32(c.game.gInput.value + 28, true),
          open: !!c.fieldMenu,
          menu,
        }
      : null;
    return this.#state;
  }
  // Returns an ordinary journal input. Only the live writer records the
  // result, once the native task (and any wireless lock) has settled.
  input(keys: Input, room?: string): Input {
    const request = this.#request;
    if (!request || this.#answer) return keys;
    const { id, action, revision } = request;
    const c = this.game.console;
    const opening = action.kind === "openMenu";
    const closing = action.kind === "closeMenu";
    const first = !this.#started;
    const stale =
      first &&
      (!this.#state ||
        revision !== this.#state.revision ||
        this.changed(room) ||
        this.#state.open === opening);
    this.#started = true;
    const interrupted = !first && c.fieldMenu?.waiting && room !== this.#room;
    const next =
      interrupted || this.#cancel
        ? closeMenu
        : stale || !first
          ? { buttons: 0 }
          : opening
            ? openMenu
            : closing
              ? closeMenu
              : submitMenu(action);
    return {
      ...next,
      ...(!stale && first && !opening && !closing && { menuId: id }),
      commit: () => {
        if (this.#cancel && !this.#cancelled) {
          this.#cancelled = { type: "actionReply", id, state: null, reason: "closed" };
          this.game.receipts.write(this.#cancelled);
        }
        if (this.#cancel) {
          if (c.fieldMenu) return;
          this.#answer = { type: "actionReply", id: this.#cancel.id, state: this.refresh(room) };
          this.game.receipts.write(this.#answer);
          return;
        }
        const result = c.menuResults.find((r) => r.id === id);
        if (!stale) {
          if (opening && c.fieldMenu && !c.fieldMenu.ready) return;
          if (closing && c.fieldMenu) return;
          if (!opening && !closing && !result) return;
        }
        const reason =
          stale || interrupted
            ? "stale"
            : closing
              ? null
              : opening
                ? c.fieldMenu?.ready
                  ? null
                  : "closed"
                : result?.reason;
        const state = this.refresh(room);
        const answer: ActionReply = { type: "actionReply", id, state, ...(reason && { reason }) };
        this.game.receipts.write(answer);
        this.#answer = answer;
      },
    };
  }
  // Called only after the frame (the whole group in a Visit) commits.
  publish(room?: string) {
    if (this.#answer) {
      if (this.#cancelled) this.send(this.#cancelled);
      this.#cancel = this.#cancelled = undefined;
      this.send(this.#answer);
      this.#answer = undefined;
      this.#request = undefined;
      this.#started = false;
    }
    if (this.#started || !this.changed(room)) return;
    const before = this.#state;
    const state = this.refresh(room);
    if (state || before) this.send({ type: "menuState", state });
  }
}
