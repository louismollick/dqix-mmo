import type { Database } from "bun:sqlite";
import { packPicture, unpackPicture } from "@dqix/wire/picture";
import { BUTTONS, Console, type Input, type Language, type Program } from "./console.ts";
import { takePicture } from "./picture.ts";
import { hasQuickSave, SLOT, storable } from "./save.ts";
import { readVitals } from "./vitals.ts";

type Record = { version: string; frame: number; checkpoint: number; state: Uint8Array; held: string };
type Change = { frame: number; pressed: string };

/** Advance the title's first choice. Stop before any input can edit the Hero. */
async function boot(game: Console, pause: () => Promise<void>) {
  let menu = false;
  for (let i = 0; i < 2400; i++) {
    game.frame({ buttons: i % 24 < 4 ? BUTTONS.a : 0 });
    if (i % 32 === 0) await pause();
    if (i < 120) continue;
    if (game.memory[0x01ffd366] === 21) return; // character creation
    if (game.memory[0x02109da4] === 1) menu = true;
    else if (menu) return; // Continue accepted
  }
  throw new Error("title did not open a Hero");
}

/** A checkpoint plus the exact number of ticks for which each input was held.
 * Only committed frames may be shown. On a drop there are no more ticks.
 */
export class Game {
  frame = 0;
  #profile = "";
  #pressed = JSON.stringify({ buttons: 0 });
  #save: Uint8Array | null;

  private constructor(
    readonly db: Database,
    readonly console: Console,
    readonly hero: string,
    save: Uint8Array | null,
  ) {
    this.#save = save;
  }

  static async open(
    db: Database,
    program: Program,
    hero: string,
    save: Uint8Array | null,
    language: Language = 1,
    active = () => true,
  ) {
    // Let other players run during boot and replay. A newer connection owns this Hero immediately.
    const pause = async () => {
      await new Promise<void>((resolve) => setImmediate(resolve));
      if (!active()) throw new Error("cancelled");
    };
    const record = db.query<Record, [string]>("SELECT * FROM games WHERE hero=?").get(hero);
    if (record && record.version !== program.version)
      throw new Error("this Hero needs the previous game build");
    const game = new Console(program, {
      language,
      bootTime: Math.floor(Date.now() / 1000),
      ...(save && { save }),
    });
    const session = new Game(db, game, hero, save);
    if (!record) {
      await boot(game, pause);
      db.query("INSERT INTO games VALUES (?,?,0,0,?,?)").run(
        hero,
        program.version,
        Bun.zstdCompressSync(game.state()),
        session.#pressed,
      );
      return session;
    }
    game.restore(Bun.zstdDecompressSync(record.state));
    session.frame = record.checkpoint;
    session.#pressed = record.held;
    const changes = db
      .query<Change, [string]>("SELECT frame,pressed FROM inputs WHERE hero=? ORDER BY frame")
      .all(hero);
    let next = 0;
    let input: Input = JSON.parse(session.#pressed);
    while (session.frame < record.frame) {
      const change = changes[next];
      if (change && change.frame === session.frame + 1) {
        session.#pressed = change.pressed;
        input = JSON.parse(session.#pressed);
        next++;
      }
      game.frame(input);
      session.frame++;
      if (session.frame % 32 === 0) await pause();
    }
    return session;
  }

  background() {
    const row = this.db
      .query<{ picture: Uint8Array }, [string]>("SELECT picture FROM backgrounds WHERE hero=?")
      .get(this.hero);
    return row && unpackPicture(Bun.zstdDecompressSync(row.picture));
  }

  advance(input: Input) {
    // The field's overlay (3) hands control to the X menu (2) before the
    // menu paints. Submenus can replace both screens for arbitrarily long.
    const overlay = this.console.memory[0x01ffd364];
    const writes = this.console.saveWrites;
    this.console.frame(input);
    this.frame++;
    const pressed = JSON.stringify(input);
    const save = this.console.save;
    // The game writes a church log first and its mirror two frames later.
    // Both halves can have valid checksums during the gap.
    const newSave =
      this.console.saveWrites !== writes &&
      (!this.#save || Buffer.compare(save, this.#save) !== 0) &&
      storable(save, this.#save) &&
      (hasQuickSave(save) ||
        Buffer.compare(save.subarray(16, 28644), save.subarray(SLOT + 16, SLOT + 28644)) === 0);
    const checkpoint = this.frame % 3600 === 0;
    this.db.transaction(() => {
      const result = this.db
        .query("UPDATE games SET frame=? WHERE hero=? AND frame=?")
        .run(this.frame, this.hero, this.frame - 1);
      if (!result.changes) throw new Error("stale game");
      if (pressed !== this.#pressed)
        this.db.query("INSERT INTO inputs VALUES (?,?,?)").run(this.hero, this.frame, pressed);
      if (checkpoint) {
        const state = Bun.zstdCompressSync(this.console.state());
        this.db
          .query("UPDATE games SET checkpoint=frame,state=?,held=? WHERE hero=?")
          .run(state, pressed, this.hero);
        this.db.query("DELETE FROM inputs WHERE hero=?").run(this.hero);
      }
      const next = this.console.memory[0x01ffd364];
      if (overlay === 3 && next === 2) {
        const picture = takePicture(this.console);
        this.db
          .query("INSERT OR REPLACE INTO backgrounds VALUES (?,?)")
          .run(this.hero, Bun.zstdCompressSync(packPicture(picture)));
      } else if (overlay !== 3 && next === 3) {
        this.db.query("DELETE FROM backgrounds WHERE hero=?").run(this.hero);
      }
      // A new Hero has a name long before the first church save. Show
      // the most recent level and vocation even between portable saves.
      if (this.frame % 30 === 1 || newSave) {
        const member = readVitals(this.console)?.members.find((m) => m.hero);
        if (member) {
          const key = JSON.stringify([member.name, member.level, member.vocation]);
          if (key !== this.#profile || this.frame % 1800 === 1 || newSave) {
            this.db
              .query("INSERT OR REPLACE INTO profiles VALUES (?,?,?,?,?)")
              .run(this.hero, member.name, member.level, member.vocation, Date.now());
            this.#profile = key;
          }
        }
      }
      if (newSave)
        this.db
          .query("UPDATE heroes SET backup=save,save=?,updated=? WHERE id=?")
          .run(save, Date.now(), this.hero);
    })();
    this.#pressed = pressed;
    if (newSave) this.#save = save.slice();
  }
}
