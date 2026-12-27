import type { BattleRequest, BattleUpdate } from "@dqix/wire/battle";
import { isTrade, type MenuRequest, type MenuState, type MenuUpdate } from "@dqix/wire/menu";
import type { ActionReply } from "@dqix/wire/messages";
import { battleInput, battlePrompt } from "./battle.ts";
import type { Input } from "./console.ts";
import type { Game } from "./game.ts";
import { closeMenu, menuRevision, openMenu, readMenu, submitMenu } from "./menu.ts";

type Send = (message: MenuUpdate | ActionReply | BattleUpdate) => void;

// Each attachment gets its own revisions. A tab that lost ownership can
// replay a receipt, but cannot spend a choice on a different game or Visit.
export class MenuChannel {
  #state: MenuState | null = null;
  #hash: bigint | null = null;
  #room: string | undefined;
  #request: MenuRequest | BattleRequest | undefined;
  #offer: ReturnType<typeof battlePrompt>;
  #classic = false;
  #idleTicks = 0;
  #nativeInput: number | undefined;
  #revision = "";
  #started = false;
  #answer: ActionReply | undefined;
  constructor(
    private game: Game,
    private send: Send,
  ) {}

  set classic(value: boolean) {
    // Even a switch back within this tick has discarded the browser plan.
    if (this.#classic === value) return;
    this.#classic = value;
    this.#nativeInput = undefined;
    this.#revision = "";
    this.#idleTicks = 0;
  }
  openState(revision: string) {
    if (
      this.#state?.open &&
      !this.#state.menu.shop &&
      this.#state.revision === revision &&
      !this.#request &&
      !this.changed(this.#room)
    )
      return this.#state;
  }
  receive(request: MenuRequest | BattleRequest) {
    const previous = this.game.receipts.find(request.id);
    if (previous) {
      this.send({ ...previous, state: this.#state });
      return;
    }
    if (this.#request) {
      if (request.id === this.#request.id) return;
      this.send({ type: "actionReply", id: request.id, reason: "busy", state: this.#state });
      return;
    }
    this.#request = request;
  }
  private changed(room?: string) {
    const c = this.game.console;
    return (
      room !== this.#room ||
      this.#hash !== menuRevision(c) ||
      !!this.#state?.open !== !!(c.fieldMenu || this.#state?.menu.shop)
    );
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
          open: !!(c.fieldMenu || menu.shop),
          menu,
        }
      : null;
    return this.#state;
  }
  // Returns an ordinary journal input. Only the live writer records the
  // result, once the native task (and any wireless lock) has settled.
  input(keys: Input, room?: string, number = 0): Input {
    const request = this.#request;
    if (!request || this.#answer) {
      if (this.#nativeInput !== undefined && !this.game.console.fieldMenu) {
        if (this.game.console.game.field_root() > 0) return { buttons: 0, menu: "resume" };
        this.#nativeInput = number;
      }
      // A confirm sent during playback can reach the very first command
      // tick, before publish has even seen the offer. Classic still uses it.
      if (this.#classic || !this.game.console.game.battle_choosing()) this.#idleTicks = 0;
      else if (this.#idleTicks < 60) {
        // Local plans send no raw presses. After a second of neutral input,
        // let a client that never took over continue with native controls.
        if (keys.buttons || keys.touch) return { buttons: 0 };
        this.#idleTicks++;
      }
      return keys;
    }
    this.#idleTicks = 0;
    if (request.type !== "menu") {
      const result =
        !this.#classic && this.#offer && request.revision === this.#revision && room === this.#room
          ? battleInput(this.game.console, this.#offer, request)
          : { reason: "stale" as const };
      return {
        ...("input" in result ? result.input : { buttons: 0 }),
        commit: () => {
          const answer: ActionReply = {
            type: "actionReply",
            id: request.id,
            ...("reason" in result && { reason: result.reason }),
          };
          this.game.receipts.write(answer);
          this.#answer = answer;
          this.#revision = "";
          return true;
        },
      };
    }
    const { id, action, revision } = request;
    const c = this.game.console;
    const opening = action.kind === "openMenu";
    const closing = action.kind === "closeMenu";
    const first = !this.#started;
    const stale =
      first &&
      (!this.#state ||
        room !== this.#room ||
        (!opening && !closing && (revision !== this.#state.revision || this.changed(room))) ||
        !!this.#state.menu.shop !== isTrade(action) ||
        this.#state.open === opening);
    this.#started = true;
    const interrupted = !first && c.fieldMenu?.waiting && room !== this.#room;
    const next = interrupted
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
        if (!reason && !this.#classic && action.kind.startsWith("native")) this.#nativeInput = number;
        const state = this.refresh(room);
        const answer: ActionReply = { type: "actionReply", id, state, ...(reason && { reason }) };
        this.game.receipts.write(answer);
        this.#answer = answer;
        return true;
      },
    };
  }
  // Called only after the frame (the whole group in a Visit) commits.
  publish(room?: string) {
    if (this.#answer) {
      this.send(this.#answer);
      this.#answer = undefined;
      this.#request = undefined;
      this.#started = false;
    }
    const offer = this.#classic ? undefined : battlePrompt(this.game.console);
    if (offer !== this.#offer || (offer && (!this.#revision || room !== this.#room))) {
      this.#offer = offer;
      this.#revision = crypto.randomUUID();
      this.send({ type: "battlePrompt", prompt: offer ? { ...offer, revision: this.#revision } : null });
    }
    if (this.#started || !this.changed(room)) return;
    const before = this.#state;
    const state = this.refresh(room);
    if (state || before) {
      const afterInput = this.#nativeInput;
      this.#nativeInput = undefined;
      this.send({
        type: "menuState",
        state,
        ...(state?.open && !state.menu.shop && afterInput !== undefined && { afterInput }),
      });
    }
  }
}
