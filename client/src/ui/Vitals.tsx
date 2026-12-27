import type { PartyVitals } from "@dqix/wire/vitals";
import { useLayoutEffect, useRef, useState } from "react";
import type { Rect } from "../render/layout.ts";
import { Gauge } from "./kit.tsx";
import { Sword } from "./Sword.tsx";

type Props = {
  party: PartyVitals | null;
  hidden?: boolean;
  waitingLabel: string | undefined;
  onHero?: (e: React.MouseEvent) => void;
  /** Game windows relative to the game page, in CSS pixels before phone rotation. */
  windows?: readonly Rect[];
};

/** Enhanced party status, above the canvas and clear of the game's own windows. */
export function Vitals({ party, hidden, windows, onHero, waitingLabel }: Props) {
  const box = useRef<HTMLDivElement>(null);
  const [covered, setCovered] = useState(false);
  useLayoutEffect(() => {
    const el = box.current;
    if (!el || !windows?.length) {
      setCovered(false);
      return;
    }
    const { offsetLeft: x, offsetTop: y, offsetWidth: w, offsetHeight: h } = el;
    setCovered(windows.some((r) => x < r.x + r.w && r.x < x + w && y < r.y + r.h && r.y < y + h));
  }, [windows, party]);
  if (!party?.members.length) return null;
  return (
    <div
      ref={box}
      className={`hud-tl pointer-events-none absolute top-2 left-2 w-[min(clamp(176px,13vw,260px),var(--hud-side,260px))] text-[clamp(12px,0.72vw,15px)] transition-[opacity,visibility] duration-150 ${hidden || covered ? "off invisible opacity-0" : ""}`}
    >
      <div
        className={`win divide-y divide-white/15 py-1 pr-2.5 ${party.active >= 0 ? "menu-inset" : "pl-2.5"}`}
      >
        {party.members.map((m, i) => (
          <div key={m.id} className={`pc py-0.5 ${i === party.active ? "on" : ""}`}>
            <div className="flex items-center font-extrabold">
              {i === party.active && <Sword menu />}
              {m.hero && onHero ? (
                <button
                  type="button"
                  className="pointer-events-auto truncate hover:text-gold"
                  onClick={onHero}
                >
                  {m.name}
                </button>
              ) : (
                <span className="truncate">{m.name}</span>
              )}
              {party.waiting && (party.waiting.mask & (1 << m.id)) !== 0 ? (
                <span className="ml-auto pl-2 whitespace-nowrap text-gold">{waitingLabel}</span>
              ) : (
                <span className="ml-auto pl-2 whitespace-nowrap text-grey">Lv {m.level}</span>
              )}
            </div>
            <div className="grid grid-cols-2 gap-x-2.5 text-[0.93em] font-bold">
              <div>
                <Gauge now={m.hp} max={m.hpMax} tone="bg-hp" />
                <span className={m.hp === 0 ? "text-ko" : m.hp < m.hpMax / 4 ? "text-low" : ""}>
                  HP {m.hp}
                </span>
              </div>
              <div>
                <Gauge now={m.mp} max={m.mpMax} tone="bg-mp" />
                <span>MP {m.mp}</span>
              </div>
            </div>
          </div>
        ))}
      </div>
    </div>
  );
}
