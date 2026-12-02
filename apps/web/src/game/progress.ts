/** One of a build's phases and how long it usually takes (s, on a desktop). */
export interface Phase<P extends string> {
  name: P;
  secs: number;
}

/**
 * The loading bar's one number for a whole build (0 to 1), moving all the
 * time. Each phase gets a share of the bar by how long it usually takes. In a
 * phase the bar moves with the time spent, or with the work done when that's
 * further, and slows down as it nears the phase's end, so it only gets there
 * when the phase does. A device slower than the usual times stretches the
 * phases still to come by as much. It never moves back.
 *
 * build.ts makes one per build, moves it on with `enter` as each phase starts,
 * and reads `at` for the bar.
 */
export function progressBar<P extends string>(
  phases: readonly Phase<P>[],
  now = () => performance.now() / 1000,
) {
  const total = phases.reduce((s, p) => s + p.secs, 0);
  const t0 = now();
  let current = 0;
  let started = t0;
  let planned = 0; // the usual time of the phases done (s)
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
      for (; current < i; current++) planned += (phases[current] as Phase<P>).secs;
      started = now();
      scale = Math.max(1, (started - t0) / planned);
    },
    /** How far the build is (0 to 1). @param work how much of this phase is done (0 to 1), when it can tell */
    at(work = 0): number {
      const p = phases[current] as Phase<P>;
      const f = Math.min(1, Math.max(work, ease((now() - started) / (p.secs * scale))));
      shown = Math.max(shown, (planned + p.secs * f) / total);
      return shown;
    },
  };
}

/** Time spent over the time expected -> share of the phase done: steady up to 80%, then ever slower toward 100%. */
export const ease = (t: number) => (t < 0.8 ? t : 1 - 0.2 * Math.exp((0.8 - t) / 0.2));
