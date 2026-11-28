import { useState } from "react";
import { readRom } from "../rom";

/** Asks for the player's ROM once; it stays in this browser only. */
export function RomPicker({ onRom }: { onRom: (rom: Uint8Array<ArrayBuffer>) => void }) {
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
    <div className="center">
      <div className="stack">
        <h1>DQIX MMO</h1>
        <label
          className={over ? "drop over" : "drop"}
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
          Drop your ROM (.nds or .zip), or click to choose it
          <input type="file" accept=".nds,.zip" hidden onChange={(e) => take(e.target.files?.[0])} />
        </label>
        <p>It stays in this browser. Nothing from the game is uploaded.</p>
        {error && <p className="error">{error}</p>}
      </div>
    </div>
  );
}
