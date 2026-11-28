import type { BuildProgress } from "../game/build";

/** The first visit's build of the game from the ROM: what it's doing, and a bar. */
export function Building({ progress }: { progress: BuildProgress }) {
  return (
    <div className="center">
      <div className="stack">
        <p>{progress.text}</p>
        <div className="bar">
          <div style={{ width: `${Math.round(progress.done * 100)}%` }} />
        </div>
      </div>
    </div>
  );
}
