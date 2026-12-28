import type { BattleRequest } from "@dqix/wire/battle";
import type { MenuRequest } from "@dqix/wire/menu";
import type { ActionReply, ClientMessage, MenuAnswer } from "@dqix/wire/messages";
import type { Guest, Input } from "./console.ts";
import type { Conversation } from "./dialogue.ts";
import type { Game } from "./game.ts";
import type { FieldModels } from "./ghost.ts";
import type { Controls } from "./input.ts";
import { closeMenu } from "./menu.ts";
import type { MenuChannel } from "./menu-channel.ts";
import { shownBy } from "./picture.ts";
import type { Visit } from "./visit.ts";
import { addWalking } from "./walk.ts";

export type Player = {
  controls: Controls;
  conversation: Conversation;
  menus?: MenuChannel;
  closeMenuOnResume?: boolean;
  visit?: Visit;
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

export function publishPlayer(
  game: Game,
  data: Player,
  send: (reply: ActionReply) => void,
  models?: FieldModels,
) {
  // A new tab has no field picture to hold behind the hidden X menu.
  if (data.closeMenuOnResume && game.console.fieldMenu) return;
  delete data.closeMenuOnResume;
  data.menus?.publish(data.visit?.room);
  const speech = data.conversation.show(game.console, game.frame);
  const caption = models && !speech ? data.conversation.caption(game.console, game.frame) : undefined;
  const shown =
    models &&
    shownBy(game.console, game.frame, models, {
      dialogue: speech,
      caption,
      merchant: data.menus?.merchant ?? false,
    });
  if (speech && shown && !shown.scene.dialogue) data.conversation.nativeWindow();
  if (shown && data.conversation.list) shown.scene.list = data.conversation.list;
  const reply = data.conversation.committed(game.console);
  if (reply) send(reply);
  if (shown) {
    const stage = !data.visit && game.skippable;
    if (stage) shown.scene.skip = stage;
    const { controls } = data;
    addWalking(game.console, shown, controls.number ? game.frame - controls.age : 0, controls.stance);
  }
  return { speech: shown ? shown.scene.dialogue : speech, shown };
}
