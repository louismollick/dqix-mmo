import { useEffect, useState } from "react";
import { BINDINGS, type DsButton } from "../game/input";
import "./controls.css";

/**
 * The Controls panel's rows. Rows with `buttons` read their keys and
 * controller buttons from BINDINGS (`join` glues one key of each button, so
 * the four directions read "WASD"); the others are the page's own controls.
 */
const ROWS: { does: string; buttons?: DsButton[]; join?: string; stick?: string; keys?: string }[] = [
  { does: "Walk, move the cursor", buttons: ["up", "left", "down", "right"], join: "", stick: "left stick" },
  { does: "Talk, confirm", buttons: ["a"] },
  { does: "Cancel", buttons: ["b"] },
  { does: "Menu", buttons: ["x"] },
  { does: "Map, the story so far", buttons: ["y"] },
  { does: "Turn the camera (both: reset)", buttons: ["l", "r"], join: " / ", stick: "right stick" },
  { does: "Touch the screen", keys: "Left click" },
  { does: "Chat", keys: "T" },
  { does: "Show or hide the minimap", keys: "N" },
  { does: "Controls", keys: "?" },
];

const ARROWS: Record<string, string> = { ArrowUp: "↑", ArrowLeft: "←", ArrowDown: "↓", ArrowRight: "→" };
const keyName = (code: string) => ARROWS[code] ?? (code === "Escape" ? "Esc" : code.replace(/^Key/, ""));
/** The standard mapping's buttons, by their Xbox names. */
const PAD_NAMES: Record<number, string> = {
  0: "A",
  1: "B",
  2: "X",
  3: "Y",
  4: "LB",
  5: "RB",
  8: "View",
  9: "Menu",
};
const padName = (i: number) => (i >= 12 && i <= 15 ? "D-pad" : (PAD_NAMES[i] ?? `Button ${i}`));

function keysText({ buttons, join = " / ", keys }: (typeof ROWS)[number]): string {
  if (!buttons) return keys ?? "";
  const slots = Math.max(...buttons.map((b) => BINDINGS[b].keys.length));
  return Array.from({ length: slots }, (_, s) =>
    buttons.map((b) => keyName(BINDINGS[b].keys[s] ?? "")).join(join),
  ).join(", ");
}

function padText({ buttons, stick }: (typeof ROWS)[number]): string {
  if (!buttons) return "";
  return [[...new Set(buttons.map((b) => padName(BINDINGS[b].pad)))].join(" / "), stick]
    .filter(Boolean)
    .join(", ");
}

/**
 * The Controls panel over the game: what every key and controller button
 * does. ? opens and closes it (the chat box's hint says so); Esc and a click
 * outside close it.
 */
export function Controls() {
  const [open, setOpen] = useState(false);
  useEffect(() => {
    // Capture, before the game's keys (game/input.ts): while the panel is open no key reaches the
    // game behind it, and the Esc that closes it isn't Cancel. Browser shortcuts pass.
    const key = (e: KeyboardEvent) => {
      if (e.target instanceof HTMLInputElement || e.target instanceof HTMLTextAreaElement) return;
      if (e.ctrlKey || e.metaKey || e.altKey) return;
      if (e.key === "?") {
        if (!e.repeat) setOpen((o) => !o);
      } else if (!open) return;
      else if (e.key === "Escape" && !e.repeat) setOpen(false);
      e.preventDefault();
      e.stopPropagation();
    };
    addEventListener("keydown", key, true);
    return () => removeEventListener("keydown", key, true);
  }, [open]);
  if (!open) return null;
  return (
    // biome-ignore lint/a11y/noStaticElementInteractions: a click outside the panel closes it; Esc does too
    // biome-ignore lint/a11y/useKeyWithClickEvents: Esc (above)
    <div className="controls-backdrop" onClick={(e) => e.target === e.currentTarget && setOpen(false)}>
      <table className="controls">
        <thead>
          <tr>
            <th />
            <th>Keyboard</th>
            <th>Controller</th>
          </tr>
        </thead>
        <tbody>
          {ROWS.map((r) => (
            <tr key={r.does}>
              <td>{r.does}</td>
              <td>{keysText(r)}</td>
              <td>{padText(r)}</td>
            </tr>
          ))}
        </tbody>
      </table>
    </div>
  );
}
