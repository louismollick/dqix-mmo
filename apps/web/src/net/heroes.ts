/**
 * The account's Heroes on our server (protocol: packages/protocol/src/heroes.ts):
 * the list, a new Hero, opening one to play here, its save and its portrait.
 */

import { DQVC_WEEK_HEADER, dqvcWeek } from "@dqix-mmo/protocol/dqvc";
import { HEROES_PATH, type HeroRow, heroPath, LEASE_HEADER } from "@dqix-mmo/protocol/heroes";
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
 * Plays a Hero here: its save (null: a new game), the lease this page now
 * holds it with, where the server's copy of the game is and this session's
 * ticket (docs/adr/0006-server-shadow.md: that copy stores the saves,
 * net/shadow.ts), and DQVC's week by the server's calendar (protocol dqvc.ts).
 */
export async function openHero(
  token: Token,
  id: string,
): Promise<{
  save: Uint8Array<ArrayBuffer> | null;
  hero: { id: string; lease: string };
  shadow: { url: string; ticket: string };
  dqvcWeek: number;
}> {
  const r = await call(token, heroPath(id, "/open"), { method: "POST" });
  const save = await bytes(r);
  const url = r.headers.get(SHADOW_URL_HEADER);
  const ticket = r.headers.get(SHADOW_TICKET_HEADER);
  if (!url || !ticket)
    throw new Error("The server didn't say where its copy of the game is: reload the page.");
  return {
    save,
    hero: { id, lease: r.headers.get(LEASE_HEADER) ?? "" },
    shadow: { url, ticket },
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
