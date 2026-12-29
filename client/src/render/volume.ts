import type { Volume } from "@dqix/wire/facts";

// Only predict the highlighted number. The same press still goes to the game,
// which applies the actual volume and can reject or supersede the selection.
export class VolumeSelection {
  private pending: { number: number; key: "music" | "effects"; level: number; since?: number } | undefined;

  press(v: Volume, buttons: number, number: number) {
    if (this.pending || !v.input || v.input.cursor !== v.arrow?.row || (buttons !== 16 && buttons !== 32))
      return;
    const key = v.input.cursor === 0 ? "music" : v.input.cursor === 1 ? "effects" : undefined;
    if (!key) return;
    const level = v[key] + (buttons === 16 ? 1 : -1);
    if (level < 1 || level > 5) return;
    this.pending = { number, key, level };
    return { ...v, [key]: level };
  }

  show(v: Volume | undefined, input: number, frame: number) {
    const p = this.pending;
    if (!p) return v;
    // The game can acknowledge a press one tick before sampling the button.
    if (input >= p.number) p.since ??= frame;
    if (
      v?.input &&
      v[p.key] !== p.level &&
      input <= p.number &&
      (p.since === undefined || frame - p.since < 2)
    )
      return { ...v, [p.key]: p.level };
    this.pending = undefined;
    return v;
  }
}
