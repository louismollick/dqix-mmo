export const DIAMETER = 120;
export const PLATE_HEIGHT = 16;

/** RGBA pixels for the page. The plate's width depends on the place and language. */
export type MapImage = {
  terrain: Uint32Array<ArrayBuffer>;
  others: { x: number; y: number }[];
  plate: Uint32Array<ArrayBuffer> | null;
};

export function terrainColour(pixel: number) {
  const rgb = ((pixel & 31) << 3) | ((pixel & 0x3e0) << 6) | ((pixel & 0x7c00) << 9);
  return pixel ? (0xff000000 | rgb | ((rgb >>> 5) & 0x070707)) >>> 0 : 0;
}
