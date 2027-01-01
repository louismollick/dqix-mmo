import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { ArtReader } from "@dqix/wire/art";
import type { Field } from "@dqix/wire/facts";
import { Decoder } from "@dqix/wire/stream";
import { Hero } from "@dqix/world/hero";
import { required } from "@dqix/world/records";
import type { Route } from "../../../world/test/joined/quests.ts";
import { Browser } from "../../src/next/browser.ts";
import { fieldAction } from "../../src/next/field-input.ts";
import { loadWorld } from "../../src/next/load.ts";
import { harness } from "./harness.ts";

test("the field accepts only a B press or one of four equipped directions", () => {
  for (const slot of [null, 0, 1, 2, 3]) {
    const a = { kind: "gesture", slot } as const;
    expect(fieldAction(a)).toEqual(a);
    expect(fieldAction({ ...a, sequence: [1] })).toBeUndefined();
    expect(fieldAction({ ...a, area: 1 })).toBeUndefined();
  }
  for (const slot of [undefined, -1, 0.5, 4, "0", false, []])
    expect(fieldAction({ kind: "gesture", slot })).toBeUndefined();
});

const { DQIX_ROM: path, DQIX_JOINED_TRIAL: dir, DQIX_STORY_TRIAL: story } = process.env;
if (!path || !dir || !story) test.skip("room gesture controls", () => {});
else {
  const world = loadWorld(path, story);
  const routes: Route[] = JSON.parse(
    readFileSync(join(dir, "..", "quest-gesture-1/quests.inputs.json"), "utf8"),
  );
  const start = Buffer.from(required(routes[0]).start, "base64");

  test("a held direction needs a fresh edge after the menu loads, including across heartbeats", () => {
    using t = harness(world.room, start);
    const p = t.player("a");
    t.sessions.disconnect(p.peer);
    const decoder = new Decoder(new ArtReader(world.places.rom));
    let field: Field | undefined;
    const leader = () => required(field?.actors.find((a) => a.id === field?.leader)).activity;
    const replies: string[] = [];
    const browser = new Browser(
      world,
      t.sessions,
      { hero: p.hero, token: p.peer.token, language: 1 },
      (data) => {
        if (typeof data !== "string") field = decoder.decode(data).field?.facts;
        else if (JSON.parse(data).type === "actionReply") replies.push(data);
      },
      () => {
        throw Error("unexpected close");
      },
    );
    let number = 0;
    const pad = (buttons: number) =>
      browser.receive(JSON.stringify({ type: "input", number: ++number, buttons }));
    const held = () => browser.receive(JSON.stringify({ type: "heartbeat", held: true }));
    const count = () => Buffer.from(Hero.read(p.seat().slot).records).readUInt32LE(0xb8) & 1023;
    try {
      t.sessions.connect(browser);
      const initial = p.trip().leader;
      pad(2);
      t.advance();
      pad(66);
      t.advance();
      t.advance();
      expect(field?.tricks).toBeUndefined();
      t.advance();
      expect(field?.tricks).toEqual(Array.from(Hero.read(p.seat().slot).tricks, (id) => Math.max(0, id)));
      held();
      pad(66);
      t.advance();
      expect(count()).toBe(0);
      pad(2);
      pad(66);
      expect(count()).toBe(0);
      t.advance();
      expect(field?.tricks).toBeUndefined();
      expect(count()).toBe(1);
      held();
      pad(66);
      t.advance();
      expect(count()).toBe(1);
      expect(p.trip().leader.x).toBe(initial.x);
      expect(p.trip().leader.z).toBe(initial.z);
      const activity = leader();
      expect(activity).toMatchObject({
        kind: "gesture",
        gesture: Hero.read(p.seat().slot).tricks[0],
        once: true,
      });
      expect(activity.rate).toBeGreaterThan(0);
      pad(0);
      pad(128);
      t.advance();
      expect(p.trip().leader.moving).toBeFalse();
      pad(0);
      // A replacement connection must resume the same clip and clock.
      t.sessions.disconnect(browser);
      t.sessions.connect(browser);
      expect(leader()).toEqual(activity);
      for (let i = 0; i < 200 && leader().kind === "gesture"; i++) {
        expect(leader()).toEqual(activity);
        t.advance();
      }
      expect(leader().kind).toBe("idle");
      expect(p.trip().leader.x).toBe(initial.x);
      expect(p.trip().leader.z).toBe(initial.z);
      expect(count()).toBe(1);
      pad(128);
      t.advance();
      expect(p.trip().leader.moving).toBeTrue();
      pad(2);
      expect(p.seat().walk).toBeNull();
      t.advance();
      expect(p.trip().leader.moving).toBeFalse();
      pad(0);
      expect(p.seat().gesture).toBeUndefined();
      t.advance();
      t.advance();
      expect(count()).toBe(1);
      pad(2);
      for (let i = 0; i < 4; i++) t.advance();
      expect(field?.tricks).toBeDefined();
      t.sessions.disconnect(browser);
      t.sessions.connect(browser);
      t.advance();
      expect(field?.tricks).toBeUndefined();
      expect(replies).toEqual([]);
    } finally {
      browser.stop();
    }
  });
  test("a lost guest pad releases on the next Visit update while the host keeps walking", () => {
    using t = harness(world.room, readFileSync(join(dir, "..", "party/1.sav")));
    const host = t.player("a"),
      guest = t.player("b");
    t.sessions.join(host.id, guest.id);
    const revision = host.open().revision;
    const before = guest.trip().leader;
    guest.send({ type: "field", id: "press", revision, action: { kind: "gesture", slot: null } });
    host.send({ type: "walk", id: "walk", revision, direction: 6434, steps: 8 });
    for (let i = 0; i < 4; i++) t.advance();
    expect(guest.trip().gesture).toBe(4);
    expect(guest.trip().leader.x).toBe(before.x);
    expect(host.trip().leader.moving).toBeTrue();
    t.sessions.disconnect(guest.peer);
    t.advance();
    expect(guest.seat().gesture).toBeUndefined();
    expect(guest.trip().gesture).toBe(0);
    expect(host.trip().leader.moving).toBeTrue();
  });
  test("stale, early and duplicate choices cannot select a gesture or keep a lost pad held", () => {
    using t = harness(world.room, start);
    const p = t.player("b");
    const revision = p.open().revision;
    const choose = (slot: number | null, id: string, choice?: number) => {
      p.send({
        type: "field",
        id,
        revision,
        action: { kind: "gesture", slot },
        ...(choice === undefined ? {} : { choice }),
      });
      return required(t.rooms.receipt(p.hero, id)).reason;
    };
    expect(choose(0, "no-press")).toBe("choice");
    const old = p.seat().choice ?? 0;
    expect(choose(null, "press")).toBeUndefined();
    expect(choose(null, "press-again")).toBe("choice");
    p.send({ type: "menu", revision, id: "menu", action: { kind: "openMenu" } });
    expect(t.rooms.receipt(p.hero, "menu")?.reason).toBe("busy");
    p.send({ type: "field", revision, id: "save", action: { kind: "save" } });
    expect(t.rooms.receipt(p.hero, "save")?.reason).toBe("choice");
    for (let i = 0; i < 3; i++) t.advance();
    expect(choose(0, "early")).toBe("choice");
    t.advance();
    expect(choose(0, "stale", old)).toBe("stale");
    expect(p.seat().gesture).toBeNull();
    t.sessions.disconnect(p.peer);
    t.sessions.connect(p.peer);
    expect(choose(0, "lost")).toBe("choice");
    t.advance();
    t.advance();
    p.send({ type: "menu", revision, id: "open", action: { kind: "openMenu" } });
    expect(p.seat().menu).toBeTrue();
    expect(choose(null, "in-menu")).toBe("choice");
    p.send({ type: "menu", revision, id: "close", action: { kind: "closeMenu" } });
    expect(choose(null, "press2")).toBeUndefined();
    for (let i = 0; i < 4; i++) t.advance();
    expect(choose(0, "select")).toBeUndefined();
    expect(choose(0, "repeat")).toBe("choice");
    t.advance();
    expect(choose(0, "select")).toBeUndefined();
    t.advance();
    expect(p.seat().gesture).toBeUndefined();
    expect(Buffer.from(Hero.read(p.seat().slot).records).readUInt32LE(0xb8) & 1023).toBe(1);
  });
}
