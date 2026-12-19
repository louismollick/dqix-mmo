import { readFileSync } from "node:fs";
import { describe, expect, it } from "vitest";
import { FACE, SWORD, swordIcon, swordRects } from "./sword";

describe("the sword cursor", () => {
  it("has 6 frames of 16x9 pixels, each a shade or clear", () => {
    expect(SWORD).toHaveLength(6);
    for (const frame of SWORD) {
      expect(frame).toHaveLength(9);
      for (const row of frame) expect(row).toMatch(/^[.0-9]{16}$/);
    }
  });

  it("draws each frame's pixels, run by run, every one once", () => {
    for (let f = 0; f < SWORD.length; f++) {
      const drawn = swordRects(f).reduce((n, r) => n + r.w, 0);
      const pixels = (SWORD[f] ?? []).join("").replace(/\./g, "").length;
      expect(drawn).toBe(pixels);
    }
  });

  it("public/favicon.svg is the face-on frame (regenerate it with swordIcon(FACE) after a change)", () => {
    const rects = (svg: string) => svg.match(/<rect [^>]*\/>/g) ?? [];
    const file = readFileSync(new URL("../../public/favicon.svg", import.meta.url), "utf8");
    expect(rects(file)).toEqual(rects(swordIcon(FACE)));
    expect(file).toContain('viewBox="0 -3 16 16"');
  });
});
