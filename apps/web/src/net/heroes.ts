/**
 * The account's Heroes on our server (protocol: packages/protocol/src/heroes.ts):
 * the list, a new Hero, opening one to play here, and its saves.
 */

import { DQVC_WEEK_HEADER, dqvcWeek } from "@dqix-mmo/protocol/dqvc";
import { HEROES_PATH, type HeroRow, heroPath, LEASE_HEADER } from "@dqix-mmo/protocol/heroes";
import { storable } from "@dqix-mmo/protocol/save";
import { SHADOW_TICKET_HEADER, SHADOW_URL_HEADER } from "@dqix-mmo/protocol/shadow";
import { apiUrl } from "./url";

export type Token = () => Promise<string | null>;

async function call(token: Token, path: string, init?: RequestInit): Promise<Response> {
  const r = await fetch(apiUrl(path, await token()), init);
  if (!r.ok) throw new Error((await r.text()) || `${r.status}`);
  return r;
}

const bytes = async (r: Response) => (r.status === 204 ? null : new Uint8Array(await r.arrayBuffer()));

export const listHeroes = async (token: Token): Promise<HeroRow[]> =>
  (await call(token, HEROES_PATH)).json() as Promise<HeroRow[]>;

/** A new Hero: a new game. */
export const createHero = async (token: Token): Promise<HeroRow> =>
  (await call(token, HEROES_PATH, { method: "POST" })).json() as Promise<HeroRow>;

export const deleteHero = (token: Token, id: string) => call(token, heroPath(id), { method: "DELETE" });

/** Its save as stored (null: none yet). */
export const downloadSave = async (token: Token, id: string) =>
  bytes(await call(token, heroPath(id, "/save")));

/**
 * Plays a Hero here: its save (null: a new game), a saver that keeps storing
 * it, and, when the server has a shadow (docs/adr/0006-server-shadow.md),
 * where it is and this session's ticket (a solo game's saves then come from
 * the shadow: net/shadow.ts).
 */
export async function openHero(
  token: Token,
  id: string,
): Promise<{
  save: Uint8Array<ArrayBuffer> | null;
  saver: HeroSaver;
  shadow: { url: string; ticket: string } | null;
  /** DQVC's week by the server's calendar (protocol dqvc.ts). */
  dqvcWeek: number;
}> {
  const r = await call(token, heroPath(id, "/open"), { method: "POST" });
  const save = await bytes(r);
  const url = r.headers.get(SHADOW_URL_HEADER);
  const ticket = r.headers.get(SHADOW_TICKET_HEADER);
  return {
    save,
    saver: new HeroSaver(token, id, r.headers.get(LEASE_HEADER) ?? "", save),
    shadow: url && ticket ? { url, ticket } : null,
    // (an older server without it: the same calendar, by this page's clock)
    dqvcWeek: Number(r.headers.get(DQVC_WEEK_HEADER) ?? dqvcWeek()),
  };
}

/** The Hero as last seen playing (a JPEG, protocol PORTRAIT): their picture on the Hero list. False if it didn't get there. */
export const uploadPortrait = (token: Token, id: string, lease: string, jpeg: Blob) =>
  call(token, heroPath(id, "/portrait"), {
    method: "PUT",
    body: jpeg,
    headers: { [LEASE_HEADER]: lease },
  }).then(
    () => true,
    () => false,
  );

/** What GameView needs from where its saves go: HeroSaver (the page stores them), or ShadowSaver (net/shadow.ts). */
export interface Saver {
  readonly id: string;
  /** The lease this page opened the Hero with (protocol heroes.ts): what its writes carry. */
  readonly lease: string;
  /** Why nothing more is saved from here, or null. */
  readonly stopped: string | null;
  /** Saving is failing for now (it keeps trying). */
  readonly failing: boolean;
  onChange: () => void;
  /** The game wrote this save: true when it's one that gets stored (protocol save.ts storable). */
  push(save: Uint8Array<ArrayBuffer>): boolean;
  /** Resolves once every save pushed so far is stored. */
  settled(): Promise<void>;
}

const RETRY_MS = [1000, 3000, 10_000, 30_000];
/** Answers that won't change by retrying. */
const REFUSED: Record<number, string> = {
  409: "This Hero is being played on another device. Nothing more is saved here.",
  404: "This Hero was deleted. Nothing more is saved here.",
  400: "The server refused this save. Nothing more is saved here.",
  403: "This Hero's saves come from the server's copy of the game, which this page isn't connected to. Nothing more is saved here.",
};

/**
 * Stores a Hero's save on the server as the game writes it: one upload at a
 * time, the newest snapshot only (a newer one replaces a waiting one), retried
 * with growing waits. Not sent: saves the title can't resume (a new game
 * before its first save), a save the game is still writing (a slot not
 * sealed yet), and the copy the title makes when it loads a quick save
 * ("Creating backup": slot 0 as before, the quick save gone), which would
 * replace the newer quick save on the server; the auto-save writes a new one
 * moments later. Once the server refuses one for good (another device
 * opened the Hero since, it was deleted, or the save is refused), it stops
 * and says why (`stopped`).
 */
export class HeroSaver implements Saver {
  /** Why nothing more is stored from here (another device opened the Hero since...), or null. */
  stopped: string | null = null;
  /** The last upload failed (it keeps retrying). */
  failing = false;
  onChange: () => void = () => {};
  /** The newest snapshot not stored yet, and its number (snapshots count up from 1). */
  private waiting: { save: Uint8Array<ArrayBuffer>; n: number } | null = null;
  private pushed = 0;
  private busy = false;
  /** flush() calls waiting for snapshot n to be stored. */
  private flushed: { n: number; done: () => void; fail: (e: Error) => void }[] = [];

  constructor(
    private readonly token: Token,
    readonly id: string,
    /** The lease this page opened the Hero with (a Visit passes it on: where its save goes if this PC is gone). */
    readonly lease: string,
    /** The newest save the server has or will have: the one opened, then each one pushed. */
    private latest: Uint8Array | null,
  ) {}

  /** Stores `save` (soon); false when it isn't one it stores (see the top). */
  push(save: Uint8Array<ArrayBuffer>): boolean {
    if (this.stopped || !storable(save, this.latest)) return false;
    this.latest = save;
    this.waiting = { save, n: ++this.pushed };
    void this.run();
    return true;
  }

  /** Resolves once `save` (or a newer one) is stored; rejects if it's not one the saver stores. */
  flush(save: Uint8Array<ArrayBuffer>): Promise<void> {
    if (this.stopped) return Promise.reject(new Error(this.stopped));
    const was = this.pushed;
    this.push(save);
    if (this.pushed === was) return Promise.reject(new Error("the game's save isn't one that can be stored"));
    const n = this.pushed;
    return new Promise((done, fail) => this.flushed.push({ n, done, fail }));
  }

  /** Resolves once every snapshot pushed so far is stored (before leaving the page). */
  settled(): Promise<void> {
    if (this.stopped) return Promise.reject(new Error(this.stopped));
    if (!this.waiting) return Promise.resolve();
    const n = this.pushed;
    return new Promise((done, fail) => this.flushed.push({ n, done, fail }));
  }

  private async run(): Promise<void> {
    if (this.busy) return;
    this.busy = true;
    let tries = 0;
    while (this.waiting && !this.stopped) {
      const { save, n } = this.waiting;
      try {
        const r = await fetch(apiUrl(heroPath(this.id, "/save"), await this.token()), {
          method: "PUT",
          body: save,
          headers: { [LEASE_HEADER]: this.lease },
        });
        if (r.status in REFUSED) this.stopped = REFUSED[r.status] ?? null;
        else if (!r.ok) throw new Error(`${r.status}`);
        else {
          if (this.waiting?.n === n) this.waiting = null;
          tries = 0;
          for (const f of this.flushed) if (f.n <= n) f.done();
          this.flushed = this.flushed.filter((f) => f.n > n);
        }
        this.setFailing(false);
      } catch {
        this.setFailing(true);
        await new Promise((r) => setTimeout(r, RETRY_MS[Math.min(tries++, RETRY_MS.length - 1)]));
      }
    }
    this.busy = false;
    const why = this.stopped;
    if (!why) return;
    for (const f of this.flushed.splice(0)) f.fail(new Error(why));
    this.onChange();
  }

  private setFailing(failing: boolean): void {
    if (failing === this.failing) return;
    this.failing = failing;
    this.onChange();
  }
}
