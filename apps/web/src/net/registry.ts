import { REGISTRY_PATH, type RegistryEntry, type RegistryQuery } from "@dqix-mmo/protocol/registry";
import type { Token } from "./heroes";
import { apiUrl } from "./url";

/** The treasure-map registry's maps matching these filters, rarest and highest first. */
export async function fetchRegistry(token: Token, q: RegistryQuery): Promise<RegistryEntry[]> {
  const url = apiUrl(REGISTRY_PATH, await token());
  for (const [k, v] of Object.entries(q)) if (v !== undefined && v !== "") url.searchParams.set(k, String(v));
  const r = await fetch(url);
  if (!r.ok) throw new Error((await r.text()) || `${r.status}`);
  return r.json() as Promise<RegistryEntry[]>;
}
