import type { ColourChoice } from "@dqix/wire/facts";

// Preview a single directional press. The original applies the colour on A
// and can still turn down a press during the opening or closing transition.
export class ColourSelection {
  private pending: { number: number; colour: number; since?: number } | undefined;

  press(v: ColourChoice, buttons: number, number: number) {
    if (this.pending || v.opening || v.frame !== v.colour) return;
    let colour = v.colour;
    if (buttons === 16 || buttons === 32) colour = (colour & 12) | ((colour + (buttons === 16 ? 1 : 3)) & 3);
    else if (buttons === 64 || buttons === 128) colour = (colour + (buttons === 64 ? 12 : 4)) & 15;
    else return;
    this.pending = { number, colour };
    return { ...v, colour, frame: colour };
  }

  show(v: ColourChoice | undefined, input: number, frame: number) {
    const p = this.pending;
    if (!p) return v;
    if (input >= p.number) p.since ??= frame;
    // The label changes first. Keep its matching outline until the sprites arrive.
    if (
      v &&
      !v.opening &&
      v.frame !== p.colour &&
      input <= p.number &&
      (p.since === undefined || frame - p.since < 4)
    )
      return { ...v, colour: p.colour, frame: p.colour };
    this.pending = undefined;
    return v;
  }
}
