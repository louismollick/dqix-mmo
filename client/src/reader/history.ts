import type { ReaderLine } from "../game/reader-text";

export type Page = readonly string[];

export function groups(lines: readonly ReaderLine[]): Page {
  const blocks = new Map<number, string>();
  for (const line of lines) blocks.set(line.group, (blocks.get(line.group) ?? "") + line.text.trim());
  return [...blocks.values()].filter((text) => /[ぁ-ヿ一-龯]/u.test(text));
}

// Keep only completed screens. The game types one letter at a time and
// sometimes draws the answers a few frames after the question.
export function remember(pages: readonly Page[], next: Page): readonly Page[] {
  if (!next.length) return pages;
  const last = pages[0];
  if (!last) return [next];
  if (last.length === next.length && last.every((t, i) => next[i] === t)) return pages;
  const growing = last.every((t) => next.some((n) => n.startsWith(t)));
  return [next, ...pages.slice(growing ? 1 : 0, 20)];
}

export class ReaderState {
  lines: readonly ReaderLine[] = [];
  pages: readonly Page[] = [];
  open = false;
  private since = 0;
  private listeners = new Set<() => void>();
  subscribe = (listen: () => void) => {
    this.listeners.add(listen);
    return () => {
      this.listeners.delete(listen);
    };
  };
  snapshot = () => this.lines;
  update = (lines: readonly ReaderLine[]) => {
    if (this.lines === lines) return;
    const now = performance.now();
    if (now - this.since > 150) this.pages = remember(this.pages, groups(this.lines));
    this.since = now;
    this.lines = lines;
    for (const fn of this.listeners) fn();
  };
}
