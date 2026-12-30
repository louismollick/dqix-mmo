import type { Rom } from "@dqix/rom/rom";
import { SoundClock } from "@dqix/sound/clock";
import { Loader } from "@dqix/sound/load";
import { jingleDelay } from "./music.ts";

// Measure the sequence on the same silent driver as the original. Only the
// remaining time belongs to a suspended event. One script tick spans two frames.
export function jingleClock(rom: Rom) {
  const loader = new Loader(rom, false);
  const lengths = new Map<number, number>();
  return (id: number, queued: boolean, playing = false) => {
    let ticks = lengths.get(id);
    if (ticks === undefined) {
      const clock = new SoundClock(loader);
      clock.receive({ type: "start", archive: "bgm", ...loader.archive("bgm").song(id) });
      ticks = 0;
      while (clock.playing) {
        if (++ticks > 12000) throw Error("Event jingle never ended");
        clock.frame();
        clock.frame();
      }
      lengths.set(id, ticks);
    }
    // QueueJingle starts on the next manager pass. UpdateJingle holds its
    // busy flag for another 500 ms after the last sound driver update.
    return queued ? ticks + jingleDelay(playing) + 2 + Math.ceil(500 / 33) : ticks;
  };
}
