import type { BattlePlayback } from "../game/battle/player.ts";
import type { SpeechFont } from "../game/dialogue.ts";
import type { Panel } from "./panel.ts";

export function messageText(face: SpeechFont, text: string, countWrap = false) {
  const body = text.replace(/.\xff/gs, (m) => ([2, 10, 0x18].includes(m.charCodeAt(0)) ? "\n" : ""));
  const rows: string[] = [];
  for (const paragraph of body.split("\n")) {
    let row = "";
    for (const word of paragraph.split(" ")) {
      const next = row ? `${row} ${word}` : word;
      if (row && face.line(next, 0, 0).width > 252 - 24) {
        rows.push(countWrap ? `${row} ` : row);
        row = word;
      } else row = next;
    }
    rows.push(row);
  }
  return rows.join("\n");
}

// The reward message lives on the 2D layer. Changing the page clears
// its lettering one update before the new glyphs start appearing.
export function rewardPage(panel: Panel, face: SpeechFont, state: BattlePlayback, tick: number) {
  // Reconnecting at XP starts with the results panel and skips the round recap.
  // Later pages can start with the panel already closed.
  const resume = state.release?.resume ?? state.results?.closed ?? state.results?.tick;
  if (resume === undefined || tick < resume + 2 || !state.line) return;
  const line = state.heldLine && tick <= state.heldLine.tick + 2 ? state.heldLine.line : state.line;
  // A results-only attachment skips the victory window but continues
  // its text timing, even if the first page is gold or an item.
  const opening = !!state.release && !line.continued;
  if (opening && tick < line.tick + 2) return;
  const updates = Math.floor((tick - line.tick - 1) / 2) - (opening ? 2 : 1);
  panel.clear();
  panel.window(2, 116, 252, 74);
  // A soft wrap consumes the separating space as well as a line break.
  const text = messageText(face, line.text, true);
  panel.picture.letters = face
    .line(text, 14, 126)
    .letters.slice(0, Math.max(0, updates) * 2)
    .filter((l) => !!l);
  if (line.waiting !== undefined) {
    // The marker blinks every sixteen updates. Its tiles reach the
    // display one update after the counter changes.
    const counter = Math.floor((tick - line.waiting - 3) / 2);
    if (counter >= 0 && counter & 16)
      for (let i = 0; i < 4; i++) panel.rect(125 + i, 182 + i, 7 - 2 * i, 1, 0x3e3e3e);
  }
  return panel.finish();
}
