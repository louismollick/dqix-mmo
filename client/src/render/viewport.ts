/** Server box tests keep up to twice the original width in view.
 * Narrower windows still need all 256 columns for menus and touch. */
export function extraWidth(width: number, height: number) {
  if (!width || !height) return 0;
  return Math.max(0, Math.min(128, Math.round((96 * width) / height) - 128));
}

/** Render about one and a half samples per output pixel before presenting. */
export function worldScale(zoom: number, most: number) {
  return Math.max(2, Math.min(most, Math.ceil(zoom * 1.5 - 0.05)));
}

/** How large the layout is in a window (its pixels for each of the DS's), and where it starts. */
export function fit(plan: { width: number; height: number }, width: number, height: number) {
  const zoom = Math.min(width / plan.width, height / plan.height);
  return {
    zoom,
    x: Math.floor((width - plan.width * zoom) / 2),
    y: Math.floor((height - plan.height * zoom) / 2),
  };
}
