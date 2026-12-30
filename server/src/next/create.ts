import { type ActionReply, type CreateHero, type CreationScreen, choices } from "@dqix/wire/messages";
import { readName } from "@dqix/world/hero";
import { startGame } from "@dqix/world/opening";
import { required } from "@dqix/world/records";
import { look } from "./field.ts";
import type { World } from "./load.ts";
import type { Rooms } from "./store.ts";

// An empty slot has one stable revision. A dropped connection can retry the
// choice on that slot, including when its reply was lost after commit.
export function creation(world: World, revision: string, language: number, job = 0): CreationScreen {
  const { creator } = world.opening(language);
  const defaults = Array.from({ length: choices.gender }, (_, gender) => {
    const initial = {
      gender,
      body: 2,
      face: 0,
      hair: 0,
      skin: 3,
      eyes: gender ? 5 : 0,
      hairColour: gender ? 3 : 0,
    };
    const bodies = Array.from({ length: choices.body }, (_, body) => {
      const { width, height } = look(required(creator.look({ ...initial, body }, job)));
      return { width, height };
    });
    return { initial, bodies };
  });
  const { arms, worn } = look(required(creator.look(required(defaults[0]).initial, job)));
  const { torso, legs, feet } = worn;
  return {
    type: "creation",
    revision,
    language,
    defaults,
    // The preview uses the neutral palette before a party colour is assigned.
    outfit: { arms, colour: 0, worn: { torso: required(torso), legs: required(legs), feet: required(feet) } },
  };
}

export function create(
  world: World,
  rooms: Rooms,
  hero: string,
  language: number,
  input: CreateHero,
): ActionReply {
  const { id } = input;
  const reply = { type: "actionReply", id } as const;
  if (input.revision !== hero) return { ...reply, reason: "stale" };
  return rooms.db
    .transaction((): ActionReply => {
      const old = rooms.db.query<{ id: string }, [string]>("SELECT id FROM creations WHERE hero=?").get(hero);
      if (old) return old.id === id ? reply : { ...reply, reason: "stale" };
      const data = world.opening(language);
      if (!data.creator.glyphsFor(input.name)) return { ...reply, reason: "name" };
      const random = crypto.getRandomValues(new Uint32Array(3));
      const game = startGame(data, input, {
        id: crypto.getRandomValues(new Uint8Array(6)),
        random: { seed: required(random[0]) },
        field: { hi: required(random[1]), lo: required(random[2]) },
        seconds: 0,
        loading: [],
      });
      rooms.start(hero, game);
      rooms.db
        .query("INSERT INTO creations(hero,id,request,language,name) VALUES(?,?,?,?,?)")
        .run(hero, id, JSON.stringify(input), language, readName(game.hero.party(0).nameGlyphs) ?? "");
      return reply;
    })
    .immediate();
}
