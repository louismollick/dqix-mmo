import { collectionPath, type HeroCollection } from "@dqix-mmo/protocol/heroes";
import type { Token } from "./heroes";
import { apiUrl } from "./url";

/**
 * A Hero's collection page from our server: one of ours (`player` "me"), or
 * anyone's by the PlayerId and Hero id on their Hero card. Null when the
 * Hero is gone or has no save yet.
 */
export async function fetchCollection(
  token: Token,
  player: string,
  id: string,
): Promise<HeroCollection | null> {
  const r = await fetch(apiUrl(collectionPath(player, id), await token()));
  if (r.status === 404) return null;
  if (!r.ok) throw new Error((await r.text()) || `${r.status}`);
  return r.json() as Promise<HeroCollection>;
}
