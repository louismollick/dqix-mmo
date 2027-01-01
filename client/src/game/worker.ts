/**
 * The client's own thread: it has the player's ROM and the connection, and
 * draws. The page only hands over its canvas and says what is pressed.
 */
import { Rom } from "@dqix/rom/rom";
import { type Tables, treasureTables } from "@dqix/rom/treasure";
import { feed } from "@dqix/sound/feed";
import { ArtReader } from "@dqix/wire/art";
import type { BattleUpdate } from "@dqix/wire/battle";
import type { Hold, MenuFact } from "@dqix/wire/facts";
import type {
  ActionReply,
  ClientMessage,
  CreateHero,
  CreationScreen,
  MenuAnswer,
  Opening,
} from "@dqix/wire/messages";
import type { SocialAction, SocialEvent } from "@dqix/wire/social";
import { Decoder, type Update } from "@dqix/wire/stream";
import type { PartyVitals } from "@dqix/wire/vitals";
import { type Dictionary, loadLanguage } from "../language";
import { BattleView } from "../render/battle.ts";
import type { GameFont } from "../render/fonts.ts";
import type { Rect } from "../render/layout.ts";
import type { MapImage } from "../render/minimap.ts";
import { portrait } from "../render/portrait.ts";
import { Renderer } from "../render/renderer.ts";
import { pageLayout } from "../render/screens.ts";
import { loadFonts } from "../render/typefaces.ts";
import { BattleConnection } from "./battle/connection.ts";
import { BattleTimeline } from "./battle/timeline.ts";
import { BattleMenu } from "./battle-menu.ts";
import { Creator } from "./creation.ts";
import type { DialoguePlayer } from "./dialogue.ts";
import { Clock, DrawRate } from "./draw-rate.ts";
import type { BrowserMenu } from "./field-menu.ts";
import { GameSound } from "./game-sound.ts";
import { ListCursor } from "./list.ts";
import { MenuStream, type MenuUpdate } from "./menu-stream.ts";
import { treasureLine } from "./treasure.ts";
import { FieldWalk } from "./walk.ts";

// (TypeScript only knows it for pages without a DOM)
declare class FileReaderSync {
  readAsArrayBuffer(blob: Blob): ArrayBuffer;
  readAsDataURL(blob: Blob): string;
}
declare const self: { fonts: FontFaceSet };

export type FromPage =
  | {
      type: "start";
      rom: Blob;
      canvas: OffscreenCanvas;
      address: string;
      translation: string | null;
      sound: MessagePort;
      isPhone: boolean;
      perf?: number;
      pending: CreateHero | undefined;
      answers: MenuAnswer[];
    }
  | { type: "tick"; time: number }
  | { type: "saver"; enabled: boolean }
  | { type: "size"; width: number; height: number; density: number }
  | { type: "input"; buttons: number; angle?: number | undefined; touch?: { x: number; y: number } }
  | { type: "shipTap"; point: { x: number; y: number } }
  | { type: "social"; action: SocialAction }
  | { type: "skip"; stage: Opening }
  | { type: "capture"; report: boolean; reply: MessagePort }
  | { type: "heartbeat"; held: true }
  | { type: "listen" };

export type ChatEvent =
  | { type: "plates"; plates: ReturnType<Renderer["nameplates"]> }
  | Exclude<SocialEvent, { type: "treasure" | "card" }>
  | { type: "treasure"; text: string }
  | (Extract<SocialEvent, { type: "card" }> & { tables: Tables });

export type ToPage =
  | { type: "tick" }
  | { type: "stats"; draws: number; line: string }
  | { type: "leaveCreation" }
  | { type: "reader"; lines: ReturnType<Renderer["readerText"]> }
  | { type: "portrait"; url: string }
  | { type: "minimap"; map: MapImage }
  | { type: "social"; event: ChatEvent }
  | {
      type: "layout";
      layout: ReturnType<typeof pageLayout>["layout"];
      creating?: boolean;
      sort?: boolean;
      dialogue?: boolean;
      sailing?: boolean;
      partyCommand?: BattleMenu["partyCommand"];
      guestCard: boolean;
      skip: Opening | undefined;
      party: PartyVitals | null;
      waitingLabel?: string | undefined;
      windows: Rect[];
      map: MapImage | null;
    }
  | { type: "closed"; code: number; reason: string; badStart?: boolean }
  /** Once a second: milliseconds from an input to the picture that answers it, how long pictures waited, the work each took; and what came in. */
  | { type: "feel"; answer: number; wait: number; work: number; pictures: number; kilobytes: number };

const page = globalThis as unknown as {
  postMessage(
    message:
      | ToPage
      | { type: "pending"; action: CreateHero | null }
      | { type: "answers"; actions: MenuAnswer[] },
  ): void;
  onmessage: unknown;
};

let game: Promise<Game | undefined> | undefined;
page.onmessage = async ({ data }: MessageEvent<FromPage>) => {
  if (data.type === "start") {
    // A replacement worker gets a fresh canvas and rebuilds all GPU resources.
    data.canvas.addEventListener("webglcontextlost", () => {
      page.postMessage({ type: "closed", code: 4000, reason: "Graphics context lost" });
    });
    game = start(data).catch((e: unknown) => {
      page.postMessage({
        type: "closed",
        code: 4003,
        reason: e instanceof Error ? e.message : "Couldn’t open the display",
      });
      return undefined;
    });
    return;
  }
  const started = await game;
  if (data.type === "tick") {
    page.postMessage({ type: "tick" });
    started?.tick(data.time - performance.timeOrigin);
  } else if (data.type === "capture") {
    data.reply.postMessage((await started?.capture(data.report)) ?? null);
    data.reply.close();
  } else if (data.type === "size") started?.resize(data.width, data.height, data.density);
  else if (data.type === "saver") started?.setSaver(data.enabled);
  else if (data.type === "input") started?.input(data.buttons, data.touch, data.angle);
  else if (data.type === "shipTap") started?.shipTap(data.point);
  else if (data.type === "social") started?.send(data.action);
  else started?.send(data);
};

type Start = Extract<FromPage, { type: "start" }>;

async function start(options: Start) {
  const files = new FileReaderSync();
  const read = (offset: number, length: number) =>
    new Uint8Array(files.readAsArrayBuffer(options.rom.slice(offset, offset + length)));
  // A sound bank alternates tiny reads of its index and samples. Each
  // FileReaderSync call can block the draw loop, especially in Safari.
  const block = 64 * 1024;
  const recent = new Map<number, Uint8Array>();
  const rom = new Rom((offset, length) => {
    const start = offset - (offset % block);
    const at = offset - start;
    if (at + length > block) return read(offset, length);
    let bytes = recent.get(start);
    if (!bytes) {
      bytes = read(start, block);
      const oldest = recent.keys().next().value;
      if (recent.size === 4 && oldest !== undefined) recent.delete(oldest);
      recent.set(start, bytes);
    }
    return bytes.slice(at, at + length);
  });
  const labels = options.translation
    ? await loadLanguage(options.translation).catch(() => undefined)
    : undefined;
  return new Game(options, rom, await loadFonts(rom, self.fonts, labels), labels);
}

class Game {
  readonly #canvas: OffscreenCanvas;
  readonly #socket: WebSocket;
  readonly #decoder: Decoder;
  readonly #renderer: Renderer;
  #nativeSort = false;
  readonly #play: ReturnType<typeof feed>;
  readonly #score: GameSound;
  readonly #clock = new Clock();
  readonly #dialogue: DialoguePlayer;
  readonly #walk: FieldWalk;
  readonly #menu: BrowserMenu;
  readonly #list: ListCursor;
  readonly #battle: BattleMenu;
  readonly #encounter: BattleConnection;
  readonly #battleView: () => BattleView;
  #nextBattle: BattleUpdate | undefined;
  #creator: Creator | undefined;
  readonly #rate = new DrawRate();
  #earlyStoryPress = 0;
  /** Pictures that came in and aren't due yet. */
  #waiting: ((Update | Hold) & { battle?: BattleUpdate })[] = [];
  #reader = "[]";
  #layout = "";
  #badStart = false;
  #plates = "[]";
  #labels?: Update["scene"];
  #free = 0;
  #nextPortrait = 0;
  #skip: Opening | undefined;
  #party: PartyVitals | null = null;
  #map: MapImage | null = null;
  /** When each input that wasn't answered yet was sent. */
  readonly #unanswered = new Map<
    number,
    { at: number; pressed: number; touch?: { x: number; y: number } | undefined }
  >();
  #feel = { answer: 0, work: 0, pictures: 0, bytes: 0, since: 0 };

  constructor(
    { canvas, address, sound, isPhone, perf, pending, answers }: Start,
    rom: Rom,
    fonts: GameFont[],
    labels?: Dictionary,
  ) {
    this.#canvas = canvas;
    this.#renderer = new Renderer(canvas, {
      mostScale: isPhone ? 4 : 12,
      smallField: isPhone,
      fonts,
      rom,
      labels,
    });
    let view: BattleView | undefined;
    this.#battleView = () => (view ??= new BattleView(rom, fonts, isPhone ? 4 : 12, this.#renderer.gl));
    this.#encounter = new BattleConnection(
      new BattleTimeline(
        () => this.#battleView().scene,
        (effect) => this.#score.impact(effect),
      ),
    );
    if (perf) this.#renderer.measure(perf);
    const art = new ArtReader(rom);
    this.#decoder = new Decoder(art);
    this.#play = feed(rom, sound);
    this.#score = new GameSound(rom, this.#play);
    const speech = fonts[1];
    if (!speech) throw Error("Missing message font");
    this.#dialogue = this.#score.dialogue(
      speech,
      answers,
      (actions) => page.postMessage({ type: "answers", actions }),
      (action) => this.send(action),
    );
    this.#socket = new WebSocket(address);
    this.#socket.binaryType = "arraybuffer";
    const font = fonts[0];
    if (!font) throw Error("Missing field font");
    this.#menu = this.#score.menu(font, speech, (request) => this.send(request));
    this.#list = new ListCursor(this.#menu.buttons);
    this.#walk = new FieldWalk(rom, this.#menu.buttons);
    this.#battle = new BattleMenu(
      rom,
      font,
      this.#menu.buttons,
      (request) => this.send(request),
      () => this.#score.cursor(0, true),
    );
    this.#socket.onopen = () => {
      this.send({ type: "heartbeat" });
      this.send({ type: "online" });
      this.send({ type: "menus" });
    };
    const menus = new MenuStream();
    let tables: Tables | undefined;
    const creationNotice = (name = false) =>
      page.postMessage({
        type: "social",
        event: { type: "notice", text: name ? "Choose another name." : "Couldn’t create this Hero." },
      });
    // Creation can stay quiet indefinitely. Once play starts the server
    // sends a picture or hold every tick, including menus and Visits.
    let lastPicture: number | undefined = performance.now();
    this.#socket.onmessage = ({ data }: MessageEvent<ArrayBuffer | string>) => {
      if (typeof data !== "string") {
        lastPicture = performance.now();
        if (this.#socket.readyState !== WebSocket.OPEN) return;
        if (pending) {
          page.postMessage({ type: "pending", action: null });
          pending = undefined;
        }
        return this.#receive(new Uint8Array(data));
      }
      const event:
        | SocialEvent
        | CreationScreen
        | ActionReply
        | MenuFact
        | BattleUpdate
        | { type: "restoring" } = JSON.parse(data);
      if (event.type === "restoring") {
        lastPicture = performance.now();
        return;
      }
      if (event.type === "battlePrompt") {
        this.#nextBattle = event;
        return;
      }
      if (event.type === "actionReply") {
        if (this.#battle.reply(event)) return;
        this.#list.reply(event);
        if (this.#dialogue.reply(event)) return;
      }
      if (event.type === "menuOffer" || (event.type === "actionReply" && event.id !== pending?.id)) {
        let update: MenuUpdate;
        try {
          update = menus.receive(event);
        } catch {
          this.#socket.close(4000, "Menu out of sync");
          return;
        }
        this.#menu.receive(update, this.#unanswered);
        return;
      }
      if (event.type === "creation") {
        lastPicture = undefined;
        const font = fonts[0];
        if (!font) throw Error("Missing character font");
        if (!event.counter)
          this.#play([{ type: "start", player: 0, archive: "bgm", sequence: 1, offset: 0, bank: 65 }]);
        this.#creator = new Creator(
          event,
          rom,
          font,
          speech,
          this.#renderer,
          (offset) => this.#score.cursor(offset),
          (action) => {
            pending = action;
            page.postMessage({ type: "pending", action });
            this.send(action);
          },
          () => {
            if (!event.counter) return page.postMessage({ type: "leaveCreation" });
            this.send({
              type: "choose",
              option: "cancel",
              id: `${event.counter}_${crypto.randomUUID()}`,
              revision: event.counter,
            });
          },
        );
        if (pending?.revision === event.revision) this.#creator.retry(pending);
        else if (pending) {
          creationNotice();
          page.postMessage({ type: "pending", action: null });
          pending = undefined;
        }
        this.#layout = "pages";
        page.postMessage({
          type: "layout",
          layout: "pages",
          creating: true,
          guestCard: false,
          skip: undefined,
          party: null,
          map: null,
          windows: [],
        });
        return;
      }
      if (event.type === "actionReply") {
        if (pending?.id !== event.id) return;
        page.postMessage({ type: "pending", action: null });
        pending = undefined;
        if (event.reason === "stale") this.#socket.close(4000, "Creation state changed");
        else if (event.reason) {
          this.#creator?.refused();
          creationNotice(event.reason === "name");
        }
        return;
      }
      if (event.type === "treasure") {
        tables ??= treasureTables(rom);
        page.postMessage({ type: "social", event: { type: "treasure", text: treasureLine(tables, event) } });
      } else if (event.type === "card") {
        tables ??= treasureTables(rom);
        page.postMessage({ type: "social", event: { ...event, tables } });
      } else page.postMessage({ type: "social", event });
    };
    const closed = (code: number, reason: string) => {
      clearInterval(heartbeat);
      page.postMessage({ type: "closed", code, reason, badStart: this.#badStart });
    };
    this.#socket.onclose = ({ code, reason }) => closed(code, reason);
    let lastCheck = performance.now();
    const heartbeat = setInterval(() => {
      const now = performance.now();
      // On wake the timer can run before queued packets. Give them one tick.
      const woke = now - lastCheck >= 8000;
      lastCheck = now;
      if (!woke && lastPicture !== undefined && now - lastPicture >= 10000) {
        // A dead link may never finish a close handshake. GameView stops
        // this worker and reconnects through the normal retry path.
        this.#socket.onclose = null;
        return closed(4000, "Connection timed out");
      }
      this.send({ type: "heartbeat" });
    }, 4000);
    requestAnimationFrame(this.#fallback);
  }

  async capture(report: boolean) {
    try {
      this.#present("capture");
      if (!report) return await this.#canvas.convertToBlob();
      const { width, height } = this.#canvas;
      const scale = Math.min(1, 1600 / Math.max(width, height));
      const small = new OffscreenCanvas(Math.round(width * scale), Math.round(height * scale));
      const context = small.getContext("2d");
      if (!context) return null;
      context.drawImage(this.#canvas, 0, 0, small.width, small.height);
      return await small.convertToBlob({ type: "image/jpeg", quality: 0.88 });
    } catch {
      return null;
    }
  }

  resize(width: number, height: number, density: number) {
    this.#renderer.resize(width, height, density);
    this.#present("force");
  }

  setSaver(enabled: boolean) {
    this.#rate.saver = enabled;
  }

  private get shipTarget() {
    if (this.#dialogue.ownsInput || this.#menu.ownsInput || this.#encounter.active) return undefined;
    return this.#renderer.field.ship;
  }

  shipTap(point: { x: number; y: number }) {
    const ship = this.shipTarget;
    const pen = this.#renderer.pen(point);
    if (!ship || !pen) return;
    // UpdateShip tests the release against the hull in DS screen pixels.
    if (Math.abs(pen.x - ship.x) >= 16 || pen.y <= ship.y - 20 || pen.y >= ship.y + 8) return;
    const { buttons } = this.#menu.buttons.sent;
    this.#submit(buttons | 2);
    this.#submit(buttons);
  }

  #pen(point: { x: number; y: number }) {
    return this.#encounter.active ? this.#battleView().pen(point) : this.#renderer.pen(point);
  }

  input(buttons: number, point?: { x: number; y: number }, angle?: number) {
    ({ buttons, point } = this.#menu.buttons.change(buttons, point, angle));
    if (this.#socket.readyState !== WebSocket.OPEN) return this.#menu.buttons.connecting();
    if (this.#creator) return this.#creator.input(buttons, point && this.#renderer.pen(point));
    const now = performance.now();
    const touch = point && this.#pen(point);
    // A local summary can already be read while the game is still loading
    // the menu. Forward one early dismissal when that page accepts input.
    if (!point && (buttons === 1 || buttons === 2 || buttons === 2048)) {
      const pressed = buttons & this.#menu.buttons.edges;
      if (pressed && buttons !== 1 && this.#renderer.closeStory()) this.#menu.dirty = true;
      if (this.#renderer.openingStory) {
        if (pressed && (!this.#earlyStoryPress || buttons !== 1)) this.#earlyStoryPress = buttons;
        return;
      }
    }
    const closing = this.#dialogue.closing;
    if (this.#dialogue.input(buttons, touch, now)) {
      if (this.#dialogue.closing) {
        this.#menu.closingDialogue(now);
        if (closing && this.#menu.buttons.edges & 1024) this.#menu.input();
      }
      if (this.#menu.buttons.pressed) this.#submit(0);
      if (this.#dialogue.tick(now, this.#menu.buttons.held)) {
        this.#renderer.speech = this.#dialogue.speech;
        this.#renderer.draw();
        this.#read();
      }
      return;
    }
    if (this.#battle.input(touch, !!point, now)) {
      if (this.#menu.buttons.pressed) this.#submit(0);
      if (this.#battle.dirty) this.#present();
      return;
    }
    if (this.#menu.input(touch)) {
      if (this.#menu.buttons.pressed) this.#submit(0);
      if (this.#menu.dirty) this.#present();
      return;
    }
    // While backing out of a native page, A may already belong to the
    // next window. Keep it ordered behind B instead of picking a stale row.
    const leaving = this.#renderer.fieldMenu && [...this.#unanswered.values()].some((e) => e.pressed & 2);
    const action = leaving ? undefined : this.#list.input(buttons, this.#menu.buttons.sent.number + 1, touch);
    if (action === "block" || typeof action === "object") {
      if (this.#menu.buttons.pressed) this.#submit(0);
      if (action !== "block" && !this.#dialogue.pick(action))
        this.#list.reply({ type: "actionReply", id: action.id, reason: "stale" });
      return;
    }
    if (action === "move") {
      this.#renderer.listCursor = this.#list.cursor;
      this.#renderer.draw();
    }
    if (buttons || point || this.#menu.buttons.pressed) this.#submit(buttons, point);
  }

  #submit(buttons: number, point?: { x: number; y: number }) {
    if (this.#socket.readyState !== WebSocket.OPEN) return;
    const touch = point && this.#pen(point);
    const previous = this.#menu.buttons.sent;
    const input = this.#menu.buttons.submit(buttons, touch);
    this.#unanswered.set(input.number, {
      at: performance.now(),
      pressed: buttons & ~previous.buttons,
      touch: previous.touch ? undefined : touch,
    });
    this.send(input);
    if (!point && buttons === 2048 && !(previous.buttons & 2048)) {
      this.#renderer.openStory(input.number);
      // Publish the page layout now so the party HUD leaves with the field.
      if (this.#renderer.openingStory) this.#menu.dirty = true;
    }
    if (!point && !previous.buttons) this.#renderer.previewSetting(buttons, input.number);
    const now = performance.now();
    this.#walk.input(previous.buttons, now, previous.angle);
    if (point) this.#walk.reset();
  }

  send(message: ClientMessage) {
    if (this.#socket.readyState === WebSocket.OPEN) this.#socket.send(JSON.stringify(message));
  }

  #receive(message: Uint8Array) {
    const start = performance.now();
    if (this.#waiting.length >= 120) {
      this.#socket.close(4000, "Display paused");
      return;
    }
    let update: Update | Hold;
    try {
      update = this.#decoder.tick(message);
    } catch {
      // The next delta depends on this one. Reconnect for a full picture.
      this.#badStart = !this.#layout;
      this.#socket.close(4000, "Display out of sync");
      return;
    }
    if (this.#creator) {
      this.#creator = undefined;
      if (!("hold" in update)) this.#score.leaveCreation(update.field?.score);
      this.#renderer.memory.clear();
    }
    const stats = this.#renderer.stats;
    const sent = stats && this.#unanswered.get(update.input);
    if (stats && sent && update.input > stats.input) {
      stats.input = update.input;
      stats.rtt = start - sent.at;
    }
    if (!("hold" in update)) this.#walk.received(update, start);
    if (update.frame) this.#clock.arrived(update.frame, start);
    // Pair each prompt with its committed picture. Never put a new round
    // over the last frames of the previous action.
    this.#waiting.push(this.#nextBattle ? Object.assign(update, { battle: this.#nextBattle }) : update);
    this.#nextBattle = undefined;
    this.#feel.bytes += message.length;
    this.#feel.work += performance.now() - start;
  }

  #present(mode: true | "force" | "capture" = true) {
    if (this.#encounter.active) {
      this.#renderer.resizeCanvas();
      if (this.#canvas.width && this.#canvas.height) {
        const now = performance.now();
        const { tick, state } = this.#encounter.advance(now, this.#battle);
        if (state)
          this.#battleView().draw(this.#renderer.gl, state, tick, undefined, this.#battle.windows, now);
      }
      return;
    }
    this.#renderer.draw(
      mode,
      this.#menu.picture,
      this.#menu.info,
      this.#menu.actor,
      this.#menu.memberDetails,
      this.#menu.looks.angle,
      this.#menu.hideMessage,
      this.#battle.windows,
    );
  }

  #pageAt = -Infinity;
  #drawnAt = -Infinity;
  tick(now: number) {
    if (performance.now() - now > 100) return;
    this.#pageAt = now;
    this.#draw(now);
  }
  #fallback = (now: number) => {
    requestAnimationFrame(this.#fallback);
    if (now - this.#pageAt >= 100) this.#draw(now);
  };

  #draw = (now: number) => {
    if (now <= this.#drawnAt) return;
    this.#drawnAt = now;
    this.#score.frame(now);
    if (!this.#rate.due(now)) return;
    if (this.#creator) return this.#creator.frame(now);
    const start = performance.now();
    let latest: Update | undefined;
    const { memory } = this.#renderer;
    for (;;) {
      const update = this.#waiting[0];
      if (!update || (update.frame ? this.#clock.due(update.frame) > now + 1 : this.#waiting.length < 2))
        break;
      // Layout may select an intermediate frame as the clean background
      // behind a menu. Capture it before the next update changes the world.
      if (latest?.frame && this.#renderer.plan?.keepsWorld && !this.#menu.picture) this.#renderer.draw(false);
      this.#waiting.shift();
      if (update.battle) {
        const { prompt, facts } = update.battle;
        if (facts === undefined) this.#battle.show(prompt);
        else this.#encounter.receive(facts, now, prompt, this.#battle);
      }
      if ("hold" in update) {
        this.#play(this.#dialogue.sound(update.sound));
        this.#answered(update.input);
        const correction = this.#walk.hold(this.#menu.ownsInput);
        if (correction) this.#renderer.previewWalk(correction);
        // Keep the local menu on the display clock without replaying a field picture.
        this.#menu.dirty = true;
        continue;
      }
      latest = update;
      if (update.field) this.#encounter.field(update.field);
      if (update.field?.score) this.#score.frame(now, update.field.score, update.field.stage);
      memory.now++;
      this.#renderer.field.prepare(update, memory);
      for (const { address, data, paint } of update.memory) memory.write(address, data, paint);
      this.#dialogue.show(update.scene.dialogue, update.frame, now);
      this.#menu.buttons.nativeText(
        update.scene.caption ? !update.scene.caption.waiting : update.scene.nativeTyping,
        update.frame,
      );
      if (update.scene.dialogue?.shopGreeting)
        this.#menu.closingDialogue(now, update.scene.dialogue.page.revision);
      this.#dialogue.tick(now, this.#menu.buttons.held);
      this.#renderer.speech = this.#dialogue.speech;
      const list = this.#menu.ownsInput || this.#battle.windows ? undefined : this.#renderer.list(update);
      this.#list.show(list, update.input, update.frame);
      this.#renderer.listCursor = this.#list.cursor;
      if (this.#dialogue.ownsInput) this.#walk.reset();
      else {
        const correction = this.#walk.show(update, now, this.#menu.ownsInput);
        if (correction) this.#renderer.previewWalk(correction);
      }
      const shown = this.#renderer.show(update, this.#walk.holding);
      this.#nativeSort = !!list && this.#menu.hasSelectPrompt(list, list.second ? shown.second : shown.main);
      if (!update.frame) {
        this.#renderer.draw(false);
        continue;
      }
      this.#free = update.scene.hero ? this.#free + 1 : 0;
      this.#skip = update.scene.skip;
      if (!this.#renderer.keepingStoryField) this.#party = update.scene.vitals ?? null;
      this.#labels = update.scene;
      this.#play(this.#dialogue.sound(update.sound));
      this.#answered(update.input);
      this.#feel.pictures++;
    }
    // A menu update can arrive before the first picture. Keep the connecting
    // message until there is a scene to draw behind it.
    if (!this.#renderer.plan) return;
    if (this.#earlyStoryPress && !this.#renderer.openingStory) {
      if (latest?.scene.story) {
        this.#submit(this.#earlyStoryPress);
        this.#submit(this.#menu.buttons.held & 240);
      }
      this.#earlyStoryPress = 0;
    }
    if (!latest && this.#dialogue.tick(now, this.#menu.buttons.held)) {
      this.#renderer.speech = this.#dialogue.speech;
      this.#present();
      this.#read();
    }
    // A close request releases server controls. Resume physical directions only after its reply.
    const resume = this.#menu.buttons.capture(
      this.#dialogue.ownsInput || this.#menu.ownsInput || this.#battle.ownsInput,
    );
    if (resume !== undefined && (resume || this.#menu.buttons.pressed)) this.#submit(resume);
    // A stationary stick can arrive before the replacement socket opens.
    // Wait for a walkable picture before sending its first direction.
    const buttons = this.#menu.buttons;
    if (latest?.walk && !buttons.sent.number && buttons.held & 240) this.#submit(buttons.held & 240);
    const taps = this.#menu.frame(now, this.#renderer.fieldMenu);
    if (taps)
      for (const key of taps) {
        this.#submit(key);
        this.#submit(0);
      }
    this.#battle.frame(now);
    const menu = this.#menu.picture;
    const walk = !this.#menu.ownsInput && this.#walk.draw(now);
    if (walk) {
      this.#renderer.previewWalk(walk);
      if (!latest && !this.#menu.dirty) this.#renderer.draw();
    }
    const redraw = latest || this.#menu.dirty || this.#battle.dirty || this.#encounter.active;
    if (redraw) {
      this.#battle.dirty = false;
      this.#menu.dirty = false;
      const photo = latest && !menu && this.#free >= 90 && now >= this.#nextPortrait;
      this.#present(photo ? "force" : true);
      if (photo && latest && this.#renderer.displayed) {
        this.#nextPortrait = now + 2000;
        // Capture before WebGL releases the back buffer. A thumbnail failure
        // must never interrupt the game or erase an earlier good portrait.
        void portrait(this.#canvas, this.#renderer.displayed, latest)
          .then((blob) => {
            if (!blob) return;
            page.postMessage({ type: "portrait", url: new FileReaderSync().readAsDataURL(blob) });
            this.#nextPortrait = now + 120000;
          })
          .catch(() => {});
      }
      const { layout, hud } = pageLayout(
        this.#renderer,
        this.#menu,
        this.#encounter.active && this.#battleView().showingSkills,
      );
      let party = hud ? (this.#menu.party ?? this.#party) : null;
      if (party?.battle) party = this.#encounter.vitals(party);
      const member = this.#battle.member;
      if (party?.battle && member !== undefined)
        party = { ...party, active: party.members.findIndex((m) => m.id === member) };
      // Dialogue clears the party and place name but keeps the map.
      const map = hud && !party?.battle ? this.#renderer.minimap() : null;
      const windows = party || map ? this.#renderer.windows() : [];
      // Talking to a guest replaces the map with their profile in the upper right.
      const guestCard = !!latest?.guests.length && layout === "field" && !map;
      this.#read();
      const message = {
        type: "layout",
        layout,
        sort: menu ? this.#menu.canSort : this.#nativeSort,
        guestCard,
        dialogue: !!this.#dialogue.speech,
        sailing: !!this.shipTarget,
        partyCommand: this.#battle.partyCommand,
        skip: this.#skip,
        party,
        waitingLabel: party?.waiting && this.#battle.waitingLabel(party.waiting.language),
        windows,
      } as const;
      const key = JSON.stringify(message);
      if (this.#layout !== key || this.#map !== map) {
        // Scrolling terrain needn't rebuild the HUD or repaint the place name.
        if (this.#layout === key && map && this.#map?.plate === map.plate)
          page.postMessage({ type: "minimap", map });
        else page.postMessage({ ...message, map });
        this.#layout = key;
        this.#map = map;
      }
    }
    // A predicted stride can move a visible head between server pictures.
    if ((redraw || walk) && (this.#labels?.ghosts || this.#labels?.visitors || this.#plates !== "[]")) {
      const plates = this.#renderer.nameplates(this.#labels?.ghosts, this.#labels?.visitors);
      const positions = JSON.stringify(plates);
      if (positions !== this.#plates) {
        this.#plates = positions;
        page.postMessage({ type: "social", event: { type: "plates", plates } });
      }
    }
    this.#feel.work += performance.now() - start;
    this.#tell(now);
  };

  #read() {
    const lines = this.#renderer.readerText();
    if (lines.length || this.#reader !== "[]") {
      const key = JSON.stringify(lines);
      if (key !== this.#reader) {
        this.#reader = key;
        page.postMessage({ type: "reader", lines });
      }
    }
  }

  #answered(input: number) {
    for (const [number, sent] of this.#unanswered) {
      if (number > input) break;
      this.#feel.answer = performance.now() - sent.at;
      this.#unanswered.delete(number);
    }
  }

  #tell(now: number) {
    const { answer, work, pictures, bytes, since } = this.#feel;
    if (now - since < 1000) return;
    const stats = this.#renderer.stats;
    if (stats) {
      const draws = stats.cpu.length;
      const times = (v: number[]) => {
        v.sort((a, b) => a - b);
        return v.length
          ? [0.5, 0.95].map((q) => v[Math.ceil(q * v.length) - 1]?.toFixed(1)).join("/")
          : "n/a";
      };
      const line = `${Math.round((draws * 1000) / (now - since))} fps · ${stats.ratio}× · ${this.#canvas.width}×${this.#canvas.height} · RTT ${Math.round(stats.rtt)} ms\np50/95 ms · Draw ${times(stats.cpu)} · Fence ${times(stats.gpu)}`;
      page.postMessage({ type: "stats", draws, line });
      stats.cpu.length = stats.gpu.length = 0;
    }
    page.postMessage({
      type: "feel",
      answer,
      wait: this.#clock.wait,
      work: work / pictures,
      pictures,
      kilobytes: bytes / 1024,
    });
    this.#feel = { answer, work: 0, pictures: 0, bytes: 0, since: now };
  }
}
