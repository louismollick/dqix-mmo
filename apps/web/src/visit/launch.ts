/**
 * Starting or joining a Visit from anywhere in the app (the Party's "Start
 * Visit"): startVisit hands the request to the app (App.tsx listens with
 * onVisitRequest), which leaves whatever is running and shows the Visit:
 * the loading screen while the Visit bot starts it, then the game.
 *
 * Every member calls it with the same code; the Host with `host: true` and
 * `players` (the Party's size), so the Visit starts by itself once they are
 * all in. The dev URL (?visit=CODE&host=1...) still works.
 *
 * endVisit() ends the Visit for everyone: each Guest goes home and every
 * player saves, behind the same screen; then the app goes back to the game.
 */
import type { VisitCode } from "@dqix-mmo/protocol/visit";
import { DS_FPS } from "./runner";
import type { VisitParams } from "./VisitView";

export interface VisitRequest {
  /** The Visit room's code, the same for every member (4-16 letters or digits). */
  code: VisitCode;
  host: boolean;
  /** The player's name on the loading screen ("waiting for Bobbo"). */
  name: string;
  /** Host: how many players (the Host included) to wait for before starting. */
  players?: number;
}

type Listener = (params: VisitParams) => void;
const listeners = new Set<Listener>();

/** Starts (Host) or joins (Guest) a Visit. */
export function startVisit(r: VisitRequest): void {
  const params: VisitParams = {
    code: r.code.toUpperCase(),
    host: r.host,
    name: r.name.slice(0, 16),
    ...(r.players !== undefined && { players: r.players }),
    fps: DS_FPS,
    bot: true,
    env: {},
  };
  for (const fn of listeners) fn(params);
}

/** The app: called with each Visit asked for. Returns the unsubscribe. */
export function onVisitRequest(fn: Listener): () => void {
  listeners.add(fn);
  return () => listeners.delete(fn);
}

let active: (() => void) | null = null;

/** Ends the Visit this page is in, for everyone (once it has started; otherwise nothing). */
export function endVisit(): void {
  active?.();
}

/** VisitView: the running Visit's end, or null. */
export function setActiveVisit(end: (() => void) | null): () => void {
  active = end;
  return () => {
    if (active === end) active = null;
  };
}
