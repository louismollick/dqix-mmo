import type { Database } from "bun:sqlite";
import { BUTTONS, Console, type Input, type Language, type Program } from "./console.ts";
import { storable } from "./save.ts";

type Record = { version: string; frame: number; checkpoint: number; state: Uint8Array; held: string };
type Change = { frame: number; pressed: string };

/** Advance the title's first choice. Stop before any input can edit the Hero. */
function boot(game: Console) {
  let menu = false;
  for (let i = 0; i < 2400; i++) {
    game.frame({ buttons: i % 24 < 4 ? BUTTONS.a : 0 });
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
  readonly console: Console;
  frame = 0;
  #pressed = JSON.stringify({ buttons: 0 });
  #save: Uint8Array | null;

  constructor(
    readonly db: Database,
    readonly program: Program,
    readonly hero: string,
    save: Uint8Array | null,
    language: Language = 1,
  ) {
    this.#save = save;
    const record = db.query<Record, [string]>("SELECT * FROM games WHERE hero=?").get(hero);
    if (record && record.version !== program.version)
      throw new Error("this Hero needs the previous game build");
    const game = new Console(program, {
      language,
      bootTime: Math.floor(Date.now() / 1000),
      ...(save && { save }),
    });
    this.console = game;
    if (!record) {
      boot(game);
      db.query("INSERT INTO games VALUES (?,?,0,0,?,?)").run(
        hero,
        program.version,
        Bun.zstdCompressSync(game.state()),
        this.#pressed,
      );
      return;
    }
    game.restore(Bun.zstdDecompressSync(record.state));
    this.frame = record.checkpoint;
    this.#pressed = record.held;
    const changes = db
      .query<Change, [string]>("SELECT frame,pressed FROM inputs WHERE hero=? ORDER BY frame")
      .all(hero);
    let next = 0;
    let input: Input = JSON.parse(this.#pressed);
    while (this.frame < record.frame) {
      const change = changes[next];
      if (change && change.frame === this.frame + 1) {
        this.#pressed = change.pressed;
        input = JSON.parse(this.#pressed);
        next++;
      }
      game.frame(input);
      this.frame++;
    }
  }

  advance(input: Input) {
    this.console.frame(input);
    this.frame++;
    const pressed = JSON.stringify(input);
    const save = this.console.save;
    const newSave = (!this.#save || Buffer.compare(save, this.#save) !== 0) && storable(save, this.#save);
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
      if (newSave)
        this.db
          .query("UPDATE heroes SET backup=save,save=?,updated=? WHERE id=?")
          .run(save, Date.now(), this.hero);
    })();
    this.#pressed = pressed;
    if (newSave) this.#save = save.slice();
  }
}
