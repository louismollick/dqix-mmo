import type { HeroRow } from "@dqix-mmo/protocol/heroes";
import { verifyTicket } from "@dqix-mmo/protocol/shadow";
import { expect, test } from "vitest";
import { SECRET, useWorker } from "./test-worker";

// As deployed: the Worker names the shadow slot that runs its engine (SHADOW_SLOT, deploy.yml).
const w = useWorker("s2");

test("a server with a shadow slot sends its pages to that slot, with tickets only that slot takes", async () => {
  const api = w.api(`slot-${crypto.randomUUID()}`);
  const hero = (await (await api("api/heroes", { method: "POST" })).json()) as HeroRow;
  const { url, ticket } = await w.openHero(api, hero.id);
  expect(url).toBe(`${w.shadowUrl}/s2`);
  expect((await verifyTicket(SECRET, ticket))?.slot).toBe("s2");
});
