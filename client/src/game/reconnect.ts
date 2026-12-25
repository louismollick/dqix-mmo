/** Check the session at startup or after a failed connection. An outage
 * must not sign anyone out or take a seat away from another device. */
export function reconnect(
  hero: string | null,
  delay: () => number,
  finish: (result: "ready" | "signin" | "missing") => void,
  page: Pick<Document, "hidden" | "addEventListener" | "removeEventListener"> = document,
  probe: (signal: AbortSignal) => Promise<Response> = (signal) =>
    fetch("/api/heroes", { cache: "no-store", signal }),
) {
  let timer: ReturnType<typeof setTimeout> | undefined;
  let pending = false;
  const controller = new AbortController();
  const { signal } = controller;

  function stop() {
    controller.abort();
    clearTimeout(timer);
    page.removeEventListener("visibilitychange", schedule);
  }
  async function check() {
    timer = undefined;
    if (signal.aborted || page.hidden) return;
    pending = true;
    let result: Parameters<typeof finish>[0] | undefined;
    try {
      const response = await probe(AbortSignal.any([signal, AbortSignal.timeout(5000)]));
      if (response.status === 401) result = "signin";
      else if (response.ok) {
        const heroes: unknown = await response.json();
        if (Array.isArray(heroes))
          result = hero === null || heroes.some((row) => row?.id === hero) ? "ready" : "missing";
      }
    } catch {
      // A server restart or network outage can outlast the first retries.
    }
    pending = false;
    if (signal.aborted || page.hidden) return;
    if (!result) return schedule();
    stop();
    finish(result);
  }
  function schedule() {
    if (signal.aborted || pending || timer !== undefined || page.hidden) return;
    timer = setTimeout(check, delay());
  }
  page.addEventListener("visibilitychange", schedule);
  schedule();
  return stop;
}
