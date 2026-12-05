/**
 * Keeps the screen on while the first build runs (build.ts), so a phone left
 * alone doesn't lock and stop it. Safari grants the lock only after a tap,
 * and the OS drops it whenever the page is hidden: it's asked again on the
 * next tap and each time the page shows. Best effort: where it's refused,
 * the build still picks up where it was (build.ts PARTIAL).
 *
 * @returns stops keeping it on
 */
export function keepAwake(): () => void {
  if (!("wakeLock" in navigator)) return () => {};
  let lock: WakeLockSentinel | null = null;
  let asking = false;
  let stopped = false;
  const ask = () => {
    if (stopped || asking || (lock && !lock.released) || document.visibilityState !== "visible") return;
    asking = true;
    navigator.wakeLock.request("screen").then(
      (l) => {
        asking = false;
        if (stopped) void l.release();
        else lock = l;
      },
      () => {
        asking = false; // (refused: no tap yet, Low Power Mode)
      },
    );
  };
  ask();
  document.addEventListener("visibilitychange", ask);
  document.addEventListener("click", ask);
  return () => {
    stopped = true;
    document.removeEventListener("visibilitychange", ask);
    document.removeEventListener("click", ask);
    void lock?.release();
  };
}
