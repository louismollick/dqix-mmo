import { describe, expect, it } from "vitest";
import { SUPPORTED_ROM } from "./rom";

describe("SUPPORTED_ROM", () => {
  it("has a piece hash for every piece of the ROM, and no more", () => {
    expect(SUPPORTED_ROM.pieceSha1.length * SUPPORTED_ROM.pieceSize).toBe(SUPPORTED_ROM.size);
    expect(new Set(SUPPORTED_ROM.pieceSha1).size).toBe(SUPPORTED_ROM.pieceSha1.length);
  });
});
