import { FRAME_MS, HOLD_MS } from "@dqix/wire/messages";

/** Send every edge, but only the latest pen movement per game tick. */
export function motion(
  send: (buttons: number, point?: { x: number; y: number }, angle?: number) => void,
  renew: () => void,
) {
  type Point = { x: number; y: number };
  let buttons = 0;
  let down = false;
  let last = -Infinity;
  let pending: Point | undefined;
  const flush = (now: number) => {
    if (!pending && (down || buttons) && now - last >= HOLD_MS) {
      renew();
      last = now;
    }
    if (!pending || now - last < FRAME_MS) return;
    send(buttons, pending);
    last = now - ((now - last) % FRAME_MS);
    pending = undefined;
  };
  return {
    flush,
    input(next: number, point?: Point, now = performance.now(), angle?: number) {
      if (point && down && buttons === next) {
        pending = point;
        flush(now);
        return;
      }
      pending = undefined;
      down = !!point;
      buttons = next;
      last = now;
      send(buttons, point, angle);
    },
  };
}
