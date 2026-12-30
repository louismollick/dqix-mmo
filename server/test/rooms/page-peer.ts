import { ArtReader } from "@dqix/wire/art";
import type { Dialogue } from "@dqix/wire/facts";
import type { MenuRequest, MenuState } from "@dqix/wire/menu";
import type { ActionReply, CreateHero, CreationScreen } from "@dqix/wire/messages";
import { Decoder } from "@dqix/wire/stream";
import { required } from "@dqix/world/records";
import type { Scene } from "@dqix/world/story";
import { MenuStream } from "../../../client/src/game/menu-stream.ts";
import { Accounts } from "../../src/accounts.ts";
import { Browser } from "../../src/next/browser.ts";
import type { World } from "../../src/next/load.ts";
import { harness } from "./harness.ts";

export function book(world: World, card: Uint8Array, language: number) {
  const { db, rooms, sessions, advance } = harness(world.room, card);
  const accounts = new Accounts(db);
  const { id, code } = accounts.provision(card);
  const hero = required(accounts.list(id)[0]).id,
    token = required(accounts.signIn(code) ?? undefined);
  function attach() {
    const stream = new MenuStream();
    const decoder = new Decoder(new ArtReader(world.places.rom));
    let dialogue: Dialogue | undefined;
    let creation: CreationScreen | undefined;
    let state: MenuState | null = null;
    let reply: ActionReply | undefined;
    const peer = new Browser(
      world,
      sessions,
      { hero, token, language },
      (data) => {
        if (typeof data !== "string") {
          dialogue = decoder.decode(data).scene.dialogue;
          return;
        }
        const message = JSON.parse(data);
        if (message.type === "creation") creation = message;
        if (message.type !== "menuOffer" && message.type !== "actionReply") return;
        const update = stream.receive(message);
        state = update.state;
        if (update.type === "actionReply") reply = update;
      },
      () => {
        throw Error("Unexpected disconnect");
      },
    );
    sessions.connect(peer);
    peer.receive(JSON.stringify({ type: "menus" }));
    return {
      get dialogue() {
        return required(dialogue);
      },
      answer(
        option?: string,
        revision = required(dialogue).page.revision,
        id = `${revision}_${crypto.randomUUID()}`,
      ) {
        reply = undefined;
        peer.receive(JSON.stringify({ type: option ? "choose" : "advance", option, revision, id }));
        return required<ActionReply>(reply);
      },
      get creator() {
        return required(creation);
      },
      register(action: CreateHero) {
        reply = undefined;
        peer.receive(JSON.stringify(action));
        return required<ActionReply>(reply);
      },
      get state() {
        return required(state ?? undefined);
      },
      send(
        action: MenuRequest["action"],
        revision = required(state ?? undefined).revision,
        id: string = crypto.randomUUID(),
      ) {
        reply = undefined;
        peer.receive(JSON.stringify({ type: "menu", action, revision, id }));
        return required<ActionReply>(reply);
      },
      stop: () => peer.stop(),
    };
  }
  return {
    attach,
    advance,
    // Start the browser at the selected counter, with all subsequent
    // decisions made by the usual attachment, room and storage.
    service(name: Extract<Scene, { type: "service" }>["name"], args: number[] = []) {
      const { slot: _, hero: idOwner, ...seat } = required(rooms.open(hero)?.seats[0]);
      const trip = required(seat.trip ?? undefined);
      trip.scene = { type: "service", name, args };
      db.query("UPDATE room_seats SET place=? WHERE hero=?").run(JSON.stringify(seat), idOwner);
    },
    seat: () => required(rooms.open(hero)?.seats[0]),
    [Symbol.dispose]() {
      sessions.stop();
      db.close();
    },
  };
}
