/**
 * A worker of this page's own build whose script didn't load (an `error`
 * that's a plain Event: an error inside a worker is an ErrorEvent, and ours
 * report theirs as messages anyway): the site was deployed since the tab
 * opened, and the new deploy doesn't have that file (its name is a hash of
 * its content). Reloads into the new site, once per tab (sessionStorage),
 * when online; true when it did. Otherwise the caller shows the error.
 * loadGame clears the mark once the tab has a game.
 */
const KEY = "dqix-reloaded-for-new-site";

export function reloadForNewSite(e: Event): boolean {
  if (e instanceof ErrorEvent || !navigator.onLine) return false;
  try {
    if (sessionStorage.getItem(KEY)) return false;
    sessionStorage.setItem(KEY, "1");
  } catch {
    return false; // (no storage: no way to reload only once)
  }
  location.reload();
  return true;
}

export function newSiteLoaded(): void {
  try {
    sessionStorage.removeItem(KEY);
  } catch {}
}
