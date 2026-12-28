import type { BattleRequest, BattleUpdate } from "@dqix/wire/battle";
import type { MenuFact } from "@dqix/wire/facts";
import { isTrade, type MenuRequest, type MenuState } from "@dqix/wire/menu";
import type { ActionReply } from "@dqix/wire/messages";
import { battleInput, battlePrompt } from "./battle.ts";
import { BUTTONS, type Input } from "./console.ts";
import type { Game } from "./game.ts";
import { closeMenu, menuRevision, openMenu, readMenu, submitMenu } from "./menu.ts";
import { menuChanges } from "./menu-offer.ts";

type Send = (message: MenuFact | ActionReply | BattleUpdate) => void;

// Each attachment gets its own revisions. A tab that lost ownership can
// replay a receipt, but cannot spend a choice on a different game or Visit.
export class MenuChannel {
  #state: MenuState | null = null;
  #sequence = 0;
  #hash: bigint | null = null;
  #room: string | undefined;
  #request: MenuRequest | BattleRequest | undefined;
  #offer: ReturnType<typeof battlePrompt>;
  #idleTicks = 0;
  #nativeInput: number | undefined;
  #itemsTicks: number | undefined;
  #revision = "";
  #started = false;
  #answer: ActionReply | undefined;
  constructor(
    private game: Game,
    private send: Send,
  ) {}

  receive(request: MenuRequest | BattleRequest) {
    const previous = this.game.receipts.find(request.id);
    if (previous) {
      this.send(previous);
      return;
    }
    if (this.#request) {
      if (request.id === this.#request.id) return;
      this.send({ type: "actionReply", id: request.id, reason: "busy" });
      return;
    }
    this.#request = request;
    return true;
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
  // When Important Items returns to the Items list, the browser already
  // knows that list. Park the game at its root before consuming more input.
  backToRoot(): Input | undefined {
    if (this.#itemsTicks === undefined || this.#itemsTicks >= 4) return;
    const c = this.game.console;
    if (c.game.field_root() !== -2) return;
    const task = c.view.getUint32(0x021d83ac, true);
    const page = c.view.getUint32(task + 0x1bb8, true);
    // The first tick on Important Items still builds its list.
    if (page === 10 && !c.view.getUint32(task + 0x1bc0, true)) return { buttons: 0 };
    if (page !== 3 || c.memory[task + 0x2485]) return;
    return { buttons: ++this.#itemsTicks <= 2 ? 0 : BUTTONS.b };
  }
  private finish(request: MenuRequest | BattleRequest, reason: ActionReply["reason"] | null) {
    const answer: ActionReply = {
      type: "actionReply",
      id: request.id,
      ...(reason && { reason }),
    };
    this.game.receipts.write(answer);
    this.#answer = answer;
    // A delayed request must not withdraw a newer turn already on screen.
    if (request.type !== "menu" && request.revision === this.#revision) this.#revision = "";
    return true;
  }
  // Returns an ordinary journal input. Only the live writer records the
  // result, once the native task (and any wireless lock) has settled.
  input(keys: Input, room?: string, number = 0): Input {
    const request = this.#request;
    if (!request || this.#answer) {
      // X can reach the game as raw input before the browser sees its
      // first field offer. Adopt that root just like a returning native page.
      const c = this.game.console;
      if (!c.fieldMenu) {
        if (c.game.field_root() > 0) {
          this.#nativeInput ??= number;
          return { buttons: 0, menu: "resume" };
        }
        if (this.#nativeInput !== undefined) this.#nativeInput = number;
      }
      // A confirm sent during playback can reach the very first command
      // tick, before publish has even seen the offer.
      if (!this.game.console.game.battle_choosing()) this.#idleTicks = 0;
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
        this.#offer && request.revision === this.#revision && room === this.#room
          ? battleInput(this.game.console, this.#offer, request)
          : { reason: "stale" as const };
      return {
        ...("input" in result ? result.input : { buttons: 0 }),
        commit: () => this.finish(request, "reason" in result ? result.reason : null),
      };
    }
    const { id, action, revision } = request;
    const c = this.game.console;
    const opening = action.kind === "openMenu";
    const closing = action.kind === "closeMenu";
    const first = !this.#started;
    // The inventory hash does not include the merchant's price table.
    // Recheck the selected quote before allowing a charge or a sale.
    const shop = this.#state?.menu.shop;
    if (first && shop && (action.kind === "buy" || action.kind === "sell") && c.game.shop_root()) {
      const buying = action.kind === "buy";
      const item = buying ? action.item : action.from.item;
      const price = buying ? shop.stock.find((r) => r.item === item)?.price : shop.sales[item]?.price;
      if (price !== undefined) {
        const entry = c.game.shop_item(item);
        if (!entry || price !== (buying ? c.game.shop_price(entry) : c.view.getUint16(entry + 26, true)))
          this.#hash = null;
      }
    }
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
        let reason: ActionReply["reason"] | null;
        if (stale) reason = "stale";
        else if (opening) {
          if (c.fieldMenu && !c.fieldMenu.ready) return;
          reason = c.fieldMenu ? null : "closed";
        } else if (closing) {
          if (c.fieldMenu) return;
          reason = null;
        } else {
          const result = c.menuResults.find((r) => r.id === id);
          if (!result) return;
          reason = result.reason;
        }
        if (interrupted) reason = "stale";
        if (!reason && action.kind.startsWith("native")) {
          this.#nativeInput = number;
          this.#itemsTicks = action.kind === "nativePage" && action.page === "important" ? 0 : undefined;
        }
        return this.finish(request, reason);
      },
    };
  }
  // Called only after the frame (the whole group in a Visit) commits.
  publish(room?: string) {
    const reply = this.#answer;
    const menuReply = this.#request?.type === "menu" ? reply : undefined;
    if (reply) {
      if (!menuReply) this.send(reply);
      this.#answer = undefined;
      this.#request = undefined;
      this.#started = false;
    }
    const offer = battlePrompt(this.game.console);
    if (offer !== this.#offer || (offer && (!this.#revision || room !== this.#room))) {
      this.#offer = offer;
      this.#revision = crypto.randomUUID();
      this.send({ type: "battlePrompt", prompt: offer ? { ...offer, revision: this.#revision } : null });
    }
    if (this.#started) return;
    const changed = this.changed(room);
    if (!changed && !menuReply) return;
    const before = this.#state;
    const state = changed || (menuReply && menuReply.reason !== "stale") ? this.refresh(room) : before;
    if (!before && !state && !menuReply) return;
    const afterInput = this.#nativeInput;
    const items = !!this.#itemsTicks;
    if (!menuReply) {
      this.#itemsTicks = undefined;
      this.#nativeInput = undefined;
    }
    this.send({
      type: "menuOffer",
      sequence: ++this.#sequence,
      previous: before?.revision ?? null,
      ...(menuReply && { reply: menuReply }),
      ...(!menuReply && state?.open && !state.menu.shop && afterInput !== undefined && { afterInput, items }),
      ...(state
        ? {
            revision: state.revision,
            open: state.open,
            language: state.language,
            changes: menuChanges(before?.menu, state.menu),
          }
        : { revision: null }),
    });
  }
}
