/** One of a build's phases and how long it usually takes (s, on a desktop). */
export interface Phase<P extends string> {
  name: P;
  secs: number;
  /** A download: its time is the connection's, so it doesn't stretch the phases after it. */
  download?: boolean;
}

/**
 * The loading bar's one number for a whole build (0 to 1), moving all the
 * time. Each phase gets a share of the bar by how long it usually takes. In a
 * phase the bar moves with the time spent, or with the work done when that's
 * further, and slows down as it nears the phase's end, so it only gets there
 * when the phase does. When the phase can tell its work done, the time spent
 * leads it by LEAD at most: a device much slower than the usual times (an
 * iPhone compiling) sees the work, not a bar parked near the phase's end. A device slower than the usual times stretches the
 * phases still to come by as much (downloads aside). It never moves back.
 *
 * build.ts makes one per build, moves it on with `enter` as each phase starts,
 * and reads `at` for the bar.
 */
export function progressBar<P extends string>(
  phases: readonly Phase<P>[],
  now = () => performance.now() / 1000,
) {
  const total = phases.reduce((s, p) => s + p.secs, 0);
  let current = 0;
  let started = now();
  let planned = 0; // the usual time of the phases done (s)
  // how much longer than usual the device's phases took (downloads aside)
  let spent = 0;
  let usual = 0;
  let scale = 1;
  let shown = 0;
  return {
    /** The phase the build is in. */
    get phase(): P {
      return (phases[current] as Phase<P>).name;
    },
    /** The build is now in phase `name` (the ones before it are done). An earlier or the same phase changes nothing. */
    enter(name: P) {
      const i = phases.findIndex((p) => p.name === name);
      if (i <= current) return;
      const t = now();
      const p = phases[current] as Phase<P>;
      if (!p.download) {
        spent += t - started;
        usual += phases.slice(current, i).reduce((s, q) => s + q.secs, 0);
        scale = Math.max(1, spent / usual);
      }
      for (; current < i; current++) planned += (phases[current] as Phase<P>).secs;
      started = t;
    },
    /** How far the build is (0 to 1). @param work how much of this phase is done (0 to 1), when it can tell */
    at(work?: number): number {
      const p = phases[current] as Phase<P>;
      const timed = ease((now() - started) / (p.secs * scale));
      const lead = work === undefined ? timed : Math.min(timed, work + LEAD);
      // (a phase of 0 s, say a wait that's usually over, has no share of the bar to move through)
      const f = p.secs ? Math.min(1, Math.max(work ?? 0, lead)) : 0;
      shown = Math.max(shown, (planned + p.secs * f) / total);
      return shown;
    },
  };
}

/** How far the time spent may lead the work done in a phase that can tell it (share of the phase). */
export const LEAD = 0.1;

/** Time spent over the time expected -> share of the phase done: steady up to 80%, then ever slower toward 100%. */
export const ease = (t: number) => (t < 0.8 ? t : 1 - 0.2 * Math.exp((0.8 - t) / 0.2));
