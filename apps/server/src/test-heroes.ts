import type { HeroRow } from "@dqix-mmo/protocol/heroes";

/** An account's request (each test file's `as(name)`). */
type Api = (path: string, init?: RequestInit) => Promise<Response>;

/**
 * For the tests, on a server without a shadow: a new Hero whose page then
 * stored this save, as a game played here would (Heroes always start as a
 * new game). Returns its row as listed after the save.
 */
export async function heroWithSave(api: Api, save: Uint8Array<ArrayBuffer>): Promise<HeroRow> {
  const { id } = (await (await api("api/heroes", { method: "POST" })).json()) as HeroRow;
  const lease = (await api(`api/heroes/${id}/open`, { method: "POST" })).headers.get("X-Lease") ?? "";
  const put = await api(`api/heroes/${id}/save`, {
    method: "PUT",
    body: save,
    headers: { "X-Lease": lease },
  });
  if (put.status !== 204) throw new Error(`storing the save: ${put.status} ${await put.text()}`);
  const rows = (await (await api("api/heroes")).json()) as HeroRow[];
  const row = rows.find((h) => h.id === id);
  if (!row) throw new Error("the Hero isn't listed");
  return row;
}
