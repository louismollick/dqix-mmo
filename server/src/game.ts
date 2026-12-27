import type { Database } from "bun:sqlite";
import { createHash } from "node:crypto";
import type { HeroCollection, TitleId } from "@dqix/wire/collection";
import type { ActionReply, CreateHero, Opening } from "@dqix/wire/messages";
import { Encoder } from "@dqix/wire/stream";
import { Receipts } from "./actions.ts";
import { readSnapshot, writeSnapshot } from "./checkpoint.ts";
import { readCollection, recordProgress } from "./collection.ts";
import { BUTTONS, Console, type Guest, type Input, type Language, type Program } from "./console.ts";
import { creating, finishCreation, slices } from "./creation.ts";
import { validCreation } from "./input.ts";
import { Party } from "./party.ts";
import { shownBy } from "./picture.ts";
import { hasAdventureLog, hasQuickSave, resumeSlot, SLOT, storable, summarize } from "./save.ts";
import { finishOpening, opening } from "./scene.ts";
import { shopWeek } from "./shop.ts";
import { readVitals } from "./vitals.ts";

export type GameRecord = {
  version: string;
  frame: number;
  checkpoint: number;
  held: string;
};
// A solo session may have been opened before this Hero joined a Visit.
// Frame alone cannot detect that change. Match the seat in the write itself.
const ownership = "hero=? AND frame=? AND (SELECT host FROM seats WHERE hero=games.hero) IS ?";

const released = JSON.stringify({ buttons: 0 } satisfies Input);

// Run before accepting connections. A Visit cannot replay with even one
// incompatible seat. Deleting a game also clears its journal and snapshots.
// Stored saves are never touched: only valid ones are ever written.
export function resetIncompatibleGames(db: Database, program: Program) {
  const { version } = program;
  const count = db.transaction(() => {
    // Change the replay build only after a trial restore. No frame, even
    // one with unchanged input, can be replayed across this boundary.
    const candidates = db.query<{ hero: string; slot: number | null }, [string, number]>(`
      SELECT g.hero,s.slot FROM games g LEFT JOIN seats s USING(hero) LEFT JOIN visits v USING(host)
      WHERE version<>?1 AND length(version)=length(?1) AND substr(version,1,65)=substr(?1,1,65)
        AND frame=checkpoint AND NOT EXISTS (SELECT 1 FROM inputs WHERE hero=g.hero)
        AND (s.slot IS NULL OR (length(v.records)=?2 AND (s.slot=0)=(s.host=g.hero)))`);
    const homes = db.query<{ home: Uint8Array | null }, [string]>("SELECT home FROM seats WHERE hero=?");
    let probe: Console | undefined;
    for (const { hero, slot } of candidates.all(version, Party.recordBytes)) {
      try {
        probe ??= new Console(program, { bootTime: 0 });
        probe.restore(readSnapshot(db, hero));
        if (slot) {
          const home = homes.get(hero)?.home;
          if (!home) continue;
          probe.restore(Bun.zstdDecompressSync(home));
        }
      } catch {
        // Leave the old version in place to reset the entire Visit below.
        continue;
      }
      // Held input seeds replay only. Start the new journal with released
      // controls so it never needs to interpret fields from the old build.
      db.query("UPDATE games SET version=?,held=? WHERE hero=?").run(version, released, hero);
    }

    const games = db
      .query<{ hero: string; host: string | null }, [string]>(`
      SELECT g.hero,s.host FROM games g LEFT JOIN seats s ON s.hero=g.hero
      WHERE g.version<>?1 OR s.host IN (
        SELECT host FROM seats JOIN games USING(hero) WHERE version<>?1
      )`)
      .all(version);
    const dissolve = db.query("DELETE FROM visits WHERE host=?");
    const discard = db.query("DELETE FROM games WHERE hero=?");
    for (const { hero, host } of games) {
      if (host) dissolve.run(host);
      db.query("DELETE FROM receipts WHERE hero=? AND portable=0").run(hero);
      discard.run(hero);
    }
    return games.length;
  })();
  if (count)
    console.info(`Incompatible checkpoint or replay. Reset ${count} Heroes to their last save or creation.`);
}

type Change = { frame: number; pressed: string };

/** Advance the title's first choice. Stop before any input can edit the Hero. */
export async function boot(game: Console, pause: () => Promise<void>) {
  let menu = false;
  for (let i = 0; i < 2400; i++) {
    await pause();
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
  readonly receipts: Receipts;
  frame = 0;
  #profile = "";
  readonly phase: number;
  title: TitleId | null;
  #pressed = released;
  #save: Uint8Array | null;

  private constructor(
    readonly db: Database,
    readonly console: Console,
    readonly hero: string,
    save: Uint8Array | null,
  ) {
    // Heroes started together would otherwise all compress their snapshots
    // and export their Quick Saves during the same tick. The ID is stable
    // across reconnects and independent of the game's random state.
    this.receipts = new Receipts(db, hero);
    this.phase = Number.parseInt(hero.slice(0, 6), 16) || 0;
    this.#save = save;
    this.title = (save && readCollection(save)?.titles[0]) ?? null;
  }

  get profile() {
    const member =
      this.db
        .query<HeroCollection["hero"], [string]>("SELECT name, level, vocation FROM profiles WHERE hero=?")
        .get(this.hero) ??
      (this.#save && summarize(this.#save));
    if (!member?.name) return undefined;
    const { name, level, vocation } = member;
    return { name, level, vocation };
  }

  get player() {
    const profile = this.profile;
    return profile && { id: this.hero, name: profile.name };
  }

  // A card shows the current Hero alongside progress from the last
  // committed save. Never expose a save location or a third party's name.
  card(own: boolean) {
    const hero = this.profile;
    if (!hero) return;
    const collection = this.#save && readCollection(this.#save);
    if (!own && collection) {
      const maps = {
        held: collection.maps.length,
        cleared: collection.maps.filter((m) => m.state === "cleared").length,
      };
      return { hero, collection: { ...collection, maps } };
    }
    return { hero, collection };
  }

  get hasLog() {
    return !!this.#save && hasAdventureLog(this.#save);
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
    if (db.query("SELECT 1 FROM seats WHERE hero=?").get(hero))
      throw new Error("Resume this Hero with its Visit");
    const record = db.query<GameRecord, [string]>("SELECT * FROM games WHERE hero=?").get(hero);
    if (record && record.version !== program.version) throw new Error("Incompatible game checkpoint");
    const pending =
      !record && !save
        ? db
            .query<{ request: string; language: Language }, [string]>(
              "SELECT request,language FROM creations WHERE hero=? AND request IS NOT NULL",
            )
            .get(hero)
        : null;
    const game = new Console(program, {
      language: pending?.language ?? language,
      bootTime: Math.floor(Date.now() / 1000),
      ...(save && { save }),
    });
    const session = new Game(db, game, hero, save);
    if (!record) {
      await boot(game, slices(active));
      let restoredName: string | undefined;
      if (pending) {
        try {
          const action: unknown = JSON.parse(pending.request);
          if (!validCreation(action, true)) throw Error("Invalid stored choices");
          const replayed = await finishCreation(game, action, active);
          if (!replayed || replayed === "name") throw Error("Scene rejected stored choices");
          game.restore(replayed.state);
          restoredName = replayed.name;
        } catch {
          if (active()) console.error("Could not replay stored creation. Returning Hero to creation.", hero);
        }
        if (!active()) throw new Error("cancelled");
      }
      db.transaction(() => {
        db.query("INSERT INTO games VALUES (?,?,0,0,?)").run(hero, program.version, session.#pressed);
        session.#snapshot(game.state());
        if (restoredName) session.#createdProfile(restoredName);
        else if (pending) db.query("DELETE FROM creations WHERE hero=?").run(hero);
        // A carried-over book predates our list of exchanges. Remember
        // its guests before the player can dismiss one at the desk.
        const slot = save && resumeSlot(save);
        if (!save || slot === null) return;
        const remember = db.query("INSERT OR IGNORE INTO canvassed VALUES (?,?)");
        for (let i = 0; i < 30; i++) {
          const at = slot + 0x3f48 + i * 232;
          if ((save[at + 16] ?? 0) & 3) remember.run(hero, save.subarray(at + 20, at + 26));
        }
      })();
      return session;
    }
    game.restore(readSnapshot(db, hero));
    const replay = session.replay(record);
    for (let i = 0; i < replay.length; i++) {
      game.frame(replay.next());
      if (session.frame % 32 === 0) await pause();
    }
    return session;
  }

  /** Party.restore already put the group at a common checkpoint. */
  static linked(db: Database, player: Console, hero: string, save: Uint8Array | null) {
    return new Game(db, player, hero, save);
  }

  replay(record: GameRecord) {
    this.frame = record.checkpoint;
    this.#pressed = record.held;
    const changes = this.db
      .query<Change, [string]>("SELECT frame,pressed FROM inputs WHERE hero=? ORDER BY frame")
      .all(this.hero);
    let next = 0;
    let input: Input = JSON.parse(this.#pressed);
    return {
      length: record.frame - record.checkpoint,
      next: () => {
        this.frame++;
        const change = changes[next];
        if (change && change.frame === this.frame) {
          this.#pressed = change.pressed;
          input = JSON.parse(this.#pressed);
          next++;
        }
        return input;
      },
    };
  }

  #snapshot(state: Uint8Array) {
    writeSnapshot(this.db, this.hero, state);
    this.db.query("DELETE FROM inputs WHERE hero=?").run(this.hero);
  }

  checkpoint(state = this.console.state(), host: string | null = null) {
    const write = () => {
      const result = this.db
        .query(`UPDATE games SET checkpoint=frame,held=? WHERE ${ownership}`)
        .run(this.#pressed, this.hero, this.frame, host);
      if (!result.changes) throw new Error("stale checkpoint");
      this.#snapshot(state);
    };
    if (this.db.inTransaction) write();
    else this.db.transaction(write)();
  }

  /** The field behind an open menu, as the first message of a new connection. */
  background() {
    return this.db
      .query<{ picture: Uint8Array }, [string]>("SELECT picture FROM backgrounds WHERE hero=?")
      .get(this.hero)?.picture;
  }

  get skippable() {
    const stage = opening(this.console);
    // Only the two scenes around the opening battle must precede the first church save.
    if ((stage === "before" || stage === "after") && this.hasLog) return undefined;
    return stage;
  }

  get creationRevision() {
    if (!creating(this.console)) return undefined;
    // Stable across reconnects only because creation happens once per Hero.
    // Later actions need a revision that changes with the state chosen from.
    return createHash("sha256")
      .update(this.hero)
      .update(this.console.models.program.checkpointVersion)
      .digest("hex")
      .slice(0, 36);
  }

  #createdProfile(name: string) {
    this.db
      .query("INSERT OR REPLACE INTO profiles VALUES (?,?,?,?,?)")
      .run(this.hero, name, 1, 6, Date.now());
  }

  async createHero(action: CreateHero, active: () => boolean): Promise<ActionReply> {
    const reply = { type: "actionReply", id: action.id } as const;
    const receipt = () =>
      this.db.query<{ id: string }, [string]>("SELECT id FROM creations WHERE hero=?").get(this.hero);
    const previous = receipt();
    if (previous?.id === action.id) return reply;
    if (!validCreation(action)) return { ...reply, reason: "invalid" };
    if (previous || !active() || this.creationRevision !== action.revision)
      return { ...reply, reason: "stale" };
    const frame = this.frame;
    const result = await finishCreation(this.console, action, active).catch(() => undefined);
    if (!active() || frame !== this.frame || receipt())
      return receipt()?.id === action.id ? reply : { ...reply, reason: "stale" };
    if (result === "name") return { ...reply, reason: "name" };
    if (!result) {
      console.error("Could not complete the creation scene", this.hero);
      return { ...reply, reason: "failed" };
    }
    this.#commitScene(result.state, () => {
      const language = this.console.view.getUint32(this.console.game.gInput.value + 28, true);
      this.db
        .query("INSERT INTO creations VALUES (?,?,?,?,?)")
        .run(this.hero, action.id, JSON.stringify(action), language, result.name);
      this.#createdProfile(result.name);
    });
    return reply;
  }

  async skip(stage: Opening, active: () => boolean) {
    if (this.skippable !== stage) return false;
    const frame = this.frame;
    const next = await finishOpening(this.console, stage, active);
    if (!next || !active() || frame !== this.frame) return false;
    // The entire jump is one committed action. A crash before this write
    // resumes the last visible frame, one afterwards resumes at the boundary.
    this.#commitScene(next.state());
    return true;
  }

  #commitScene(state: Uint8Array, record?: () => void) {
    const frame = this.frame;
    this.db.transaction(() => {
      const row = this.db
        .query(`UPDATE games SET frame=frame+1, checkpoint=frame+1, held=? WHERE ${ownership}`)
        .run(released, this.hero, frame, null);
      if (!row.changes) throw new Error("stale scene");
      this.#snapshot(state);
      record?.();
    })();
    this.console.restore(state);
    this.frame++;
    this.#pressed = released;
  }

  advance(input: Input, guests?: Iterable<Guest>) {
    let added: Uint8Array | undefined;
    if (guests && this.console.guestbook) {
      // Dismissing a guest at Erinn's desk must stick, even across a
      // restart. A second encounter mustn't earn another credit either.
      const seen = this.db.query("SELECT 1 FROM canvassed WHERE hero=? AND player=?");
      for (const guest of guests) {
        const id = guest.player.playerId;
        if (seen.get(this.hero, id)) continue;
        if (this.console.canvass(guest)) {
          added = id;
          break;
        }
      }
    }
    // Record the server calendar alongside held keys. A replay across Friday's
    // rollover must see the stock that was on offer when Sellma opened.
    input = { ...input, week: shopWeek() };
    const before = this.beforeFrame();
    this.console.frame(input);
    return this.db.transaction(() => {
      const firsts = this.record(input, before) ?? this.#autosave();
      if (added) this.db.query("INSERT INTO canvassed VALUES (?,?)").run(this.hero, added);
      // Guest cards come from other games and cannot be replayed from keys.
      // Take the first periodic snapshot 15–55 seconds into play, away
      // from boot and the first minute's export. Keep the 3600-tick period.
      if (added || this.frame % 3600 === 900 + (this.phase % 2400)) this.checkpoint();
      return firsts;
    })();
  }

  // Only solo play comes through advance(). Retry once a second when due,
  // even if the player closed the tab or spent the last minute in a battle.
  #autosave() {
    if (this.frame < 60 || this.frame % 60 !== this.phase % 60) return;
    if (this.#save) {
      const last = this.db
        .query<{ frame: number }, [string]>("SELECT frame FROM portable WHERE hero=?")
        .get(this.hero);
      if (last?.frame !== -1 && this.frame - (last?.frame ?? 0) < 3600) return;
    }
    let save: Uint8Array | undefined;
    try {
      save = this.console.portable(this.#save);
    } catch {
      // A trap in the spare game must not keep the real one from
      // committing this frame. Database errors still abort the frame.
      console.warn("Quick Save export failed. Keeping the last download.");
      return;
    }
    if (save) return this.#store(save, true);
  }

  #store(save: Uint8Array, automatic: boolean) {
    // Recurring exports must not evict the last backup from a manual save.
    this.db
      .query(
        "UPDATE heroes SET backup=CASE WHEN ? THEN coalesce(backup,save) ELSE save END,save=?,updated=? WHERE id=?",
      )
      .run(Number(automatic), save, Date.now(), this.hero);
    this.db.query("INSERT OR REPLACE INTO portable VALUES (?,?)").run(this.hero, this.frame);
    if (!this.#save) this.db.query("UPDATE creations SET request=NULL WHERE hero=?").run(this.hero);
    this.receipts.saved();
    this.#save = save.slice();
    const { title, firsts } = recordProgress(this.db, this.hero, save);
    this.title = title;
    return firsts;
  }

  beforeFrame() {
    // The menu task starts before it paints. Its overlay can stay loaded
    // indefinitely after returning to the field, especially in grottoes.
    const menu = !!this.console.game.field_root();
    const ready = this.console.game.party_field_ready();
    const writes = this.console.saveWrites;
    return { menu, ready, writes, page: this.#innPage() };
  }

  // Erinn opens the guestbook in the field overlay. Unlike the X menu,
  // it fades in background layer 3 over the inn without loading new code.
  #innPage() {
    const { view } = this.console;
    const place = view.getUint16(0x020fb3f0, true);
    return place >= 50101 && place <= 50523 && !!(view.getUint16(0x04000000, true) & 0x800);
  }

  record(
    input: Input,
    { menu, ready, writes, page }: ReturnType<Game["beforeFrame"]>,
    host: string | null = null,
  ) {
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

    const result = this.db
      .query(`UPDATE games SET frame=? WHERE ${ownership}`)
      .run(this.frame, this.hero, this.frame - 1, host);
    if (!result.changes) throw new Error("stale game");
    if (pressed !== this.#pressed)
      this.db.query("INSERT INTO inputs VALUES (?,?,?)").run(this.hero, this.frame, pressed);
    const next = this.console.memory[0x01ffd364];
    const openedBook =
      next === 3 && !page && this.#innPage() && this.console.view.getUint32(0x04000050, true) === 0x10000158;
    const openedMenu = !menu && this.console.game.field_root() !== 0;
    // Some original submenus replace the task and both screens.
    const returned = !ready && this.console.game.party_field_ready();
    if ((openedMenu && !this.console.fieldMenu) || openedBook) {
      const { program } = this.console.models;
      const encoder = new Encoder(program.art, () => {
        program.missingArt++;
      });
      this.db
        .query("INSERT OR REPLACE INTO backgrounds VALUES (?,?)")
        .run(this.hero, encoder.encode(shownBy(this.console, 0), [], 0));
    } else if (returned || (next === 3 && page && !this.#innPage())) {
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
    const receipt = input.commit?.();
    // An absent Visit guest has no socket callback. Its cancelled action
    // still gets a receipt in the same transaction as the close.
    if (!input.commit)
      for (const { id, reason } of this.console.menuResults)
        this.receipts.write({ type: "actionReply", id, ...(reason && { reason }), state: null });
    this.#pressed = pressed;
    if (newSave) return this.#store(save, false);
    // Mark the next portable export due in the same transaction, even
    // when a Visit or a menu delays the save until after a restart.
    if (
      receipt ||
      this.console.menuResults.length ||
      (input.pick && this.console.answer?.id === input.pick.action.id)
    )
      this.db.query("INSERT OR REPLACE INTO portable VALUES (?,-1)").run(this.hero);
  }
}
