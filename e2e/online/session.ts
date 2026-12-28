import { readFileSync } from "node:fs";
import type { BattleUpdate } from "../../packages/wire/src/battle.ts";
import type { MenuFact } from "../../packages/wire/src/facts.ts";
import { type ActionReply, FRAME_MS, type MenuAnswer } from "../../packages/wire/src/messages.ts";
import { Encoder } from "../../packages/wire/src/stream.ts";
import { Accounts, openDatabase } from "../../server/src/accounts.ts";
import { BUTTONS, Console, loadProgram } from "../../server/src/console.ts";
import { Conversation } from "../../server/src/dialogue.ts";
import { Game } from "../../server/src/game.ts";
import { FieldModels } from "../../server/src/ghost.ts";
import { Controls, parseMessage } from "../../server/src/input.ts";
import { MenuChannel } from "../../server/src/menu-channel.ts";
import {
  commitPlayer,
  isPlayerAction,
  type Player,
  publishPlayer,
  receiveAction,
} from "../../server/src/player.ts";
import { storable } from "../../server/src/save.ts";
import { battleState, compareProgress } from "../../server/test/action-replay.ts";
import { bootTime } from "../../server/test/replay.ts";
import { connect } from "./worker.ts";

export const program = loadProgram(process.env.DQIX_ROM ?? "", "");
Date.now = () => bootTime * 1000;
const base = process.env.DQIX_BASE_SAVE ?? "";

function pressMask(name: string) {
  const { a, b, x, up, down, left, right } = BUTTONS;
  if (name === "openMenu") return x;
  if (name === "closeMenu") return b | x;
  if (name === "advance") return a | b | x | up | down | left | right;
  // B can leave a shop or send an already confirmed purchase to the bag.
  if (name === "choose" || name === "leaveShop" || name === "buy") return a | b | x;
  return a | x;
}

export function field(file = base) {
  const c = new Console(program, { bootTime, language: 1, save: readFileSync(file) });
  for (let i = 0; i < 2400 && !c.game.party_ready(0); i++) c.frame({ buttons: i % 24 < 4 ? BUTTONS.a : 0 });
  if (!c.game.party_ready(0)) throw Error("Not on field");
  return c;
}

export class Session {
  game!: Game;
  player!: Player;
  wire!: Awaited<ReturnType<typeof connect>>;
  private encoder!: Encoder;
  private listen = true;
  readonly answers: MenuAnswer[] = [];
  readonly actions: string[] = [];
  private pending = new Map<string, string>();
  private choices: number[] = [];
  private requests = new Map<string, string>();
  private retryOpen = false;
  xArrival: number | undefined;
  private turn: { round: number; deadline: number; cancel?: boolean } | undefined;
  ticks = 0;
  get c() {
    return this.game.console;
  }
  get screen() {
    return this.wire.layout;
  }
  get advancing() {
    return [...this.pending.values()].includes("advance");
  }
  get ready() {
    return !!this.c.game.party_field_ready() && !this.c.game.field_root();
  }
  get status() {
    return `screen=${this.screen?.layout} map=${!!this.screen?.map} ready=${this.ready} root=${Math.sign(this.c.game.field_root())} local=${!!this.c.fieldMenu?.ready} actions=${this.actions.slice(-5)}`;
  }
  async start(c: Console, delay = () => 56) {
    const db = openDatabase(":memory:"),
      accounts = new Accounts(db);
    const save = storable(c.save, null) ? c.save : readFileSync(base);
    const hero = accounts.list(accounts.provision(save).id)[0]?.id;
    if (!hero) throw Error("No test Hero");
    this.game = await Game.open(db, program, hero, save);
    this.c.restore(c.state());
    this.game.checkpoint();
    this.delay = delay;
    await this.attach();
  }
  private delay = () => 56;
  async attach(restart = false, ticks = 24, initial?: Parameters<typeof connect>[3]) {
    const { db, hero } = this.game;
    if (restart) {
      const before = this.c;
      this.game = await Game.open(db, program, hero, before.save);
      compareProgress(before, this.c);
    }
    this.pending.clear();
    this.retryOpen = false;
    this.listen = true;
    this.player = {
      controls: new Controls(),
      conversation: new Conversation(hero),
      closeMenuOnResume: !!this.c.fieldMenu,
    };
    this.encoder = new Encoder(program.art);
    this.wire = await connect((s) => this.receive(s), this.delay, this.answers, initial);
    const background = this.game.background();
    if (background) this.wire.send(background);
    await this.run(ticks);
  }
  private send = (message: ActionReply | MenuFact | BattleUpdate) => {
    const reply =
      message.type === "menuOffer" ? message.reply : message.type === "actionReply" ? message : undefined;
    if (reply) {
      const { id, reason } = reply;
      const action = this.pending.get(id);
      if (!action) throw Error("Unexpected receipt");
      this.pending.delete(id);
      this.retryOpen = action === "openMenu" && reason === "stale";
      if (!reason) {
        if (["advance", "choose", "pick"].includes(action)) {
          if (this.c.answer?.id !== id) throw Error("Uncommitted answer");
        } else if (!this.game.receipts.find(id)) throw Error("Missing durable receipt");
      }
      if (reason) this.actions.push(reason);
    }
    this.wire.send(JSON.stringify(message));
  };
  private receive(s: string) {
    const m = parseMessage(s),
      p = this.player;
    if (!m || m.type === "invalidAction") throw Error("Bad client message");
    // This tick's input has arrived but its frame has not run yet.
    if ((m.type === "input" && m.buttons & BUTTONS.x) || (m.type === "menu" && m.action.kind === "openMenu"))
      this.xArrival ??= this.ticks - 1;
    if (m.type === "menus") p.menus ??= new MenuChannel(this.game, this.send);
    if (m.type === "input" && !p.controls.queue(m)) throw Error("Rejected input");
    if (m.type === "listen") this.listen = true;
    if (isPlayerAction(m)) {
      const name = m.type === "menu" ? m.action.kind : m.type === "battleMenu" ? m.page : m.type;
      this.actions.push(name);
      const prior = this.requests.get(m.id);
      if (prior && prior !== s) throw Error("Id reused for another choice");
      // The worker can replace a stale open once, with a fresh id. A
      // refusal of that retry cannot authorize a third request.
      const retry = name === "openMenu" && this.retryOpen;
      this.retryOpen = false;
      if (!prior && !retry) {
        const mask = pressMask(name);
        const i = this.choices.findIndex((k) => k & mask);
        if (i < 0) throw Error(`No matching press for ${name}`);
        this.choices.splice(0, i + 1);
      }
      this.requests.set(m.id, s);
      this.pending.set(m.id, name === "openMenu" && (prior || retry) ? "retryOpen" : name);
      const reply = receiveAction(this.game, p, m);
      if (reply) this.send(reply);
    }
  }
  async run(n: number, stopAfterCommit?: () => boolean) {
    for (let i = 0; i < n; i++) {
      this.ticks++;
      this.wire.tick(FRAME_MS);
      const choosing = this.c.game.battle_choosing();
      const before = choosing ? battleState(this.c).round : 0;
      const { input } = commitPlayer(this.game, this.player);
      if (choosing && input.buttons && !input.commit) throw Error("Native battle fallback");
      // The original reopens its selectors after 30 two-tick updates if
      // any command is missing. Require playback before that rescue.
      if (input.turn && !input.turn.flee) this.turn = { round: before, deadline: this.ticks + 58 };
      if (this.turn) {
        // B can still cancel a submitted turn while the game waits. Require
        // a real command prompt to return before accepting that cancellation.
        if (input.buttons & BUTTONS.b) this.turn.cancel = true;
        if (
          battleState(this.c).round !== this.turn.round ||
          (this.turn.cancel && this.c.game.battle_prompt())
        )
          this.turn = undefined;
        else if (this.ticks >= this.turn.deadline) throw Error("Turn stalled until native fallback");
      }
      if (stopAfterCommit?.()) return;
      const shown = publishPlayer(this.game, this.player, this.send, new FieldModels())?.shown;
      if (shown) {
        const sound = this.c.sound;
        this.wire.send(
          this.encoder.encode(
            shown,
            sound.publish(shown.frame, this.c.view, this.listen),
            this.player.controls.number,
            [],
            new Map(),
          ),
        );
        this.listen = false;
      }
      await null;
    }
  }
  input(buttons: number) {
    this.xArrival = undefined;
    if (buttons) this.choices.push(buttons);
    return this.wire.input(buttons);
  }
  async tap(buttons: number, down = 3, gap = 32) {
    await this.input(buttons);
    await this.run(down);
    await this.wire.input(0);
    await this.run(gap);
  }
  check() {
    if (this.pending.size) throw Error(`No receipt for ${[...this.pending.values()]}`);
    if (this.ready && (this.screen?.layout !== "field" || !this.screen.map)) throw Error("Lost field");
    if (this.c.fieldMenu?.ready && this.screen?.layout === "field") throw Error("Hidden menu");
  }
}
