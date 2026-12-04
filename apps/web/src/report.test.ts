import { expect, test, vi } from "vitest";

// What PostHog was asked to do, in order. Its chunk loads when the test says so.
const calls: string[] = [];
let load = () => {};
const loaded = new Promise<void>((resolve) => {
  load = resolve;
});
vi.mock("posthog-js/no-external", async () => {
  // (not forever: a report.ts that imports PostHog up front fails below instead of hanging)
  await Promise.race([loaded, new Promise((r) => setTimeout(r, 2000))]);
  const record = (name: string) => (arg?: unknown) => {
    calls.push(
      arg instanceof Error ? `${name} ${arg.message}` : arg === undefined ? name : `${name} ${String(arg)}`,
    );
  };
  return {
    default: {
      init: record("init"),
      register: () => calls.push("register"),
      identify: record("identify"),
      reset: record("reset"),
      captureException: record("captureException"),
      capture: record("capture"),
    },
  };
});
const listeners = new Map<string, (e: unknown) => void>();
vi.stubGlobal("addEventListener", (type: string, f: (e: unknown) => void) => listeners.set(type, f));
vi.stubGlobal("location", { origin: "https://example.com" });
vi.stubEnv("VITE_POSTHOG_KEY", "phc_test");
const { forget, identify, report, sendFeedback, startReports } = await import("./report");

test("calls made before PostHog loads reach it once it has, in order", async () => {
  startReports();
  expect([...listeners.keys()]).toEqual(["error", "unhandledrejection", "pagehide"]);
  report("engine", new Error("early"));
  identify("user_1");
  listeners.get("error")?.({ error: new Error("uncaught one") });
  sendFeedback("hi");
  forget();
  expect(calls).toEqual([]);

  load();
  await vi.waitFor(() => expect(calls).toHaveLength(7));
  report("engine", new Error("late"));
  report("engine", new Error("late")); // (once per page)
  listeners.get("pagehide")?.({});
  report("engine", new Error("leaving"));
  await vi.waitFor(() => expect(calls).toHaveLength(8));
  expect(calls).toEqual([
    "init phc_test",
    "register",
    "captureException early",
    "identify user_1",
    "captureException uncaught one",
    "capture feedback",
    "reset",
    "captureException late",
  ]);
});
