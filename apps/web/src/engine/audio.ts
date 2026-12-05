/**
 * Plays the game's sound: each frame the engine hands over ~550 stereo
 * samples at the DS rate, which go to an AudioWorklet that plays them in
 * order. It keeps ~80 ms queued so late frames (heavy scenes, a busy phone)
 * don't leave gaps, which crackle: it starts once that much is queued, and
 * after running dry it waits to refill rather than playing scraps. Each start
 * fades in over 10 ms: sound that starts mid-note (the game shown again after
 * running unseen and silent: the title skip, a skipped scene) would click.
 * When it runs far ahead (a background tab) it skips to catch up.
 *
 * Browsers (iOS above all) only start audio after a tap or key press, so the
 * first one resumes it.
 *
 * Each frame's samples go over in a buffer the worklet sends back once
 * played, to carry another frame: a new one each frame piled up in the
 * worklet's own JS heap, which rarely collects (26 MB in 100 s).
 */

const DS_RATE = 32768;

// The worklet, as source: a separate module file would need its own build step. (Exported for audio.test.ts.)
export const WORKLET = `
class Player extends AudioWorkletProcessor {
  constructor() {
    super();
    this.chunks = [];  // { f: Float32Array, n }: n interleaved stereo samples in f
    this.at = 0;       // read position in chunks[0], in samples
    this.queued = 0;   // stereo frames queued
    this.playing = false;
    this.ramp = 0;     // stereo frames played since it started (the fade-in)
    this.port.onmessage = ({ data }) => {
      this.chunks.push(data);
      this.queued += data.n / 2;
      if (!this.playing && this.queued >= sampleRate * 0.08) {
        this.playing = true;
        this.ramp = 0;
      }
      // more than 0.3 s behind: drop the oldest down to about 0.08 s
      if (this.queued > sampleRate * 0.3)
        while (this.queued > sampleRate * 0.08 && this.chunks.length > 1) {
          const c = this.chunks[0];
          this.queued -= (c.n - this.at) / 2;
          this.done();
        }
    };
  }
  // the first chunk is played: back to the page, for another frame
  done() {
    const c = this.chunks.shift();
    this.at = 0;
    this.port.postMessage(c.f, [c.f.buffer]);
  }
  process(_in, [out]) {
    const [l, r] = out;
    const fade = sampleRate * 0.01;
    for (let i = 0; i < l.length; i++) {
      const c = this.playing && this.chunks[0];
      if (!c) { l[i] = r[i] = 0; this.playing = false; continue; }
      const g = this.ramp < fade ? this.ramp++ / fade : 1;
      l[i] = c.f[this.at] * g; r[i] = c.f[this.at + 1] * g;
      this.at += 2;
      this.queued--;
      if (this.at >= c.n) this.done();
    }
    return true;
  }
}
registerProcessor("dqix-player", Player);
`;

/** Samples a frame's buffer holds (a frame has ~1100): one size, so any played one fits the next frame. */
const BUFFER_SAMPLES = 2048;

export class GameAudio {
  private readonly ctx = new AudioContext({ sampleRate: DS_RATE });
  private node: AudioWorkletNode | null = null;
  /** Buffers the worklet played and sent back. */
  private readonly free: Float32Array<ArrayBuffer>[] = [];
  private readonly resume = () => void this.ctx.resume();

  constructor() {
    const url = URL.createObjectURL(new Blob([WORKLET], { type: "text/javascript" }));
    this.ctx.audioWorklet
      .addModule(url)
      .then(() => {
        this.node = new AudioWorkletNode(this.ctx, "dqix-player", { outputChannelCount: [2] });
        this.node.port.onmessage = ({ data }: MessageEvent<Float32Array<ArrayBuffer>>) =>
          this.free.push(data);
        this.node.connect(this.ctx.destination);
      })
      .catch((e: unknown) => console.warn("no sound:", e))
      .finally(() => URL.revokeObjectURL(url));
    for (const e of ["pointerdown", "keydown", "touchend"]) addEventListener(e, this.resume);
  }

  /** One frame's sound: interleaved stereo int16 samples (copied, so a view into wasm memory is fine). */
  push(samples: Int16Array) {
    if (!this.node || this.ctx.state !== "running" || samples.length === 0) return;
    const n = samples.length;
    let f = this.free.pop();
    if (!f || f.length < n) f = new Float32Array(Math.max(n, BUFFER_SAMPLES));
    for (let i = 0; i < n; i++) f[i] = (samples[i] ?? 0) / 32768;
    this.node.port.postMessage({ f, n }, [f.buffer]);
  }

  dispose() {
    for (const e of ["pointerdown", "keydown", "touchend"]) removeEventListener(e, this.resume);
    void this.ctx.close();
  }
}
