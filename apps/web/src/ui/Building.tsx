import type { BuildProgress } from "../game/build";
import { PAGE } from "./kit";

/** The first visit's build of the game from the ROM: what it's doing, and a bar. */
export function Building({ progress }: { progress: BuildProgress }) {
  return (
    <div className={`${PAGE} grid place-items-center p-4`}>
      <div className="win w-[min(420px,100%)] px-5 py-4">
        <p className="mb-3 font-serif font-medium">{progress.text}</p>
        <div className="h-1.5 rounded-sm bg-white/15">
          <div
            className="h-full rounded-sm bg-gold transition-[width] duration-300"
            style={{ width: `${Math.round(progress.done * 100)}%` }}
          />
        </div>
      </div>
    </div>
  );
}
