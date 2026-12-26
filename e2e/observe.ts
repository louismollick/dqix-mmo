/** Executed in Chromium. Timings use keydown and video presentation timestamps
 * on the same clock, including capture latency but excluding Playwright. */
export async function observe(town: boolean) {
  const canvas = document.querySelector<HTMLCanvasElement>(".game > canvas");
  if (!canvas) throw new Error("No game canvas");
  const video = document.createElement("video");
  video.muted = true;
  video.srcObject = canvas.captureStream();
  await video.play();

  // Sample the t0 town gate at a quarter of the 1280 × 720 viewport.
  // Keep the measurements independent of the worker and its layout flags.
  const surface = document.createElement("canvas");
  surface.width = 320;
  surface.height = 180;
  const pixels = surface.getContext("2d", { willReadFrequently: true });
  if (!pixels) throw new Error("Cannot read the game canvas");
  type Picture = Uint8ClampedArray;
  function menuVisible(p: Picture) {
    for (let y = 6; y < 12; y++) {
      let white = 0;
      for (let x = 128; x < 192; x++) {
        const i = (320 * y + x) * 4;
        if (Math.min(p[i] ?? 0, p[i + 1] ?? 0, p[i + 2] ?? 0) > 200) white++;
      }
      if (white >= 54) return true;
    }
    return false;
  }
  function cursor(p: Picture, row: number) {
    // The gold arrow bobs horizontally. Require it at the destination row.
    let gold = 0;
    for (let y = row - 3; y <= row + 3; y++) {
      for (let x = 83; x < 98; x++) {
        const i = (320 * y + x) * 4;
        if ((p[i] ?? 0) > 165 && (p[i + 1] ?? 0) > 115 && (p[i + 2] ?? 0) < 80) gold++;
      }
    }
    return gold >= 5;
  }
  function pose(a: Picture, b: Picture) {
    let count = 0;
    for (let y = 70; y < 110; y++) {
      for (let x = 134; x < 186; x++) {
        const i = (320 * y + x) * 4 + 1;
        if (Math.abs((a[i] ?? 0) - (b[i] ?? 0)) > 25) count++;
      }
    }
    return count;
  }
  function shift(a: Picture, b: Picture) {
    // Match the static wall above the Hero, excluding NPCs and torches.
    // Compare with the initial picture to avoid accumulating rounding errors.
    let lowest = Infinity;
    let still = 0;
    let offset = 0;
    for (let dx = -55; dx <= 55; dx++) {
      let error = 0;
      for (let y = 51; y <= 69; y += 3) {
        for (let x = 60; x < 260; x += 3) {
          const i = (320 * y + x) * 4 + 1;
          error += Math.abs((a[i] ?? 0) - (b[i + dx * 4] ?? 0));
        }
      }
      if (dx === 0) still = error;
      if (error < lowest) {
        lowest = error;
        offset = dx;
      }
    }
    return lowest < still * 0.79 ? offset : 0;
  }
  let start = performance.now();
  let measuring = "";
  const frames: number[] = [];
  const open: number[] = [];
  let firstOpenMissed = false;
  const close: number[] = [];
  const selection: number[] = [];
  type Move = {
    key: string;
    held: number;
    center?: number;
    scroll?: number;
    map?: number;
    peak: number;
    final: number;
    wrongWay: number;
    correction: number;
    reverted: boolean;
  };
  const moves: Move[] = [];
  let previous: Picture | undefined;
  let check: ((p: Picture, elapsed: number) => void) | undefined;
  let settle: (() => boolean) | undefined;
  const missed: string[] = [];
  const revertedKeys: string[] = [];
  let darkAt = 0;
  let litAt = 0;
  let newMapAt = 0;
  let keyTime = 0;
  window.addEventListener("keyup", ({ code, timeStamp }) => {
    const move = moves.at(-1);
    if (move?.key === code) move.held = timeStamp - keyTime;
  });
  window.addEventListener("keydown", ({ code, timeStamp, repeat }) => {
    const baseline = previous;
    if (!baseline || repeat || !measuring) return;
    keyTime = timeStamp;
    if (measuring === "transition" && code === "ArrowDown") {
      const place = () => document.querySelector<HTMLCanvasElement>(".place")?.toDataURL();
      const town = place();
      check = (p, elapsed) => {
        let green = 0;
        for (let i = 1; i < p.length; i += 64) green += p[i] ?? 0;
        const dark = green < (p.length / 64) * 8;
        if (!darkAt && dark) darkAt = elapsed;
        if (darkAt && !litAt && !dark) litAt = elapsed;
        if (!litAt || newMapAt) return;
        const field = place();
        if (town && field && town !== field) newMapAt = elapsed;
      };
      return;
    }
    if (code === "ArrowLeft" || code === "ArrowRight") {
      const move: Move = {
        key: code,
        held: 0,
        peak: 0,
        final: 0,
        wrongWay: 0,
        correction: 0,
        reverted: false,
      };
      moves.push(move);
      const map = document.querySelector<HTMLCanvasElement>(".minimap");
      const before = map?.toDataURL();
      check = (p, elapsed) => {
        // This area includes the Hero and some background. A change before
        // scrolling can be just a turn. Require the wall to shift for travel.
        const count = pose(baseline, p);
        if (count > 150) move.center ??= elapsed;
        const dx = shift(baseline, p) * (code === "ArrowLeft" ? 1 : -1);
        move.final = dx;
        move.peak = Math.max(move.peak, dx);
        move.wrongWay = Math.max(move.wrongWay, -dx);
        if (dx > 0) move.scroll ??= elapsed;
        if (move.peak) move.correction = Math.max(move.correction, move.peak - dx);
        if (move.center !== undefined && move.scroll === undefined && count < 90) move.reverted = true;
        if (move.map === undefined && map && map.toDataURL() !== before)
          move.map = performance.now() - timeStamp;
      };
      return;
    }
    if (measuring !== "menus") return;
    const menu = menuVisible(baseline);
    // Keep watching after the first response. A predicted selection may
    // jump back to its original row when the game catches up.
    const record = (
      samples: number[],
      visible: (p: Picture) => boolean,
      reversed: (p: Picture) => boolean,
    ) => {
      let first: number | undefined;
      let reverted = false;
      check = (p, elapsed) => {
        if (visible(p)) first ??= elapsed;
        else if (first !== undefined && reversed(p)) reverted = true;
      };
      settle = () => {
        if (reverted) revertedKeys.push(code);
        if (first === undefined || !previous || !visible(previous)) {
          if (samples === open && !open.length) firstOpenMissed = true;
          missed.push(code);
          return false;
        }
        samples.push(first);
        return true;
      };
    };
    const hidden = (p: Picture) => !menuVisible(p);
    if (code === "Tab" && !menu) record(open, (p) => menuVisible(p) && cursor(p, 17), hidden);
    if (code === "Escape" && menu) record(close, hidden, menuVisible);
    if ((code === "ArrowUp" || code === "ArrowDown") && menu) {
      const row = code === "ArrowDown" ? 30 : 17;
      if (!cursor(baseline, row))
        record(
          selection,
          (p) => cursor(p, row),
          (p) => cursor(p, row === 17 ? 30 : 17),
        );
    }
  });
  const frame: VideoFrameRequestCallback = (_, { presentationTime }) => {
    video.requestVideoFrameCallback(frame);
    if (presentationTime >= start) frames.push(presentationTime);
    if (!town) return;
    pixels.drawImage(video, 0, 0, 320, 180);
    previous = pixels.getImageData(0, 0, 320, 180).data;
    if (presentationTime >= keyTime) check?.(previous, presentationTime - keyTime);
  };
  video.requestVideoFrameCallback(frame);
  return {
    reset(scene: string) {
      start = performance.now();
      measuring = scene;
      check = settle = undefined;
      revertedKeys.length = missed.length = 0;
      darkAt = litAt = newMapAt = 0;
      frames.length = moves.length = 0;
      open.length = close.length = selection.length = 0;
      firstOpenMissed = false;
    },
    arrived: () => newMapAt > 0,
    settled() {
      if (!settle) throw new Error("Unexpected initial menu state");
      const ok = settle();
      check = settle = undefined;
      return ok;
    },
    read: () => ({
      ms: performance.now() - start,
      newMapAt,
      blackout: litAt - darkAt,
      frames,
      moves,
      open,
      firstOpenMissed,
      close,
      selection,
      missed,
      revertedKeys,
    }),
  };
}
