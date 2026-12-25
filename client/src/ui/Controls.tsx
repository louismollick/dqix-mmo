import { useLayoutEffect, useRef, useSyncExternalStore } from "react";
import { BINDINGS, type DsButton } from "../game/input.ts";
import { touchMode } from "../game/touch.ts";
import { NameTab } from "./kit.tsx";
import { Sword } from "./Sword.tsx";

/**
 * The Controls panel's rows. Rows with `buttons` read their keys and
 * controller buttons from BINDINGS (`join` glues one key of each button, so
 * the four directions read "WASD"); the others are the page's own controls.
 */
const ROWS: { does: string; buttons?: DsButton[]; join?: string; stick?: string; keys?: string }[] = [
  { does: "Walk, move the cursor", buttons: ["up", "left", "down", "right"], join: "", stick: "left stick" },
  { does: "Talk, confirm", buttons: ["a"] },
  { does: "Cancel", buttons: ["b"] },
  { does: "Menu, skip an opening scene", buttons: ["x"] },
  { does: "Map, the story so far", buttons: ["y"] },
  { does: "Turn the camera (both: reset)", buttons: ["l", "r"], join: " / ", stick: "right stick" },
  { does: "Touch the screen", keys: "Left click" },
  { does: "Chat", keys: "T" },
  { does: "Whisper", keys: "/w Name text" },
  { does: "Ask to visit, invite to yours", keys: "/visit Name, /invite Name" },
  { does: "Show or hide the minimap", keys: "N" },
  { does: "Controls", keys: "?" },
];

const ARROWS: Record<string, string> = { ArrowUp: "↑", ArrowLeft: "←", ArrowDown: "↓", ArrowRight: "→" };
const keyName = (code: string) => ARROWS[code] ?? (code === "Escape" ? "Esc" : code.replace(/^Key/, ""));
/** The standard mapping's buttons, by their Xbox names. */
const PAD_NAMES: Record<number, string> = {
  0: "A",
  1: "B",
  2: "X",
  3: "Y",
  4: "LB",
  5: "RB",
  8: "View",
  9: "Menu",
};
const padName = (i: number) => (i >= 12 && i <= 15 ? "D-pad" : (PAD_NAMES[i] ?? `Button ${i}`));

function keysText({ buttons, join = " / ", keys }: (typeof ROWS)[number]): string {
  if (!buttons) return keys ?? "";
  const slots = Math.max(...buttons.map((b) => BINDINGS[b].keys.length));
  return Array.from({ length: slots }, (_, s) =>
    buttons.map((b) => keyName(BINDINGS[b].keys[s] ?? "")).join(join),
  ).join(", ");
}

function padText({ buttons, stick }: (typeof ROWS)[number]): string {
  if (!buttons) return "";
  return [[...new Set(buttons.map((b) => padName(BINDINGS[b].pad)))].join(" / "), stick]
    .filter(Boolean)
    .join(", ");
}

export const languages = ["English", "Français", "Deutsch", "Italiano", "Español"];

type Props = {
  language: number;
  setLanguage: (language: number) => void;
  classic: boolean;
  saver: boolean;
  setClassic: (enabled: boolean) => void;
  setSaver: (enabled: boolean) => void;
  close: () => void;
  exit: () => void;
};

function Choices({
  label,
  names,
  current,
  choose,
}: {
  label: string;
  names: string[];
  current: number;
  choose: (value: number) => void;
}) {
  return (
    <tr>
      <td className="pr-3 font-bold">{label}</td>
      <td colSpan={2} className="px-2">
        <div className="choices sword-space">
          {names.map((name, i) => (
            <button
              type="button"
              key={name}
              aria-pressed={i === current}
              className={`choice min-h-6 pointer-coarse:min-h-10 ${i === current ? "on" : "text-grey hover:text-white"}`}
              onClick={() => choose(i)}
            >
              {i === current && <Sword menu />}
              {name}
            </button>
          ))}
        </div>
      </td>
    </tr>
  );
}

export function Controls({
  language,
  setLanguage,
  classic,
  saver,
  setClassic,
  setSaver,
  exit,
  close,
}: Props) {
  const panel = useRef<HTMLDialogElement>(null);
  const touch = useSyncExternalStore(touchMode.subscribe, touchMode.get);
  useLayoutEffect(() => {
    const dialog = panel.current;
    dialog?.showModal();
    return () => dialog?.close();
  }, []);
  return (
    <dialog
      ref={panel}
      aria-label="Controls"
      onCancel={close}
      className="fixed inset-0 h-dvh max-h-none w-screen max-w-none bg-transparent text-white backdrop:bg-black/60"
    >
      <div
        className="turns grid h-full touch-pan-y place-items-center overflow-auto overscroll-none p-4"
        onPointerDown={(e) => {
          if (e.target === e.currentTarget) close();
        }}
      >
        <div className="win relative mt-[19px] max-w-full bg-fill-solid! px-4 pt-4 pb-2">
          <NameTab>Controls</NameTab>
          <table className="controls border-collapse text-[clamp(13px,0.8vw,16px)]">
            {!touch && (
              <>
                <thead>
                  <tr className="text-left text-grey">
                    <th />
                    <th className="px-2 pb-1 font-bold">Keyboard</th>
                    <th className="px-2 pb-1 font-bold">Controller</th>
                  </tr>
                </thead>
                <tbody>
                  {ROWS.map((r) => (
                    <tr key={r.does}>
                      <td className="py-0.5 pr-3 font-bold">{r.does}</td>
                      <td className="px-2 py-0.5">{keysText(r)}</td>
                      <td className="px-2 py-0.5">{padText(r)}</td>
                    </tr>
                  ))}
                </tbody>
              </>
            )}
            <tfoot className={touch ? "" : "border-t-2 border-white/20"}>
              <Choices
                label="Display"
                names={["Enhanced", "Classic"]}
                current={Number(classic)}
                choose={(i) => setClassic(i === 1)}
              />
              <Choices
                label="Battery saver"
                names={["Off", "On"]}
                current={Number(saver)}
                choose={(i) => setSaver(i === 1)}
              />
              <Choices
                label="New game language"
                names={languages}
                current={language - 1}
                choose={(i) => setLanguage(i + 1)}
              />
            </tfoot>
          </table>
          <div className="mt-2 flex justify-between gap-6 border-t-2 border-white/20 pt-1 text-sm font-bold">
            <button type="button" className="min-h-9 hover:text-gold" onClick={exit}>
              Your Heroes
            </button>
            <button type="button" className="min-h-9 hover:text-gold" onClick={close}>
              Close
            </button>
          </div>
        </div>
      </div>
    </dialog>
  );
}
