import { expect, test } from "bun:test";
import { reconnect } from "./reconnect.ts";

class Page extends EventTarget {
  hidden = false;
  hide(value: boolean) {
    this.hidden = value;
    this.dispatchEvent(new Event("visibilitychange"));
  }
}

test("a failed upgrade waits for a visible page and checks the signed-in Hero", async () => {
  const page = new Page();
  page.hidden = true;
  let requests = 0;
  const results: string[] = [];
  const stop = reconnect(
    "a",
    () => 0,
    (value) => results.push(value),
    page,
    async () => {
      requests++;
      if (requests === 1) {
        page.hide(true);
        return Response.json([{ id: "a" }]);
      }
      if (requests === 2) throw new Error("offline");
      return new Response(null, { status: 401 });
    },
  );
  await Bun.sleep(10);
  expect(requests).toBe(0);
  page.hide(false);
  await Bun.sleep(10);
  expect(requests).toBe(1);
  expect(results).toEqual([]);
  page.hide(false);
  await Bun.sleep(30);
  page.hide(true);
  page.hide(false);
  await Bun.sleep(10);
  expect(requests).toBe(3);
  expect(results).toEqual(["signin"]);
  stop();
});

test("reconnect only to a Hero still on this account, and never after leaving", async () => {
  for (const id of ["a", "b", "cancel"]) {
    const results: string[] = [];
    const stop = reconnect(
      "a",
      () => 0,
      (value) => results.push(value),
      new Page(),
      async () => {
        if (id === "cancel") stop();
        return Response.json([{ id }]);
      },
    );
    await Bun.sleep(10);
    expect(results).toEqual(id === "a" ? ["ready"] : id === "b" ? ["missing"] : []);
    stop();
  }
});
