/**
 * A file of this page's own build that won't load (a build worker): the site
 * was deployed since the tab opened, and the new deploy doesn't have it (its
 * name is a hash of its content). Reloads into the new site once per tab
 * (sessionStorage); true when it did. A second failure is a real one: the
 * caller shows it. loadGame clears the mark once a game is made.
 */
const KEY = "dqix-reloaded-for-new-site";

export function reloadForNewSite(): boolean {
  if (sessionStorage.getItem(KEY)) return false;
  sessionStorage.setItem(KEY, "1");
  location.reload();
  return true;
}

export const newSiteLoaded = () => sessionStorage.removeItem(KEY);
