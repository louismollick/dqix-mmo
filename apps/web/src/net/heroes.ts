/**
 * The account's Heroes on our server (protocol: packages/protocol/src/heroes.ts):
 * the list, a new or imported Hero, opening one to play here, and its saves.
 */
import { HEROES_PATH, type HeroRow, heroPath, LEASE_HEADER } from "@dqix-mmo/protocol/heroes";
import { resumeSlot } from "@dqix-mmo/protocol/save";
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

/** A new Hero: a new game, or this save imported. */
export const createHero = async (token: Token, save?: Uint8Array<ArrayBuffer>): Promise<HeroRow> =>
  (
    await call(token, HEROES_PATH, { method: "POST", ...(save && { body: save }) })
  ).json() as Promise<HeroRow>;

export const deleteHero = (token: Token, id: string) => call(token, heroPath(id), { method: "DELETE" });

/** Its save as stored (null: none yet). */
export const downloadSave = async (token: Token, id: string) =>
  bytes(await call(token, heroPath(id, "/save")));

/** Plays a Hero here: its save (null: a new game) and a saver that keeps storing it. */
export async function openHero(
  token: Token,
  id: string,
): Promise<{ save: Uint8Array<ArrayBuffer> | null; saver: HeroSaver }> {
  const r = await call(token, heroPath(id, "/open"), { method: "POST" });
  return { save: await bytes(r), saver: new HeroSaver(token, id, r.headers.get(LEASE_HEADER) ?? "") };
}

const RETRY_MS = [1000, 3000, 10_000, 30_000];

/**
 * Stores a Hero's save on the server as the game writes it: one upload at a
 * time, the newest snapshot only (a newer one replaces a waiting one), retried
 * with growing waits. Saves the title can't resume (a new game before its first
 * save) aren't sent. Once another device opens the Hero, writes are refused
 * ("taken") and it stops for good.
 */
export class HeroSaver {
  /** Another device opened this Hero since: nothing more is stored from here. */
  taken = false;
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
    private readonly lease: string,
  ) {}

  push(save: Uint8Array<ArrayBuffer>): void {
    if (this.taken || resumeSlot(save) === null) return;
    this.waiting = { save, n: ++this.pushed };
    void this.run();
  }

  /** Resolves once `save` (or a newer one) is stored; at once if it's not a save the saver takes. */
  flush(save: Uint8Array<ArrayBuffer>): Promise<void> {
    if (this.taken) return Promise.reject(new Error("this Hero is being played on another device"));
    if (resumeSlot(save) === null) return Promise.resolve();
    this.push(save);
    const n = this.pushed;
    return new Promise((done, fail) => this.flushed.push({ n, done, fail }));
  }

  /** Resolves once every snapshot pushed so far is stored (before leaving the page). */
  settled(): Promise<void> {
    if (this.taken) return Promise.reject(new Error("this Hero is being played on another device"));
    if (!this.waiting) return Promise.resolve();
    const n = this.pushed;
    return new Promise((done, fail) => this.flushed.push({ n, done, fail }));
  }

  private async run(): Promise<void> {
    if (this.busy) return;
    this.busy = true;
    let tries = 0;
    while (this.waiting && !this.taken) {
      const { save, n } = this.waiting;
      try {
        const r = await fetch(apiUrl(heroPath(this.id, "/save"), await this.token()), {
          method: "PUT",
          body: save,
          headers: { [LEASE_HEADER]: this.lease },
        });
        if (r.status === 409) this.taken = true;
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
    if (!this.taken) return;
    for (const f of this.flushed.splice(0)) f.fail(new Error("this Hero is being played on another device"));
    this.onChange();
  }

  private setFailing(failing: boolean): void {
    if (failing === this.failing) return;
    this.failing = failing;
    this.onChange();
  }
}
