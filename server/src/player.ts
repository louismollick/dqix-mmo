import type { BattleRequest } from "@dqix/wire/battle";
import type { Field } from "@dqix/wire/facts";
import type { MenuRequest } from "@dqix/wire/menu";
import type { ActionReply, ClientMessage, MenuAnswer } from "@dqix/wire/messages";
import { playerMark, type Scene } from "@dqix/wire/picture";
import type { FieldFrame } from "@dqix/wire/stream";
import type { Console, Guest, Input } from "./console.ts";
import type { Conversation } from "./dialogue.ts";
import { delayedFieldDraw, fieldGhosts, readField } from "./field-view.ts";
import type { Game } from "./game.ts";
import type { Controls } from "./input.ts";
import { closeMenu } from "./menu.ts";
import type { MenuChannel } from "./menu-channel.ts";
import { shownBy } from "./picture.ts";
import type { Visit } from "./visit.ts";

export type Player = {
  controls: Controls;
  conversation: Conversation;
  menus?: MenuChannel;
  closeMenuOnResume?: boolean;
  visit?: Visit;
  field?: { console: Console; frame: number; facts: Field };
};

export function isMenuAnswer(m: ClientMessage) {
  return m.type === "advance" || m.type === "choose" || m.type === "pick";
}

export function isChannelRequest(m: ClientMessage) {
  return m.type === "menu" || m.type === "submitTurn" || m.type === "battleMenu" || m.type === "flee";
}

export function isPlayerAction(m: ClientMessage) {
  return isMenuAnswer(m) || isChannelRequest(m);
}

export function receiveAction(game: Game, data: Player, action: MenuAnswer | MenuRequest | BattleRequest) {
  if (isMenuAnswer(action)) {
    const reply = data.conversation.submit(game.console, action);
    if (!reply && action.type !== "pick") data.controls.release();
    return reply;
  }
  // Only a new action takes over the controls. A retry must leave later
  // presses intact. Reserve the second sample before opening a battle submenu.
  if (data.menus?.receive(action)) data.controls.release(action.type === "battleMenu");
}

export function nextInput(game: Game, data: Player): Input {
  if (data.closeMenuOnResume) return closeMenu;
  const keys = data.controls.advance();
  const input = data.conversation.input(game.console, keys, data.controls.idle);
  if (input.dialogue || input.pick) return input;
  return data.menus?.input(input, data.visit?.room, data.controls.number) ?? input;
}

// A Visit commits all its nextInputs together instead. In either case
// finish every commit before publishing so ghosts see the same tick.
export function commitPlayer(game: Game, data: Player, guests?: Iterable<Guest>) {
  const input = nextInput(game, data);
  return { input, firsts: game.advance(input, guests) };
}

// Read movement once per field update. Its first receipt advances prediction.
// The following display frame presents the same snapshot with the new scene.
export function fieldFrame(
  game: Pick<Game, "console" | "frame" | "skippable">,
  data: Pick<Player, "field" | "visit">,
  scene: Scene,
  others: Iterable<Game>,
  accepted: number,
  holdingB = false,
): FieldFrame | undefined {
  const c = game.console,
    frame = game.frame;
  const stance =
    holdingB && c.memory.subarray(0x01ffd364, 0x01ffd36a).includes(17) && !c.game.party_field_ready();
  const previous = data.field?.console === c && data.field.frame === frame - 1 ? data.field.facts : undefined;
  let facts = previous;
  if (!facts || c.fieldStep || delayedFieldDraw(c) || facts.place.id !== scene.place) {
    facts = readField(
      c,
      (previous?.tick ?? -1) + 1,
      accepted,
      data.visit && new Set(data.visit.seats.keys()),
      stance,
    );
    if (!facts) {
      // A blackout or travel film can still use the field display mode
      // while the map is unloaded. A playable field must have a local view.
      if (c.game.party_field_ready()) throw Error("Missing playable field");
      return;
    }
  }
  // Privacy and room changes take effect on the commit, even between
  // movement steps. Keep the last poses only while the same peers qualify.
  const ids: string[] = [];
  if (previous) for (const actor of previous.actors) if (actor.body.kind === "ghost") ids.push(actor.id);
  const visible = fieldGhosts(c, facts, others, ids);
  if (facts !== previous) facts.actors.push(...visible);
  else if (ids.length !== visible.length || visible.some((a, i) => ids[i] !== a.id))
    facts = { ...facts, actors: [...facts.actors.filter((a) => a.body.kind !== "ghost"), ...visible] };
  data.field = { console: c, frame, facts };
  const light = c.view.getUint16(0x0400006c, true),
    amount = Math.min(16, light & 31);
  const control = c.view.getUint16(0x04001000, true);
  const upper = c.view.getUint16(0x0400106c, true);
  const hidden = upper >> 14 === 2 && (upper & 31) >= 16;
  const hud = (control & 0x108) === 0x100 && (c.view.getUint8(0x04001008) & 3) === 1;
  const mark =
    hud &&
    !hidden &&
    (control & 0x1080) === 0x1000 &&
    playerMark(new Uint16Array(c.memory.buffer, c.memory.byteOffset + 0x07000000, 1024), scene.mapHero ?? 0);
  if (!previous && mark && facts.place.chart) facts.place.chart.initial = mark;
  return {
    facts,
    accepted,
    step: c.fieldStep,
    language: c.view.getUint32(c.game.gInput.value + 28, true),
    fade: light >> 14 === 1 ? amount : light >> 14 === 2 ? -amount : 0,
    // The party stays up while a doorway fades the map to black.
    hud,
    map: !!mark,
    locked: !!(scene.dialogue || game.skippable || (!stance && !c.game.party_field_ready())),
  };
}

export function publishPlayer(
  game: Game,
  data: Player,
  send: (reply: ActionReply) => void,
  others?: Iterable<Game>,
) {
  // A new tab has no field picture to hold behind the hidden X menu.
  if (data.closeMenuOnResume && game.console.fieldMenu) return;
  delete data.closeMenuOnResume;
  data.menus?.publish(data.visit?.room);
  const speech = data.conversation.show(game.console, game.frame);
  const caption = others && !speech ? data.conversation.caption(game.console, game.frame) : undefined;
  const shown =
    others &&
    shownBy(game.console, game.frame, {
      field: (scene) =>
        fieldFrame(
          game,
          data,
          scene,
          others,
          data.controls.number ? game.frame - data.controls.age : 0,
          data.controls.stance,
        ),
      dialogue: speech,
      list: data.conversation.list,
      caption,
      merchant: data.menus?.merchant ?? false,
    });
  if (speech && shown && !shown.scene.dialogue) data.conversation.nativeWindow();
  const reply = data.conversation.committed(game.console);
  if (reply) send(reply);
  if (shown) {
    const stage = !data.visit && game.skippable;
    if (stage) shown.scene.skip = stage;
    if (!shown.field) delete data.field;
  }
  return { speech: shown ? shown.scene.dialogue : speech, shown };
}
