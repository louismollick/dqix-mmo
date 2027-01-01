import { buttonYaw, stickYaw } from "@dqix/rom/walk";
import type { BattleUpdate } from "@dqix/wire/battle";
import type { FieldActor } from "@dqix/wire/facts";
import type { ActionReply, ClientMessage, CreateHero, CreationScreen } from "@dqix/wire/messages";
import type { Examination, ExitVisit, FieldAction, RoomMessage, RoomRequest } from "@dqix/wire/room";
import { Encoder, type Shown } from "@dqix/wire/stream";
import { fieldButtons, gestureReady } from "@dqix/world/field/trip";
import { canGesture, openingStage, ready, running } from "@dqix/world/fields";
import { fightFor, fightView, watching } from "@dqix/world/fights";
import { Hero } from "@dqix/world/hero";
import type { Seat } from "@dqix/world/room";
import { Accounts } from "../accounts.ts";
import { parseMessage } from "../input.ts";
import { examinationLines } from "./battle-lines.ts";
import { creation } from "./create.ts";
import { Encounter } from "./encounter.ts";
import { FieldProjection, party, vitals } from "./field.ts";
import { orders } from "./fight.ts";
import type { World } from "./load.ts";
import { Offers } from "./menu.ts";
import { Soundtrack } from "./music.ts";
import { fieldRoster, type Peer, type Sessions, speaker } from "./session.ts";
import type { SavedRoom } from "./store.ts";
import { Talk } from "./talk.ts";

const blank = { memory: new Uint8Array(), drawing: new Uint32Array(), drawingNumber: 0, movie: null };
type Press = Extract<ClientMessage, { type: "input" }>;

export function fieldDirection(buttons: number, angle: number | undefined, steering: number) {
  const yaw = angle === undefined ? buttonYaw(buttons) : stickYaw(angle);
  return (yaw + steering + 25736) % 25736;
}

export class Browser implements Peer {
  readonly hero: string;
  readonly token: string;
  readonly language: number;
  #encoder: Encoder;
  #field: FieldProjection;
  #encounter: Encounter;
  #sound: Soundtrack;
  #frame = 0;
  // The sequence acknowledges the packet. Walk prediction needs the
  // display frame that first acknowledged it, even on a heartbeat redraw.
  #accepted = 0;
  #shown?: Shown;
  #room?: SavedRoom;
  #seat?: Seat;
  #held?: Press;
  #walking = false;
  #turn: { choices: string; revision: string } | undefined;
  #saving: ReturnType<typeof setTimeout> | undefined;
  #nextRound: ReturnType<typeof setTimeout> | undefined;
  #dirty = false;
  #saveId: string | undefined;
  #offers: Offers;
  #talk: Talk;
  #service: { id: string; action: FieldAction } | undefined;
  #menus = false;
  #recruit: { revision: string; job: number; counter: string } | undefined;
  #create: ((request: CreateHero) => ActionReply) | undefined;
  #pending: string | undefined;
  constructor(
    private world: World,
    private sessions: Sessions,
    connection: { hero: string; token: string; language: number },
    private write: (message: string | Uint8Array) => void,
    readonly close: (code: number) => void,
  ) {
    this.hero = connection.hero;
    this.token = connection.token;
    this.language = connection.language;
    this.#sound = new Soundtrack(world.places);
    this.#field = new FieldProjection(world.places);
    this.#encounter = new Encounter(world, this.language);
    this.#encoder = new Encoder(world.art);
    this.#talk = new Talk(world, this.language);
    this.#offers = new Offers(world, this.language);
  }
  beginCreation(screen: CreationScreen, commit: (request: CreateHero) => ActionReply) {
    this.#create = commit;
    this.write(JSON.stringify(screen));
  }
  stop() {
    clearTimeout(this.#saving);
    clearTimeout(this.#nextRound);
    this.sessions.disconnect(this);
  }

  // Formation can put a companion in front. Only the account Hero can
  // appear in another world, and only while under field control.
  figure(map: string): FieldActor | undefined {
    const field = this.#shown?.field;
    if (!field || field.locked || this.#seat?.trip?.place.map !== map) return;
    const a = field.facts.actors.find((a) => a.id === `party/${this.#seat?.home?.party ?? 0}`);
    if (!a || (a.body.kind !== "hero" && a.body.kind !== "companion")) return;
    const { x, y, z, yaw, height, activity } = a;
    return {
      id: `ghost/${this.hero}`,
      x,
      y,
      z,
      yaw,
      height,
      body: { kind: "ghost", look: a.body.look, steering: field.facts.steering },
      activity: { kind: activity.kind, speed: activity.speed, start: 0 },
    };
  }
  // Only public social events and replies pass through. The room's internal
  // snapshots, events and ghost records never go to this socket.
  send(text: string) {
    const event: RoomMessage = JSON.parse(text);
    switch (event.type) {
      case "card":
      case "line":
      case "roster":
      case "notice":
      case "dismiss":
      case "ask":
        this.write(text);
        break;
      case "receipt":
        if (event.id === this.#service?.id && this.#room && this.#seat) {
          this.#talk.settled(this.#service.action, !event.reason);
          this.#service = undefined;
          this.present(this.#room, this.#seat);
        }
        if (event.id === this.#pending && this.#seat) {
          this.#pending = undefined;
          this.offer(this.#seat, {
            type: "actionReply",
            id: event.id,
            ...(event.reason && { reason: event.reason }),
          });
          return;
        }
        if (event.id === this.#saveId) {
          this.#saveId = undefined;
          // A refused save needs another action, not another timer every second.
          this.#dirty = event.reason === "stale";
          return;
        }
        if (event.id.startsWith("key-")) return;
        this.reply(event.id, event.reason, event.examination);
        break;
    }
  }
  private reply(id: string, reason?: ActionReply["reason"], details?: Examination) {
    const examination = details && examinationLines(this.world, this.language, details);
    this.write(
      JSON.stringify({
        type: "actionReply",
        id,
        ...(reason && { reason }),
        ...(examination && { examination }),
      } satisfies ActionReply),
    );
  }
  private offer(seat: Seat, reply?: ActionReply) {
    if (!this.#menus || this.#pending || !this.#room) return;
    const offer = this.#offers.update(
      seat,
      Hero.read(seat.slot),
      this.#free,
      seat.home ? "guest" : this.#room.seats.length === 1 ? "solo" : "host",
      this.#room.revision,
      reply,
    );
    if (offer) this.write(JSON.stringify(offer));
  }
  #fighting = false;
  #free = false;
  present(room: SavedRoom, seat: Seat) {
    clearTimeout(this.#nextRound);
    this.#nextRound = undefined;
    const fight = fightFor(room, seat.hero);
    const returning = this.#fighting && !fight;
    this.#fighting = !!fight;
    this.#room = room;
    this.#seat = seat;
    if (!seat.trip) return this.close(4003);
    const h = Hero.read(seat.slot),
      accepted = this.#accepted;
    const free = !!running(seat) && !seat.examine && !fight && !watching(room, seat.hero);
    const solo = !seat.home && room.seats.length === 1;
    // Check once when control returns, including the first frame after a
    // reconnect. An examine, menu or trip can finish without a single step.
    if (returning) this.#dirty = true;
    if (solo && free && !this.#free && !this.#dirty)
      this.#dirty = this.sessions.rooms.progressChanged(seat, h);
    this.#free = free;
    if (!free || !solo || seat.walk || seat.trip.leader.moving || (this.#dirty && !ready(seat))) {
      clearTimeout(this.#saving);
      this.#saving = undefined;
    } else if (this.#dirty && !this.#saveId && !this.#saving) {
      this.#saving = setTimeout(() => {
        this.#saving = undefined;
        if (!this.#dirty || this.#room?.revision !== room.revision) return;
        this.#saveId = `save-${crypto.randomUUID()}`;
        this.request({
          type: "field",
          id: this.#saveId,
          revision: room.revision,
          action: { kind: "save" },
        });
      }, 1000);
    }
    const battle = fight ? orders(this.world, room, seat, this.language, "") : undefined;
    if (battle || returning) {
      // A room update may only change another player's orders. Compare this
      // viewer's choices within the turn, independent of the shared prompt.
      const prompt = battle?.prompt;
      if (prompt && fight) {
        const choices = JSON.stringify([room.revision, fight.phase, fight.battle.round.turns, prompt]);
        if (this.#turn?.choices !== choices) this.#turn = { choices, revision: crypto.randomUUID() };
        prompt.revision = this.#turn.revision;
      } else this.#turn = undefined;
      const facts = this.#encounter.update(room, room.seats.indexOf(seat));
      // Only the participants in this fight vote. A host or guest can
      // fight alone until someone joins and replaces the prompt.
      if (fight?.phase === "recap" && fight.heroes.length === 1 && !fight.battle.result) {
        const { prompt } = fight;
        const timer = setTimeout(() => {
          if (this.#nextRound !== timer || !this.sessions.owner(this)) return;
          this.#nextRound = undefined;
          this.request({
            id: `key-${crypto.randomUUID()}`,
            revision: room.revision,
            type: "recap",
            prompt,
          });
        }, Math.ceil(this.#encounter.remaining));
        this.#nextRound = timer;
      }
      this.write(
        JSON.stringify({
          type: "battlePrompt",
          prompt: battle?.prompt ?? null,
          facts,
        } satisfies BattleUpdate),
      );
    }
    this.offer(seat);
    const source = speaker(room, seat);
    const stage = source?.showing?.stage;
    // The room can redirect the map between scripts. Keep the locked cut
    // on screen without starting the incoming stage or its clock early.
    const cut =
      !stage && source
        ? (watching(room, seat.hero) ? room.seats[0] : source)?.trip?.lockedDisplay
        : undefined;
    const fieldUI = !stage && !cut;
    const slot = seat.home?.party ?? 0;
    const members = vitals(h);
    for (const m of members) if (m.hero) m.id = slot;
    const visitors: Record<number, string> = {};
    const others = free && fieldUI ? this.sessions.nearby(this, room, seat.trip.place.map) : [];
    // A Visit reserves a party slot for each guest. A traveller in another
    // place or in a separate fight has no body or status on this field.
    if (!fight && fieldUI)
      for (const other of room.seats) {
        if (
          other.hero === seat.hero ||
          !other.trip ||
          other.map !== seat.map ||
          other.trip.place.map !== seat.trip.place.map ||
          other.trip.place.id !== seat.trip.place.id ||
          fightFor(room, other.hero) ||
          !this.sessions.visible(this, other.hero)
        )
          continue;
        const id = other.home?.party ?? 0;
        const hero = Hero.read(other.slot);
        const actor = party(hero, other.trip, id, seat.trip.tick).find((a) => a.id === `party/${id}`);
        const member = vitals(hero).find((m) => m.hero);
        if (!actor || !member || !("look" in actor.body)) continue;
        others.push({ ...actor, body: { kind: "guest", look: actor.body.look } });
        const follower = this.#field.storyFollower(hero, other.trip);
        if (follower) others.push(follower);
        visitors[id] = other.hero;
        members.push({ ...member, id, hero: false });
      }
    const speaking = source && source !== seat ? Hero.read(source.slot) : h;
    const facts = stage
      ? this.#field.project(speaking, source?.trip ?? seat.trip, accepted, "stage")
      : this.#field.project(h, seat.trip, accepted, free, fieldRoster(room, seat), slot, others);
    if (!fieldUI) delete facts.contacts;
    const line =
      source &&
      this.#talk.show(
        speaking,
        source,
        this.#field.layout(source.map),
        room.seats.length,
        this.#frame + 1,
        source !== seat,
      );
    const dialogue = stage?.caption ? undefined : line;
    if (this.#recruit && this.#recruit.counter !== dialogue?.page.revision) this.#recruit = undefined;
    const skip = room.seats.length === 1 && !fight ? openingStage(seat) : undefined;
    this.#shown = {
      ...blank,
      frame: this.#frame,
      scene: {
        screen: dialogue ? "dialogue" : "field",
        ...(dialogue && { dialogue }),
        ...(stage?.caption && line && { caption: line }),
        ...(skip && { skip }),
        ...(Object.keys(visitors).length && { visitors }),
        ...(slot && fieldUI && { mapHero: slot }),
        map: facts.place.map,
        place: facts.place.id,
        english: this.language === 1,
        vitals: dialogue || !fieldUI ? null : (battle?.panels ?? { members, battle: !!fight, active: -1 }),
      },
      field: {
        ...(stage && { stage }),
        facts,
        step: false,
        language: this.language,
        fade: Math.trunc(cut?.main?.value ?? 0),
        ...(cut?.second && { secondFade: Math.trunc(cut.second.value) }),
        hud: fieldUI,
        map: !fight && fieldUI,
        accepted,
        locked: !free,
      },
    };
    this.draw();
  }
  private draw(listen = false) {
    if (!this.#shown || this.#recruit) return;
    this.#shown.frame = ++this.#frame;
    const field = this.#shown.field;
    if (field && this.#room && this.#seat) {
      // A redraw can be the first picture after a press. Keep the last
      // encoded contacts immutable so the encoder sees this change.
      if (field.accepted !== this.#accepted) {
        field.accepted = this.#accepted;
        const { contacts } = field.facts;
        if (contacts) field.facts = { ...field.facts, contacts: { ...contacts, accepted: this.#accepted } };
      }
      const score = this.#sound.update(
        this.#seat,
        this.#field.layout(this.#seat.map),
        this.#room.seats.length > 1,
        this.sessions.now(),
        listen,
        speaker(this.#room, this.#seat) ?? this.#seat,
      );
      if (score) field.score = score;
      else delete field.score;
    }
    this.write(this.#encoder.encode(this.#shown, [], this.#held?.number ?? 0));
  }
  private request(request: RoomRequest | ExitVisit) {
    if (request.type === "field" || request.type === "menu" || request.type === "dismissGuest")
      request = { ...request, choice: this.#seat?.choice ?? 0 };
    this.sessions.receive(this, JSON.stringify(request));
  }
  private input(press: Press, renew = false) {
    const seat = this.#seat,
      room = this.#room;
    if (!seat || !room) return;
    const fight = fightFor(room, seat.hero);
    const before = this.#held;
    if (!renew && before && press.number <= before.number) return;
    if (!renew) this.#accepted = this.#frame + 1;
    this.#held = press;
    const edge = press.buttons & ~(before?.buttons ?? 0);
    const base = { id: `key-${crypto.randomUUID()}`, revision: room.revision };
    if (fight) {
      if (!edge || !this.#encounter.ready || !fightView(fight, fight.heroes.indexOf(seat.hero)).waiting)
        return;
      if (fight.phase === "rewards") {
        const action = this.#encounter.reward(edge);
        if (action) this.request({ ...base, type: "reward", prompt: fight.prompt, action });
        else this.present(room, seat);
      } else if (fight.phase === "recap" && edge & 0x403)
        this.request({ ...base, type: "recap", prompt: fight.prompt });
      return;
    }
    if (seat.trip?.pending?.kind === "gesture") {
      if (edge & 0xc03 && seat.trip.pending.performance?.clips[0]?.loop)
        this.request({ ...base, type: "field", action: { kind: "examine" } });
      return;
    }
    if (seat.gesture === null) {
      if (!(press.buttons & 2)) return this.request({ ...base, type: "field", action: { kind: "stop" } });
      const { trick } = fieldButtons(press.buttons, before?.buttons ?? 0, 0);
      if (trick !== undefined && seat.trip && gestureReady(seat.trip)) {
        this.#dirty = true;
        this.request({ ...base, type: "field", action: { kind: "gesture", slot: trick } });
      }
      return;
    }
    if (!this.#free && !(seat.trip?.pending?.kind === "board" && edge & 1 && !watching(room, seat.hero)))
      return;
    // UpdateShip reads B for the cabin. On foot A examines or boards,
    // and B still opens gestures. Dialogue owns its own accept and cancel.
    if (edge & (seat.trip?.ship ? 2 : 1))
      return this.request({ ...base, type: "field", action: { kind: "examine" } });
    if (edge & 2 && canGesture(seat)) {
      this.#walking = false;
      return this.request({ ...base, type: "field", action: { kind: "gesture", slot: null } });
    }
    if (press.buttons & 240 && !(press.buttons & 2)) {
      const direction = fieldDirection(press.buttons, press.angle, this.#shown?.field?.facts.steering ?? 0);
      this.#dirty = true;
      this.#walking = true;
      return this.request({ ...base, type: "walk", direction, steps: 10 });
    }
    if (this.#walking) {
      this.#walking = false;
      this.request({ ...base, type: "field", action: { kind: "stop" } });
    }
  }
  receive(text: string | Buffer) {
    const m = parseMessage(text);
    if (!m) return this.close(1008);
    if (this.#create) {
      if (m.type === "menus") this.#menus = true;
      if (m.type === "invalidAction") return this.reply(m.id, "invalid");
      if (m.type !== "createHero") return;
      const accounts = new Accounts(this.sessions.rooms.db);
      const owner = accounts.authenticate(this.token);
      if (!owner || !accounts.hero(owner, this.hero)) return this.close(4001);
      const result = this.#create(m);
      this.write(JSON.stringify(result));
      if (!result.reason) {
        this.#create = undefined;
        this.sessions.connect(this);
      }
      return;
    }
    switch (m.type) {
      case "input":
        return this.input(m);
      case "heartbeat":
        if (m.held && this.#held) return this.input(this.#held, true);
        if (this.sessions.owner(this)) this.draw();
        return;
      case "menus": {
        if (this.#menus) return;
        this.#menus = true;
        // A new worker has lost its local menu stack. Release the old pause
        // before sending the first offer. A held shop is a separate scene.
        if (this.#room && this.#seat?.menu) {
          // A lost menu can interrupt the idle save after a walk. Give its
          // release a fresh receipt once the field has settled again.
          this.#dirty = true;
          return this.request({
            type: "menu",
            id: `key-${crypto.randomUUID()}`,
            revision: this.#room.revision,
            action: { kind: "closeMenu" },
          });
        }
        if (this.#seat) this.offer(this.#seat);
        return;
      }
      case "menu": {
        if (!this.#room || !this.sessions.owner(this)) return;
        const old = this.sessions.rooms.receipt(this.hero, m.id);
        if (old) return this.reply(m.id, old.reason);
        const fight = fightFor(this.#room, this.hero);
        if (fight) {
          if (m.revision !== this.#turn?.revision || fight.phase !== "command" || !this.#encounter.ready)
            return this.reply(m.id, "stale");
          const base = { id: m.id, revision: this.#room.revision, prompt: fight.prompt };
          const a = m.action;
          if (a.kind === "setLineup" || a.kind === "setTactics")
            return this.request({ ...base, type: "configure", action: a });
          if ((a.kind === "equip" || a.kind === "unequip") && a.slot === "weapon") {
            const member = fight.battle.party.members.find((x) => x.id === a.member);
            if (!member || fight.heroes[member.seat] !== this.hero || member.npc)
              return this.reply(m.id, "invalid");
            const worn = member.equipment[7]?.item;
            const item = a.kind === "equip" ? a.item : worn;
            if (item && item > 0 && (a.kind === "unequip" || item !== worn))
              return this.request({ ...base, type: "changeWeapon", member: a.member, item });
          }
          return this.reply(m.id, "invalid");
        }
        if (m.revision !== this.#offers.revision) return this.reply(m.id, "stale");
        this.#pending = m.id;
        return this.request({ ...m, revision: this.#room.revision });
      }
      case "advance":
      case "choose": {
        if (!this.#room || !this.sessions.owner(this)) return;
        const old = this.sessions.rooms.receipt(this.hero, m.id);
        if (old) return this.reply(m.id, old.reason);
        if (
          this.#recruit &&
          !(m.type === "choose" && m.option === "cancel" && m.revision === this.#recruit.counter)
        )
          return this.reply(m.id, "stale");
        const action = this.#talk.answer(m.revision, m.type === "choose" ? m.option : "advance");
        if (!action) return this.reply(m.id, "stale");
        this.#recruit = undefined;
        if (action !== "page" && action.kind === "creator") {
          const revision = crypto.randomUUID();
          const screen = creation(this.world, revision, this.language, action.job);
          this.#recruit = { revision, job: action.job, counter: m.revision };
          this.reply(m.id);
          this.write(JSON.stringify({ ...screen, counter: m.revision } satisfies CreationScreen));
          return;
        }
        if (action === "page" && this.#seat) {
          this.present(this.#room, this.#seat);
          return this.reply(m.id);
        }
        if (action === "page") return this.reply(m.id, "stale");
        if (this.#seat?.trip?.scene.type === "service" && action.kind !== "close")
          this.#service = { id: m.id, action };
        return this.request({ type: "field", id: m.id, revision: this.#room.revision, action });
      }
      case "battleMenu":
      case "submitTurn":
      case "flee": {
        const room = this.#room;
        if (!this.sessions.owner(this)) return;
        const old = this.sessions.rooms.receipt(this.hero, m.id);
        if (old) return this.reply(m.id, old.reason, old.examination);
        const fight = room && fightFor(room, this.hero);
        // An accepted receipt remains replayable while the next animation
        // is running. An early new request leaves no receipt, so it can retry.
        if (!room || !fight || m.revision !== this.#turn?.revision || !this.#encounter.ready)
          return this.reply(m.id, "stale");
        if (m.type === "battleMenu") {
          if ("tactic" in m)
            return this.request({
              type: "groupTactic",
              id: m.id,
              revision: room.revision,
              prompt: fight.prompt,
              tactic: m.tactic,
            });
          if (m.page !== "examine") return this.reply(m.id, "invalid");
          return this.request({ type: "examine", id: m.id, revision: room.revision, prompt: fight.prompt });
        }
        return this.request({ ...m, revision: room.revision, prompt: fight.prompt });
      }
      case "skip": {
        const room = this.#room,
          seat = this.#seat;
        if (!room || !seat || !this.sessions.owner(this)) return;
        const stage = openingStage(seat);
        if (!stage || stage !== m.stage || this.#fighting || room.seats.length !== 1) return;
        this.#dirty = true;
        return this.request({
          type: "field",
          id: `key-${crypto.randomUUID()}`,
          revision: room.revision,
          action: { kind: "skip", stage },
        });
      }
      case "leave":
        if ("id" in m && this.#room && this.sessions.owner(this)) this.request(m);
        return;
      case "listen":
        if (this.sessions.owner(this)) this.draw(true);
        return;
      case "createHero": {
        if (!this.sessions.owner(this)) return;
        const oldReceipt = this.sessions.rooms.receipt(this.hero, m.id);
        if (oldReceipt) return this.reply(m.id, oldReceipt.reason);
        if (this.#recruit && this.#room) {
          const { revision, id, type: _, ...candidate } = m;
          if (this.#recruit.revision !== revision) return this.reply(id, "stale");
          if (!this.world.opening(this.language).creator.glyphsFor(candidate.name))
            return this.reply(id, "name");
          const action: FieldAction = { kind: "recruit", job: this.#recruit.job, candidate };
          this.#recruit = undefined;
          this.#service = { id, action };
          return this.request({ type: "field", id, revision: this.#room.revision, action });
        }
        const old = this.sessions.rooms.db
          .query<{ id: string }, [string]>("SELECT id FROM creations WHERE hero=?")
          .get(this.hero);
        return this.reply(m.id, old?.id === m.id ? undefined : "stale");
      }
      case "invalidAction":
      case "pick":
        return this.reply(m.id, "invalid");
      default:
        this.sessions.receive(this, text);
    }
  }
}
