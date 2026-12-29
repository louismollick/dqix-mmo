import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { Accounts, openDatabase } from "../../server/src/accounts.ts";
import { finishCreation } from "../../server/src/creation.ts";
import { Game } from "../../server/src/game.ts";
import { event } from "../../server/src/scene.ts";
import { quickSave } from "../src/field/trip.ts";
import { blankCard, playerId, readOpening, startGame } from "../src/opening.ts";
import { importCard } from "../src/save.ts";
import { instrument, observe } from "./kit/instrument.ts";
import { party, program, state } from "./kit/reference.ts";
import { deep, restore } from "./restore.ts";

test.skipIf(!process.env.DQIX_ROM)(
  "character confirmation to a complete opening checkpoint on a blank card",
  async () => {
    const build = process.env.DQIX_BUILD ?? join(import.meta.dir, "../../game/build");
    const trace = instrument(
      readFileSync(join(build, "game.wasm")),
      /GeneratePlayerId|GetCurrentTimestamp|UpdateFieldItemSpots|PickLoadingSlimeColor/,
      false,
      true,
    );
    const p = { ...program(), code: trace.code };
    const db = openDatabase(":memory:");
    try {
      const accounts = new Accounts(db);
      const id = accounts.create(accounts.provision().id)?.id;
      if (!id) throw Error("No account");
      const game = await Game.open(db, p, id, null, 1);
      const data = readOpening(p.rom, 1, p.modules);
      expect(Buffer.compare(blankCard(data), game.console.save)).toBe(0);
      const c = game.console.copy();
      const g = c.game as typeof c.game & {
        observer: WebAssembly.Table;
        trace: WebAssembly.Global;
        _ZNK9GameState21GetEffectiveDeltaTimeEv(state: number): number;
      };
      const field = () => ({ hi: c.view.getUint32(0x2108de0, true), lo: c.view.getUint32(0x2108ddc, true) });
      const seed = () => c.view.getUint32(0x20eef30, true);
      const clock = () => Number(c.view.getBigUint64(g.gHost.value, true));
      for (const gender of [0, 1])
        for (let n = 0; n < (deep ? 5 : 1); n++) {
          const choice = {
            type: "createHero" as const,
            id: "test",
            revision: "",
            gender,
            body: n,
            face: n * 2,
            hair: n * 2 + 1,
            eyes: n,
            skin: n,
            hairColour: n,
            name: [6],
          };
          const result = await finishCreation(game.console, choice, () => true);
          if (!result || result === "name") throw Error("Creation failed");
          c.restore(result.state);
          // Vary both streams and the device input before the original starts the game.
          const sample = 1 + n + 5 * gender;
          c.view.setUint32(0x20eef30, Math.imul(sample, 0x7654321), true);
          c.view.setUint32(0x2108ddc, Math.imul(sample, 0x89abcdef), true);
          const mac = Math.imul(sample, 0x9e3779b9);
          c.view.setInt32(0x27ffcf6, mac, true);
          const boot = Number(c.view.getBigUint64(g.gInput.value, true));
          const loading: ("colour" | number)[] = [];
          let ticks = 0,
            seconds = 0,
            identity = false;
          observe(g.observer, (i, _a, _b, _d, kind) => {
            const name = trace.names[i] ?? "";
            if (name.includes("GeneratePlayerId")) {
              identity = kind === -2;
              if (identity) seconds = boot + Math.trunc(clock() / 33513982);
            }
            if (kind !== -2) return;
            if (identity && !ticks && name.includes("GetCurrentTimestamp"))
              ticks = Math.trunc(clock() / 64) + 1;
            if (name.includes("PickLoadingSlimeColor")) loading.push("colour");
            if (name.includes("UpdateFieldItemSpots"))
              loading.push(g._ZNK9GameState21GetEffectiveDeltaTimeEv(state));
          });
          g.trace.value = 1;
          let start = 0;
          const random = { seed: seed() };
          const before = field();
          for (let frame = 0; frame < 1500; frame++) {
            c.frame({ buttons: frame % 24 < 5 ? 1 : 0 });
            if (c.memory[party + 0x2c8c] === 3) {
              start = clock();
              break;
            }
          }
          expect(start).toBeGreaterThan(0);
          expect(ticks).toBeGreaterThan(0);
          // Finish loading models while the introductory event owns the field.
          for (let frame = 0; frame < 160; frame++) c.frame({ buttons: 0 });
          g.trace.value = 0;
          const opening = startGame(data, choice, {
            id: playerId(seconds, ticks, mac),
            random,
            field: before,
            loading,
            seconds: Math.trunc((clock() - start) / 33513982),
          });
          expect(opening.trip.scene).toEqual({ type: "event", id: event(c) });
          expect(opening.trip.field).toEqual(field());
          expect(opening.trip.clock).toEqual({
            index: c.view.getUint8(0x2109020),
            seconds: c.view.getFloat32(0x2109024, true),
          });
          expect(opening.trip.random.seed).toBe(seed());
          const card = p.writeQuickSave(c.memory);
          if (!card) throw Error("Original refused checkpoint");
          expect(Buffer.compare(opening.card, card)).toBe(0);
          const { hero, log } = importCard(opening.card);
          expect(log).toBeNull();
          expect(Buffer.compare(opening.hero.seal(), hero.seal())).toBe(0);
          const trip = restore(opening.trip);
          expect(quickSave(opening.card, hero, trip, "solo").kind).toBe("refused");
        }
    } finally {
      db.close();
    }
  },
);
