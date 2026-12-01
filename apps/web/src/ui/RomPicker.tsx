import { useState } from "react";
import { readRom } from "../rom";
import { Cursor, PAGE } from "./kit";

/** Asks for the player's ROM once; it stays in this browser only. */
export function RomPicker({ onRom }: { onRom: (rom: Blob) => void }) {
  const [error, setError] = useState<string | null>(null);
  const [over, setOver] = useState(false);

  const take = async (file: File | undefined) => {
    if (!file) return;
    setError(null);
    const r = await readRom(file);
    if (r.ok) onRom(r.rom);
    else setError(r.reason);
  };

  return (
    <div className={`${PAGE} grid place-items-center p-4`}>
      <div className="flex w-[min(460px,100%)] flex-col items-center gap-4">
        <h1 className="font-serif text-[clamp(26px,4vw,36px)] font-bold">DQIX MMO</h1>
        <label
          className={`win group flex w-full cursor-pointer items-center justify-center gap-1 px-4 py-8 text-center ${over ? "border-gold" : ""}`}
          onDragOver={(e) => {
            e.preventDefault();
            setOver(true);
          }}
          onDragLeave={() => setOver(false)}
          onDrop={(e) => {
            e.preventDefault();
            setOver(false);
            take(e.dataTransfer.files[0]);
          }}
        >
          <Cursor shown={over} className="group-hover:visible" />
          Drop your ROM (.nds or .zip), or click to choose it
          <input type="file" accept=".nds,.zip" hidden onChange={(e) => take(e.target.files?.[0])} />
        </label>
        <p className="text-center text-grey">It stays in this browser. Nothing from the game is uploaded.</p>
        {error && <p className="error text-center text-ko">{error}</p>}
      </div>
    </div>
  );
}
