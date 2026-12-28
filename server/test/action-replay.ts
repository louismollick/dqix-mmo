import type { BattlePrompt, BattleRequest } from "@dqix/wire/battle";
import type { MenuRequest, MenuState } from "@dqix/wire/menu";
import type { ActionReply, MenuAnswer } from "@dqix/wire/messages";
import { BattlePlan } from "../../client/src/game/battle-plan.ts";
import { DialoguePlayer, HeldButtons } from "../../client/src/game/dialogue.ts";
import { BrowserMenu } from "../../client/src/game/field-menu.ts";
import { ListCursor } from "../../client/src/game/list.ts";
import { MenuStream } from "../../client/src/game/menu-stream.ts";
import { readGlyphs } from "../../client/src/render/fonts.ts";
import { battlePrompt } from "../src/battle.ts";
import { BUTTONS, type Console } from "../src/console.ts";
import { Conversation } from "../src/dialogue.ts";
import type { Game } from "../src/game.ts";
import { Controls, parseMessage } from "../src/input.ts";
import { mayOpen } from "../src/menu.ts";
import { MenuChannel } from "../src/menu-channel.ts";
import { commitPlayer, isPlayerAction, publishPlayer, receiveAction } from "../src/player.ts";
import { readVitals } from "../src/vitals.ts";

// One browser attachment, using the same input priority and post-commit
// publication order as the socket. A receipt alone is not proof of progress.
export class Replay {
  readonly controls = new Controls();
  readonly menus: MenuChannel;
  readonly conversation: Conversation;
  battle?: BattlePrompt | null;
  state?: MenuState | null;
  private reply: ActionReply | undefined;
  speech: ReturnType<Conversation["show"]>;
  constructor(readonly game: Game) {
    this.conversation = new Conversation(game.hero);
    const stream = new MenuStream();
    this.menus = new MenuChannel(game, (m) => {
      if (m.type === "battlePrompt") this.battle = m.prompt;
      else {
        const event = stream.receive(m);
        if (event.type === "actionReply") this.reply = event;
        this.state = event.state;
      }
    });
    this.publish();
  }

  private publish() {
    this.speech = publishPlayer(this.game, this, (reply) => {
      this.reply = reply;
    })?.speech;
  }

  tick(buttons = 0) {
    if (buttons !== this.controls.held.buttons)
      this.controls.queue({ type: "input", buttons, number: this.game.frame + 1 });
    commitPlayer(this.game, this);
    this.publish();
  }

  send(request: BattleRequest | MenuRequest | MenuAnswer) {
    const m = parseMessage(JSON.stringify(request));
    this.reply = undefined;
    if (!m || m.type === "invalidAction" || !isPlayerAction(m)) throw Error("Rejected wire message");
    const reply = receiveAction(this.game, this, m);
    if (reply) this.reply = reply;
    // An advance can be queued during a scripted pause (391 ticks in
    // the quest recordings). All other commands settle much sooner.
    const limit = m.type === "advance" ? 600 : 180;
    for (let i = 0; i < limit && !this.reply; i++) this.tick();
    const answer: ActionReply | undefined = this.reply;
    if (!answer || answer.id !== request.id || answer.reason)
      throw Error(`${request.type}: ${answer?.reason ?? "no matching receipt"}`);
    return answer;
  }
}

const state = 0x020f33d8;
export function battleState(c: Console) {
  const word = (at: number) => c.view.getUint32(at, true);
  const manager = word(word(state) + 0x3718);
  const scene = word(manager + 0x6ac);
  const battle = scene && word(scene + 0x29c);
  return {
    phase: scene && word(scene + 0xea8),
    round: battle && word(battle + 0x8e20),
    random: scene && c.view.getBigUint64(word(manager + 0x6b0), true),
  };
}

export function progress(c: Console) {
  const bytes = (at: number, size: number) => c.memory.subarray(at, at + size);
  const party = state + 0x2a04;
  const word = (at: number) => c.view.getUint32(at, true);
  const battle = battleState(c);
  return {
    place: c.view.getUint16(0x020fb3f0, true),
    vitals: readVitals(c, true),
    members: bytes(state + 0x474, 4 * 0x964),
    items: bytes(party + 12, 0x1c8),
    gear: bytes(party + 0x1d4, 0xbd0),
    gold: bytes(party + 0xf68, 8),
    story: bytes(state + 0x5cb0, 16),
    flags: bytes(0x02108844, 0x333),
    quests: bytes(0x02109418, 0x178),
    random: c.view.getBigUint64(0x02108ddc, true),
    battle,
    enemies:
      battle.phase &&
      Array.from({ length: 8 }, (_, i) => {
        const actor = word(state + 8 + (192 + i) * 4);
        return actor && c.view.getUint16(word(actor + 0x138), true);
      }),
    prompt: battlePrompt(c),
  };
}

export function compareProgress(raw: Console, browser: Console) {
  const expected = progress(raw),
    actual = progress(browser);
  for (const key of Object.keys(expected) as (keyof typeof expected)[])
    if (!Bun.deepEquals(expected[key], actual[key])) throw Error(`Action changed ${key}`);
}

// Keep the original route in charge of its own timing, including its
// encounter seeds. Fork only when the player starts answering an offer.
export function checkActions(game: Game) {
  const c = game.console;
  const { rom } = c.models.program;
  const glyphs = readGlyphs(rom.file("data/pack_lv5/fi_s7.bin"), rom.file("data/pack_lv5/fd_s7.bin"));
  const table = rom.file("data/pack_lv5/fi_me.bin");
  const font = {
    family: "Test",
    weight: 600,
    glyphs: readGlyphs(table, rom.file("data/pack_lv5/fd_me.bin")),
  };
  const seen = new Set<MenuRequest["action"]["kind"] | MenuAnswer["type"] | BattleRequest["type"]>();
  let held = 0;
  let pending: ((buttons: number, edge: number) => boolean) | undefined;
  let ticks = 0;
  function fork(raw: Console) {
    c.restore(raw.state());
    return new Replay(game);
  }

  function turn(raw: Console, client: Replay, prompt: BattlePrompt) {
    const plan = new BattlePlan(prompt);
    const round = battleState(raw).round;
    function done(branch: Console) {
      const current = battleState(branch);
      return (
        current.round === round + 1 &&
        (branch.game.battle_prompt() || current.phase === 9 || current.phase === 10)
      );
    }
    return (_: number, edge: number) => {
      if (plan.page === "sent") {
        if (!done(raw)) return false;
        compareProgress(raw, c);
        return true;
      }
      const request = plan.press(edge);
      if (!request) return false;
      client.send(request);
      seen.add(request.type);
      for (let i = 0; i < 100 && battleState(c).round === round; i++) client.tick();
      if (battleState(c).round !== round + 1) throw Error("Accepted turn did not start");
      // A repeated A during playback could select Fight on the very
      // frame the next offer opens, hiding a stalled round.
      for (let i = 0; i < 4000 && !done(c); i++) client.tick();
      if (!done(c)) throw Error("No next turn or battle result");
      return false;
    };
  }

  function menu(raw: Console, client: Replay) {
    const requests: MenuRequest[] = [];
    const ui = new BrowserMenu(
      rom,
      { family: "Test", weight: 600, glyphs },
      (m) => requests.push(m),
      () => {},
    );
    if (!client.state) throw Error("Missing browser menu");
    ui.receive({ type: "menuState", state: client.state });
    const start = game.frame;
    let closing = false;
    let handover = 0;
    const page = (branch: Console) => branch.view.getUint32(handover + 0x1bb8, true);
    return (buttons: number, edge: number) => {
      if (closing && game.frame === start + ticks - 1 && raw.game.party_ready(0) && c.game.party_ready(0)) {
        compareProgress(raw, c);
        return true;
      }
      if (handover) {
        // Both forks have the same menu object. Match its destination
        // page before the original starts the next animation.
        if (page(raw) !== page(c)) return false;
        compareProgress(raw, c);
        return true;
      }
      // The recording ends each leg by choosing Quick Save in Misc. Only
      // the original has that row, one below Volume and before Call to Arms.
      if (!closing && ui.page === "misc" && edge & BUTTONS.a) {
        const root = c.game.field_root();
        const saveRow = client.state?.menu.skills ? 6 : 5;
        if (
          root > 0 &&
          raw.view.getUint32(root + 0x1bb8, true) === 21 &&
          raw.view.getInt16(root + 0x1bfe, true) === saveRow
        ) {
          compareProgress(raw, c);
          return true;
        }
      }
      ui.buttons.change(buttons);
      ui.input();
      for (const request of requests.splice(0)) {
        const { kind } = request.action;
        if (kind === "nativePage") handover = c.game.field_root();
        ui.receive({ ...client.send(request), state: client.state ?? null });
        seen.add(kind);
        if (kind === "closeMenu") closing = true;
        if (kind === "leaveShop") {
          if (c.game.shop_root()) throw Error("Still shopping after leaving");
          closing = true;
        }
        if (kind === "nativePage" && (handover <= 0 || c.fieldMenu || page(c) <= 1))
          throw Error("Native menu did not take control");
      }
      if (game.frame < start + ticks) client.tick(closing ? buttons : 0);
      return false;
    };
  }

  const original = new Conversation("buttons");
  function answer(raw: Console, client: Replay, edge: number) {
    const list = original.list;
    const queue: MenuAnswer[] = [];
    const dialogue = new DialoguePlayer(
      table,
      font,
      [],
      () => {},
      (m) => queue.push(m),
      () => {},
    );
    dialogue.show(client.speech, game.frame + 1, 0);
    dialogue.tick(0);
    if (list?.pick && edge & BUTTONS.a) {
      const keys = new HeldButtons();
      const cursor = new ListCursor(keys);
      cursor.show(client.conversation.list, 0, game.frame);
      keys.change(edge);
      const pick = cursor.input(edge, 1);
      if (!pick || typeof pick === "string" || pick.row !== list.cursor)
        throw Error("Different list selection");
      dialogue.pick(pick);
    } else {
      const speech = client.speech;
      if (!speech?.prompt && speech?.page.end !== "next" && speech?.page.end !== "close") return;
      dialogue.input(edge, undefined, 0);
    }
    const action = queue[0];
    if (!action) throw Error("Browser did not answer the prompt");
    const { revision } = action;
    const oldPage = raw.messagePage;
    if (!dialogue.reply(client.send(action))) throw Error("Browser did not recognise receipt");
    seen.add(action.type);
    // A named advance waits through a scripted pause. The DS ignores
    // early taps until the next edge, sometimes hundreds of ticks later.
    // Compare after both handlers have moved past the same window.
    for (let i = 0; i < 12; i++) client.tick();
    let settled = 0;
    return () => {
      const next = original.show(raw, ticks);
      const waiting =
        action.type === "pick"
          ? original.list?.revision === list?.revision
          : next && raw.messagePage === oldPage;
      if (!settled && waiting) {
        if (ticks > 600) throw Error("Recorded answer did not advance");
        return false;
      }
      if (++settled <= 12) return false;
      if (client.conversation.list?.revision === revision || client.speech?.page.revision === revision)
        throw Error(`Stuck after ${action.type}`);
      compareProgress(raw, c);
      if (
        !Bun.deepEquals(next?.page.glyphs, client.speech?.page.glyphs) ||
        !Bun.deepEquals(next?.prompt, client.speech?.prompt) ||
        !Bun.deepEquals(original.list?.rows, client.conversation.list?.rows)
      )
        throw Error(`Different prompt after ${action.type}`);
      return true;
    };
  }
  function frame(raw: Console, buttons: number) {
    const edge = buttons & ~held;
    held = buttons;
    if (pending) {
      if (++ticks > 5000) throw Error("Replay did not leave the prompt");
      if (!pending(buttons, edge)) return;
      pending = undefined;
    }
    if (edge) {
      if (raw.game.battle_prompt()) {
        // Some routes keep tapping Back during the entrance animation,
        // then align the rolls before choosing Fight.
        if (edge === BUTTONS.b) return;
        const client = fork(raw);
        if (!client.battle) throw Error("Missing browser battle prompt");
        pending = turn(raw, client, client.battle);
      } else if ((edge & BUTTONS.x && mayOpen(raw)) || raw.game.shop_root()) {
        pending = menu(raw, fork(raw));
      } else if (edge & (BUTTONS.a | BUTTONS.b)) {
        const speech = original.show(raw, 0);
        const list = original.list;
        if (!list?.pick && !speech?.waiting) return;
        pending = answer(raw, fork(raw), edge);
      }
      ticks = 1;
      pending?.(buttons, edge);
    }
  }
  return {
    frame,
    seen,
    finish() {
      if (pending) throw Error("Unfinished replay action");
      held = 0;
    },
  };
}
