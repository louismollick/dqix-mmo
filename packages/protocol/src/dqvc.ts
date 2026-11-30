/**
 * DQVC's calendar: the week of DQVC's stock (the in-game shop reached over
 * the built-in Wi-Fi, engine/runtime/wfc.c), the same for every player. The
 * server picks it: the Hero's open answer (DQVC_WEEK_HEADER) and a Visit's
 * start carry it, the page gives it to the engine at boot (dqvcEnv), and the
 * shadow host checks the page's against its own (the server's copy must
 * serve the same stock).
 *
 * Week 0 began when the original service's sales did, on a Friday at 08:00
 * UTC; the engine serves week N's stock as the original calendar had it on
 * that Friday 7N days later, all week.
 */
const DQVC_EPOCH_MS = Date.UTC(2010, 6, 16, 8);
const WEEK_MS = 7 * 24 * 60 * 60 * 1000;

/** The Hero's open answer: this week, by the server's calendar. */
export const DQVC_WEEK_HEADER = "X-Dqvc-Week";

/** The week at `now` (Unix ms). */
export const dqvcWeek = (now = Date.now()) => Math.floor((now - DQVC_EPOCH_MS) / WEEK_MS);

/** When week `week` ends and the next stock comes in (Unix ms). */
export const dqvcRestock = (week: number) => DQVC_EPOCH_MS + (week + 1) * WEEK_MS;

/** The engine's environment for a game on the site: the built-in Wi-Fi on, serving this week's DQVC. */
export const dqvcEnv = (week: number) => ({ DQIX_ONLINE: "builtin", DQIX_DQVC_WEEK: String(week) });
