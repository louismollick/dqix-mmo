/**
 * Error reports and feedback, to PostHog: only when the site is built with
 * VITE_POSTHOG_KEY (a project's public key); otherwise every call here does
 * nothing. Nothing else is tracked: no autocapture, no pageviews, no session
 * recording. Each event carries the account (identify), the engine version
 * and the browser (PostHog adds $browser and the page's URL).
 *
 * It goes through our own Worker (/api/ph, apps/server/src/index.ts), so ad
 * blockers don't drop it, and the bundle that never loads PostHog's scripts:
 * the page is cross-origin isolated (vite.config.ts ISOLATION), which would
 * block them.
 */
import posthog from "posthog-js/no-external";

const KEY = import.meta.env.VITE_POSTHOG_KEY;

/** Once, before the app renders (main.tsx): starts PostHog and catches what nothing else does. */
export function startReports(): void {
  if (!KEY) return;
  posthog.init(KEY, {
    api_host: `${location.origin}/api/ph`,
    ui_host: "https://us.posthog.com",
    autocapture: false,
    capture_pageview: false,
    capture_pageleave: false,
    disable_session_recording: true,
    disable_surveys: true,
    advanced_disable_flags: true,
    persistence: "localStorage",
  });
  // (the PostHog project is shared with another site: `app` tells ours apart)
  posthog.register({ app: "dqix-mmo", engine: import.meta.env.VITE_ENGINE_VERSION });
  addEventListener("error", (e) => report("uncaught", e.error ?? e.message));
  addEventListener("unhandledrejection", (e) => report("unhandled rejection", e.reason));
  // Leaving the page closes its sockets (the shadow's too): not a failure
  addEventListener("pagehide", () => {
    leaving = true;
  });
}

let leaving = false;

/** The signed-in account (Clerk's user id): its reports group under it. Anonymous until then. */
export function identify(account: string): void {
  if (KEY) posthog.identify(account);
}

/** Signed out: later reports from this browser aren't the last account's (PostHog keeps its id in localStorage). */
export function forget(): void {
  if (KEY) posthog.reset();
}

/** Each message once per page: a failure in the frame loop must not send one a frame. */
const sent = new Set<string>();

/**
 * A failure worth hearing about, as an exception in PostHog's error tracking.
 * @param kind what failed, to filter by: "engine", "build", "visit", "shadow caught", "shadow lost", "shadow stopped"...
 */
export function report(kind: string, error: unknown): void {
  const e = error instanceof Error ? error : new Error(String(error));
  if (!KEY || leaving || sent.has(`${kind} ${e.message}`)) return;
  sent.add(`${kind} ${e.message}`);
  posthog.captureException(e, { kind });
}

/** Whether there's anywhere to send feedback (the feedback button hides without it). */
export const canSendFeedback = !!KEY;

/** A player's own words about a problem: a "feedback" event, with the same context as the reports. */
export function sendFeedback(text: string): void {
  if (KEY) posthog.capture("feedback", { text });
}
