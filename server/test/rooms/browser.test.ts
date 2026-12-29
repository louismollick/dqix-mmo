import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { validField } from "@dqix/wire/field";
import type { MenuRequest, MenuState } from "@dqix/wire/menu";
import type { ActionReply } from "@dqix/wire/messages";
import { required } from "@dqix/world/records";
import { importCard } from "@dqix/world/save";
import { MenuStream } from "../../../client/src/game/menu-stream.ts";
import { Accounts, openDatabase } from "../../src/accounts.ts";
import { BUTTONS, Console, loadProgram } from "../../src/console.ts";
import { readField } from "../../src/field-view.ts";
import { Browser } from "../../src/next/browser.ts";
import { FieldProjection, vitals } from "../../src/next/field.ts";
import { loadWorld } from "../../src/next/load.ts";
import { Sessions } from "../../src/next/session.ts";
import { Rooms } from "../../src/next/store.ts";
import { readVitals } from "../../src/vitals.ts";

const { DQIX_ROM = "", DQIX_STORY_TRIAL = "", DQIX_PARTY_SAVES = "", DQIX_BASE_SAVE = "" } = process.env;
const compare = test.skipIf(!DQIX_ROM || !DQIX_STORY_TRIAL || !DQIX_PARTY_SAVES || !DQIX_BASE_SAVE);

compare(
  "the browser receives the same initial party, map and visible scenery from a saved room",
  () => {
    const program = loadProgram(DQIX_ROM);
    const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL);
    const projection = new FieldProjection(world.places);
    for (const name of ["t0", "f0", "2", "base"]) {
      const save = readFileSync(name === "base" ? DQIX_BASE_SAVE : join(DQIX_PARTY_SAVES, `${name}.sav`));
      const c = new Console(program, { bootTime: 1760000000, save });
      for (let i = 0; i < 2400 && !c.game.party_ready(0); i++)
        c.frame({ buttons: i % 24 < 4 ? BUTTONS.a : 0 });
      for (let i = 0; i < 60; i++) c.frame({ buttons: 0 });
      const old = readField(c, 0, 0);
      const { hero } = importCard(save);
      const trip = world.room.field.open(hero, { seed: 1, hi: 2, lo: 3 });
      if (!old || !trip) throw Error("Missing field");
      const facts = projection.project(hero, trip, 0, true);
      expect(validField(facts)).toBe(true);
      // Compare booleans so failures never dump names or the contents of a save.
      expect(Bun.deepEquals(vitals(hero), readVitals(c)?.members)).toBe(true);
      expect(
        Bun.deepEquals(
          facts.actors.find((a) => a.id === facts.leader)?.body,
          old.actors.find((a) => a.id === old.leader)?.body,
        ),
      ).toBe(true);
      expect(
        facts.place.id === old.place.id &&
          facts.place.map === old.place.map &&
          facts.place.sky === old.place.sky,
      ).toBe(true);
      const transforms = (f: typeof facts) => f.place.props.map(({ alpha: _, ...p }) => p);
      expect(Bun.deepEquals(transforms(facts), transforms(old))).toBe(true);
      expect(facts.steering === old.steering && facts.place.shadowAlpha === old.place.shadowAlpha).toBe(true);
    }
  },
  30000,
);

compare(
  "only current browser offers can pause the room, and a reconnect restores the open menu",
  () => {
    const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL);
    const db = openDatabase(":memory:");
    const sessions = new Sessions(new Rooms(db, world.room));
    try {
      const accounts = new Accounts(db);
      const { id, code } = accounts.provision(readFileSync(join(DQIX_PARTY_SAVES, "t0.sav")));
      const hero = required(accounts.list(id)[0]).id,
        token = required(accounts.signIn(code) ?? undefined);
      function attach() {
        const stream = new MenuStream();
        let state: MenuState | null = null;
        let reply: ActionReply | undefined;
        const peer = new Browser(
          world,
          sessions,
          { hero, token, language: 1 },
          (data) => {
            if (typeof data !== "string") return;
            const message = JSON.parse(data);
            if (message.type === "menuOffer" || message.type === "actionReply") {
              const update = stream.receive(message);
              state = update.state;
              if (update.type === "actionReply") reply = update;
            } else expect(["roster", "notice", "line", "ask", "dismiss"]).toContain(message.type);
          },
          () => {
            throw Error("Unexpected disconnect");
          },
        );
        sessions.connect(peer);
        peer.receive(JSON.stringify({ type: "menus" }));
        return {
          state: () => required(state ?? undefined),
          send: (m: MenuRequest) => {
            reply = undefined;
            peer.receive(JSON.stringify(m));
            return required<ActionReply>(reply);
          },
          peer,
        };
      }
      const first = attach(),
        initial = first.state();
      expect(initial.open).toBe(false);
      const open = {
        type: "menu",
        revision: initial.revision,
        id: crypto.randomUUID(),
        action: { kind: "openMenu" },
      } as const;
      expect(first.send(open).reason).toBeUndefined();
      expect(first.state().open).toBe(true);
      first.peer.stop();
      const next = attach();
      expect(next.state().open).toBe(true);
      expect(next.send({ ...open, id: crypto.randomUUID(), action: { kind: "closeMenu" } }).reason).toBe(
        "stale",
      );
      expect(next.state().open).toBe(true);
      expect(
        next.send({
          ...open,
          id: crypto.randomUUID(),
          revision: next.state().revision,
          action: { kind: "closeMenu" },
        }).reason,
      ).toBeUndefined();
      expect(next.state().open).toBe(false);
      expect(next.send(open).reason).toBeUndefined();
      expect(next.state().open).toBe(false);
      next.peer.stop();
    } finally {
      sessions.stop();
      db.close();
    }
  },
  30000,
);

const { DQIX_QUESTS, DQIX_STORY_SAVES } = process.env;
test.skipIf(!DQIX_ROM || !DQIX_STORY_TRIAL || !DQIX_QUESTS || !DQIX_STORY_SAVES)(
  "a travel or healer save only sends walking pose fields on arrival",
  () => {
    const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL);
    const projection = new FieldProjection(world.places);
    for (const path of [
      join(required(DQIX_QUESTS), "travel", "start.sav"),
      join(required(DQIX_STORY_SAVES), "0018548.sav"),
    ]) {
      const { hero } = importCard(readFileSync(path));
      const trip = world.room.field.open(hero, { seed: 1, hi: 2, lo: 3 });
      if (!trip) throw Error("Missing field");
      const facts = projection.project(hero, trip, 0, true);
      expect(validField(facts)).toBe(true);
      expect("facing" in required(facts.contacts).pose).toBe(false);
    }
  },
  30000,
);
