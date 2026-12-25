// Some browsers deny storage even for reads. The current page can
// still use its selected ROM, settings and server account.
export function preference(key: string) {
  try {
    return localStorage.getItem(key);
  } catch {
    return null;
  }
}

export function remember(key: string, value: string | null) {
  try {
    if (value === null) localStorage.removeItem(key);
    else localStorage.setItem(key, value);
  } catch {
    // A thumbnail or preference is optional, including when storage is full.
  }
}
