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

test("a temporary error with a valid Hero list retries and keeps the successful build", async () => {
  let probes = 0;
  const result = await new Promise<[string, string | null]>((resolve) => {
    reconnect(
      "a",
      () => 0,
      (status, build) => resolve([status, build]),
      new Page(),
      async () =>
        ++probes === 1
          ? Response.json([], { status: 503 })
          : Response.json([{ id: "a" }], { headers: { "X-Client-Build": "updated" } }),
    );
  });
  expect(result).toEqual(["ready", "updated"]);
});

test("startup retries temporary errors and accepts an account without any Heroes", async () => {
  let probes = 0;
  const results: string[] = [];
  const stop = reconnect(
    null,
    () => 0,
    (result) => results.push(result),
    new Page(),
    async () => {
      probes++;
      if (probes === 1) return new Response(null, { status: 503 });
      if (probes === 2) throw new Error("offline");
      return Response.json([]);
    },
  );
  await Bun.sleep(35);
  stop();
  expect(probes).toBe(3);
  expect(results).toEqual(["ready"]);
});

test("startup without AbortSignal.any still probes, and leaving cancels the request", async () => {
  const descriptor = Object.getOwnPropertyDescriptor(AbortSignal, "any");
  Object.defineProperty(AbortSignal, "any", { configurable: true, value: undefined });
  const results: string[] = [];
  let pending: AbortSignal | undefined;
  const stop = reconnect(
    null,
    () => 0,
    (result) => results.push(result),
    new Page(),
    (signal) =>
      new Promise<Response>((resolve) => {
        pending = signal;
        signal.addEventListener("abort", () => resolve(new Response(null, { status: 401 })));
      }),
  );
  try {
    await Bun.sleep(20);
    expect(pending?.aborted).toBe(false);
  } finally {
    stop();
    if (descriptor) Object.defineProperty(AbortSignal, "any", descriptor);
    else Reflect.deleteProperty(AbortSignal, "any");
  }
  await Bun.sleep(5);
  expect(pending?.aborted).toBe(true);
  expect(results).toEqual([]);
});
