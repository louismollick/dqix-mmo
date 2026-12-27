import type { Player } from "./harness.ts";

// Match strips of the world away from the party. Use the canvas stream's
// presentation timestamp, including the cost of capture and composition.
async function observeWalk() {
  const canvas = document.querySelector<HTMLCanvasElement>(".game > canvas");
  if (!canvas) throw Error("No canvas");
  const video = document.createElement("video");
  video.srcObject = canvas.captureStream();
  video.muted = true;
  await video.play();
  const surface = document.createElement("canvas");
  surface.width = 1280;
  surface.height = 32;
  const pixels = surface.getContext("2d", { willReadFrequently: true });
  if (!pixels) throw Error("No pixels");
  const frames: [number, number][] = [];
  const keys: [number, number][] = [];
  let previous: Uint8ClampedArray | undefined;
  const frame: VideoFrameRequestCallback = (_, { presentationTime }) => {
    video.requestVideoFrameCallback(frame);
    pixels.drawImage(video, 0, 208, 1280, 48, 0, 0, 1280, 32);
    const p = pixels.getImageData(0, 0, 1280, 32).data;
    if (previous) {
      let best = Infinity,
        dx = 0;
      for (let d = -32; d <= 32; d++) {
        let error = 0;
        for (let y = 2; y < 32; y += 6)
          for (let x = 208; x < 1072; x += 4) {
            const i = (1280 * y + x) * 4 + 1;
            error += Math.abs((previous[i] ?? 0) - (p[i - 4 * d] ?? 0));
          }
        if (error < best || (error === best && !d)) {
          best = error;
          dx = d;
        }
      }
      frames.push([presentationTime, dx]);
    }
    previous = p;
  };
  video.requestVideoFrameCallback(frame);
  window.addEventListener("keydown", (e) => {
    if (!e.repeat) keys.push([e.timeStamp, e.code === "ArrowRight" ? 1 : -1]);
  });
  window.addEventListener("keyup", (e) => keys.push([e.timeStamp, 0]));
  return () => ({ frames, keys });
}

export async function walking(player: Player, town: boolean) {
  const { page } = player;
  const meter = await page.evaluateHandle(observeWalk);
  await page.waitForTimeout(300);
  if (town) {
    await player.hold(550, "right");
    await page.waitForTimeout(700);
  }
  for (let i = 0; i < 10; i++) {
    const key = i % 2 ? "right" : "left";
    if (town) {
      await player.hold(135, key);
      await page.waitForTimeout(625);
    }
    await player.hold(town ? 550 : 430, key);
    await page.waitForTimeout(600);
  }
  if (town) {
    for (let i = 0; i < 6; i++) await player.press("right", 500);
  } else {
    for (let i = 0; i < 12; i++) await player.hold(370, i % 2 ? "right" : "left");
    await page.waitForTimeout(800);
  }
  const { frames, keys } = await meter.evaluate((read) => read());
  if (player.errors.length || !(await player.inField())) throw Error(player.errors.join() || "Lost field");
  return { frames, keys };
}

// A normal step in this strip is 20 px in the town and 14 px outside.
// Compute percentiles across walks, so a long walk cannot hide a stall.
export function walkStats({ frames, keys }: Awaited<ReturnType<typeof walking>>, town: boolean) {
  const starts: number[] = [],
    gaps: number[] = [],
    holds: number[] = [],
    reversals: number[] = [],
    releases: number[] = [],
    corrections: number[] = [],
    walls: number[] = [];
  const unit = town ? 20 : 14;
  const trials = town ? 20 : 10;
  const events = town ? keys.slice(2) : keys;
  if (events.length !== (town ? 52 : 44)) throw Error("Missing input edge");
  for (let i = 0; i < events.length; i += 2) {
    const down = events[i],
      up = events[i + 1];
    if (!down || !up || !down[1] || up[1]) throw Error("Unpaired input");
    const [start, sign] = down;
    const end = events[i + 2]?.[0] ?? Infinity;
    const moves = frames.filter(([at]) => at >= start && at < end).map(([at, dx]) => ({ at, dx: dx * sign }));
    const forward = moves.filter((p) => p.dx > 0);
    const first = forward[0];
    if (i >= 2 * trials && town) {
      walls.push(moves.reduce((sum, p) => sum + Math.abs(p.dx), 0));
      continue;
    }
    if (!first) throw Error("No response before the next key");
    if (i >= 2 * trials) {
      if (i > 2 * trials) {
        reversals.push(first.at - start);
        const before = frames.findLast(([at, dx]) => at < first.at && dx);
        if (!before) throw Error("No motion before reversal");
        holds.push(first.at - before[0]);
        corrections.push(
          moves.filter((p) => p.at > first.at).reduce((sum, p) => sum + Math.max(0, -p.dx), 0) / unit,
        );
      }
      continue;
    }
    starts.push(first.at - start);
    corrections.push(moves.reduce((sum, p) => sum + Math.max(0, -p.dx), 0) / unit);
    // The gateposts bound the town route. Only the field has room to
    // reach cruising speed, release and coast to a stop on every trial.
    if (town) continue;
    // A brake followed by a pause and more travel is still a hold.
    holds.push(Math.max(...forward.slice(1).map((p, j) => p.at - (forward[j]?.at ?? p.at))));
    const moving = forward.filter((p) => p.at < first.at + up[0] - start);
    if (moving.length < 2) throw Error("Too few moving pictures");
    gaps.push(Math.max(...moving.slice(1).map((p, j) => p.at - (moving[j]?.at ?? p.at))));
    // Compare nonzero displacements at the measured picture cadence.
    // Require cruise before counting braking, including on the delayed build.
    const stride = moving.length > 17 ? unit / 2 : unit;
    const cruise =
      forward.findLast((p) => p.at < up[0] && p.dx >= stride * 0.9) ??
      forward.find((p) => p.dx >= stride * 0.9);
    const brake = cruise && forward.find((p) => p.at > Math.max(cruise.at, up[0]) && p.dx < stride * 0.83);
    // A jitter burst can compress the entire walk into a short tap.
    // Count missing responses as failures, including in the percentile.
    releases.push(brake ? brake.at - up[0] : Infinity);
  }
  function stats(a: number[]) {
    if (!a.length) return undefined;
    a.sort((a, b) => a - b);
    const missed = a.filter((v) => !Number.isFinite(v)).length;
    return {
      n: a.length,
      ...(missed ? { missed } : {}),
      p95: Number(a[Math.ceil(a.length * 0.95) - 1]?.toFixed(2)),
      max: Number(a.at(-1)?.toFixed(2)),
    };
  }
  return {
    startMs: stats(starts),
    longestGapMs: stats(gaps),
    holdMs: stats(holds),
    releaseMs: stats(releases),
    reversalMs: stats(reversals),
    backwardSteps: stats(corrections),
    wallPx: stats(walls),
  };
}

export async function refusedWalk(player: Player) {
  const { page } = player;
  const receipts: number[] = [];
  const origin = await page.evaluate(() => performance.timeOrigin);
  page.on("console", (msg) => {
    if (msg.text().startsWith("Refused ")) receipts.push(Number(msg.text().slice(8)) - origin);
  });
  const meter = await page.evaluateHandle(observeWalk);
  await page.waitForTimeout(300);
  for (let i = 0; i < 5; i++) {
    await player.hold(550, "right");
    await page.waitForTimeout(300);
  }
  const { frames, keys } = await meter.evaluate((read) => read());
  if (receipts.length !== 5) throw Error("Missing refusal");
  return receipts.map((receipt, i) => {
    const start = keys[i * 2]?.[0],
      end = keys[i * 2 + 1]?.[0];
    if (!start || !end || receipt < start || receipt > end) throw Error("Bad receipt");
    const moved = frames.filter(([at, dx]) => at >= start && at < end && dx);
    const steps = moved.reduce((v, [, dx]) => v + Math.max(0, dx), 0) / 14;
    const drift = moved.reduce((v, [, dx]) => v + dx, 0);
    return { steps, returnMs: (moved.at(-1)?.[0] ?? receipt) - receipt, drift };
  });
}

// Sample both axes in a strip of ground and changes to the center of the
// Hero's head. This also runs unchanged against the loopback reference.
async function observeCurves() {
  const canvas = document.querySelector<HTMLCanvasElement>(".game > canvas");
  if (!canvas) throw Error("No canvas");
  const video = document.createElement("video");
  video.srcObject = canvas.captureStream();
  video.muted = true;
  await video.play();
  const surface = document.createElement("canvas");
  surface.width = 768;
  surface.height = 156;
  const ctx = surface.getContext("2d", { willReadFrequently: true });
  if (!ctx) throw Error("No pixels");
  const frames: [at: number, dx: number, dy: number, head: number, stripX: number, stripY: number][] = [];
  const keys: [number, string, boolean][] = [];
  let previous: Uint8ClampedArray | undefined;
  const sample: VideoFrameRequestCallback = (_, { presentationTime }) => {
    video.requestVideoFrameCallback(sample);
    ctx.drawImage(video, 256, 192, 768, 156, 0, 0, 768, 156);
    const p = ctx.getImageData(0, 0, 768, 156).data;
    if (previous) {
      let dx = 0,
        dy = 0,
        best = Infinity,
        head = 0;
      for (let y = 116; y < 148; y += 2)
        for (let x = 370; x < 398; x += 2) {
          const i = (768 * y + x) * 4;
          head += Math.abs((previous[i] ?? 0) - (p[i] ?? 0));
        }
      // Complete ties before preferring zero displacement. An equal
      // partial sum can still lose on a later row.
      for (let v = -12; v <= 12; v++)
        for (let u = -24; u <= 24; u++) {
          const offset = (v * 768 + u) * 4;
          let error = 0;
          for (let y = 16; y < 60 && error <= best; y += 6)
            for (let x = 192; x < 576; x += 8) {
              const i = (768 * y + x) * 4 + 1;
              error += Math.abs((previous[i] ?? 0) - (p[i - offset] ?? 0));
            }
          if (error < best || (error === best && !u && !v)) {
            best = error;
            dx = u;
            dy = v;
          }
        }
      // A single walking monster can fill the middle strip. Sample
      // both sides of the field too and limit the weight of outliers.
      // Keep the original estimate alongside it for direct comparison.
      let xShift = 0,
        yShift = 0;
      best = Infinity;
      for (let v = -12; v <= 12; v++)
        for (let u = -24; u <= 24; u++) {
          const offset = (v * 768 + u) * 4;
          let error = 0;
          for (let y = 16; y < 104 && error <= best; y += 8)
            for (let x = 32; x < 736; x += 10) {
              const i = (768 * y + x) * 4 + 1;
              error += Math.min(16, Math.abs((previous[i] ?? 0) - (p[i - offset] ?? 0)));
            }
          if (error < best || (error === best && !u && !v)) {
            best = error;
            xShift = u;
            yShift = v;
          }
        }
      frames.push([presentationTime, xShift, yShift, head, dx, dy]);
    }
    previous = p;
  };
  video.requestVideoFrameCallback(sample);
  window.addEventListener("keydown", (e) => {
    if (!e.repeat) keys.push([e.timeStamp, e.code, true]);
  });
  window.addEventListener("keyup", (e) => keys.push([e.timeStamp, e.code, false]));
  return () => ({ frames, keys });
}

export async function curves(player: Player, buttons: boolean) {
  const { page } = player;
  const meter = await page.evaluateHandle(observeCurves);
  await page.waitForTimeout(300);
  if (!buttons) {
    for (let i = 0; i < 20; i++) {
      await player.hold(430, i % 2 ? "right" : "left");
      await page.waitForTimeout(600);
    }
    for (let i = 0; i < 12; i++) await player.hold(370, i % 2 ? "right" : "left");
    await page.waitForTimeout(700);
    for (let i = 0; i < 6; i++) {
      await player.hold(370, i % 2 ? "right" : "left", i % 2 ? "down" : "up");
      await page.waitForTimeout(600);
    }
  }
  // Alternate left and right for each button separately, so a stance
  // with shorter travel cannot gradually carry the route off course.
  for (let i = 0; i < (buttons ? 40 : 6); i++) {
    const key = i % 2 ? "ArrowRight" : "ArrowLeft";
    await page.keyboard.down(key);
    await page.waitForTimeout(315);
    await player.press((buttons ? i % 4 >= 2 : i % 2) ? "a" : "b", 135);
    await page.keyboard.up(key);
    await page.waitForTimeout(600);
  }
  if (player.errors.length || !(await player.inField())) throw Error(player.errors.join() || "Lost field");
  return meter.evaluate((read) => read());
}
