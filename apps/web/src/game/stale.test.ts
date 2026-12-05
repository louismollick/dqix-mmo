import { expect, test, vi } from "vitest";

const stored = new Map<string, string>();
vi.stubGlobal("sessionStorage", {
  getItem: (k: string) => stored.get(k) ?? null,
  setItem: (k: string, v: string) => stored.set(k, v),
  removeItem: (k: string) => stored.delete(k),
});
const reload = vi.fn();
vi.stubGlobal("location", { reload });
const { newSiteLoaded, reloadForNewSite } = await import("./stale");

test("a build file that won't load reloads the tab once, then lets the error show", () => {
  expect(reloadForNewSite()).toBe(true);
  expect(reload).toHaveBeenCalledTimes(1);
  expect(reloadForNewSite()).toBe(false); // (the new site's own file fails too: a real error)
  expect(reload).toHaveBeenCalledTimes(1);
  newSiteLoaded(); // a game was made: the next deploy may reload it again
  expect(reloadForNewSite()).toBe(true);
  expect(reload).toHaveBeenCalledTimes(2);
});
