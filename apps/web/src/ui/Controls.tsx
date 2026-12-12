import { useEffect, useRef, useState, useSyncExternalStore } from "react";
import { createPortal } from "react-dom";
import type { DisplayMode } from "../display";
import { BINDINGS, type DsButton } from "../game/input";
import { touchMode } from "../game/touch";
import {
  type LanguageChoice,
  languageFiles,
  languageName,
  loadLanguage,
  NATIVE_LANGUAGES,
  saveLanguage,
  storeLanguageFile,
} from "../language";
import { canSendFeedback } from "../report";
import { batterySaver } from "../saver";
import { Feedback } from "./Feedback";
import { Cursor, NameTab } from "./kit";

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

/** Opens or closes the Controls panel (the chat box's ? button: no keyboard on a phone). */
export const toggleControls = () => dispatchEvent(new Event(TOGGLE));
const TOGGLE = "dqix-controls";

/**
 * The Controls panel over the game: what every key and controller button
 * does (not on a touch screen: its buttons say), the display setting
 * (Classic: the DS's own picture; Enhanced: sharp 3D, widescreen), the
 * battery saver (saver.ts), the language (for the next start) and Send feedback, so nothing of ours sits
 * over the game for them.
 * ? (or the chat box's ? button) opens and closes it; Esc and a click
 * outside close it. Over the whole screen, outside the game's page: on a
 * phone held upright it turns with that page (styles.css .turns).
 * @param display the setting as the game runs now, and how to change it (none on a Visit: it keeps the one it started with)
 * @param language the language the game started with (none on a Visit)
 */
export function Controls({
  display,
  language,
}: {
  display?: { mode: DisplayMode; set: (mode: DisplayMode) => void };
  language?: LanguageChoice;
}) {
  const [open, setOpen] = useState(false);
  const touch = useSyncExternalStore(touchMode.subscribe, touchMode.get);
  useEffect(() => {
    const toggle = () => setOpen((o) => !o);
    addEventListener(TOGGLE, toggle);
    return () => removeEventListener(TOGGLE, toggle);
  }, []);
  useEffect(() => {
    // Capture, before the game's keys (game/input.ts): while the panel is open no key reaches the
    // game behind it, and the Esc that closes it isn't Cancel. Browser shortcuts pass.
    const key = (e: KeyboardEvent) => {
      // Typing (chat, feedback) is theirs, but for the Esc that closes the panel
      const typing = e.target instanceof HTMLInputElement || e.target instanceof HTMLTextAreaElement;
      if (typing && e.key !== "Escape") return;
      if (e.ctrlKey || e.metaKey || e.altKey) return;
      if (e.key === "?") {
        if (!e.repeat) setOpen((o) => !o);
      } else if (!open) return;
      else if (e.key === "Escape" && !e.repeat) setOpen(false);
      // (Tab, Enter and Space still move through and press the panel's buttons: Send feedback)
      if (!["Tab", "Enter", " "].includes(e.key)) e.preventDefault();
      e.stopPropagation();
    };
    addEventListener("keydown", key, true);
    return () => removeEventListener("keydown", key, true);
  }, [open]);
  if (!open) return null;
  return createPortal(
    // biome-ignore lint/a11y/noStaticElementInteractions: a click outside the panel closes it; Esc does too
    // biome-ignore lint/a11y/useKeyWithClickEvents: Esc (above)
    <div
      className="controls-backdrop turns fixed inset-0 z-40 grid touch-pan-y place-items-center overscroll-none overflow-auto bg-black/60 p-4"
      onClick={(e) => e.target === e.currentTarget && setOpen(false)}
    >
      <div className="win relative mt-[19px] max-w-full bg-fill-solid px-4 pt-4 pb-3">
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
          {(display || language) && (
            <tfoot className={touch ? "" : "border-t-2 border-white/20"}>
              {display && (
                <tr>
                  <td className={`pr-3 font-bold ${touch ? "" : "pt-2"}`}>Display</td>
                  <td colSpan={2} className={`px-2 ${touch ? "" : "pt-2"}`}>
                    <div className="flex flex-wrap items-center gap-x-4">
                      {(["enhanced", "classic"] as const).map((m) => (
                        <button
                          key={m}
                          type="button"
                          className={`flex items-center gap-1 ${display.mode === m ? "on" : "text-grey hover:text-white"}`}
                          aria-pressed={display.mode === m}
                          onClick={() => display.set(m)}
                        >
                          <Cursor shown={display.mode === m} />
                          {m === "enhanced" ? "Enhanced" : "Classic"}
                        </button>
                      ))}
                    </div>
                  </td>
                </tr>
              )}
              {display && <SaverRow />}
              {language && <LanguageRow started={language} />}
            </tfoot>
          )}
        </table>
        {canSendFeedback && (
          <div className="mt-2 border-t-2 border-white/20 pt-2">
            <Feedback />
          </div>
        )}
      </div>
    </div>,
    document.body,
  );
}

/** The Battery saver row (saver.ts): Off or On, from the next frame. */
function SaverRow() {
  const on = useSyncExternalStore(batterySaver.subscribe, batterySaver.get);
  return (
    <tr>
      <td className="pr-3 font-bold">Battery saver</td>
      <td colSpan={2} className="px-2">
        <div className="flex flex-wrap items-center gap-x-4">
          {([false, true] as const).map((v) => (
            <button
              key={String(v)}
              type="button"
              className={`flex items-center gap-1 ${on === v ? "on" : "text-grey hover:text-white"}`}
              aria-pressed={on === v}
              onClick={() => batterySaver.set(v)}
            >
              <Cursor shown={on === v} />
              {v ? "On" : "Off"}
            </button>
          ))}
        </div>
      </td>
    </tr>
  );
}

/**
 * The Language row: the ROM's own languages, the language files loaded in
 * this browser, and a button to load one. The choice is stored at once and
 * applies the next time the game starts (`started`: the one it runs in now),
 * or now with Restart now (the page again).
 */
function LanguageRow({ started }: { started: LanguageChoice }) {
  const [chosen, setChosen] = useState(loadLanguage);
  const [files, setFiles] = useState<LanguageChoice[]>([]);
  const [error, setError] = useState<string | null>(null);
  const picker = useRef<HTMLInputElement>(null);
  useEffect(() => {
    void languageFiles().then(setFiles);
  }, []);
  const choose = (c: LanguageChoice) => {
    saveLanguage(c);
    setChosen(c);
    setError(null);
  };
  const load = async (file: File) => {
    try {
      const c = await storeLanguageFile(file);
      setFiles(await languageFiles());
      choose(c);
    } catch (e) {
      setError(e instanceof Error ? e.message : String(e));
    }
  };
  const choices: LanguageChoice[] = [...NATIVE_LANGUAGES.map((l) => l.code), ...files];
  return (
    <tr>
      <td className="pt-1 pr-3 align-top font-bold">Language</td>
      <td colSpan={2} className="px-2 pt-1">
        <div className="flex flex-wrap items-center gap-x-4">
          {choices.map((c) => (
            <button
              key={c}
              type="button"
              className={`flex items-center gap-1 ${chosen === c ? "on" : "text-grey hover:text-white"}`}
              aria-pressed={chosen === c}
              onClick={() => choose(c)}
            >
              <Cursor shown={chosen === c} />
              {languageName(c)}
            </button>
          ))}
          <button
            type="button"
            className="text-grey hover:text-white"
            onClick={() => picker.current?.click()}
          >
            Load a language file
          </button>
          <input
            ref={picker}
            type="file"
            accept=".txt,text/plain"
            hidden
            onChange={(e) => {
              const file = e.target.files?.[0];
              e.target.value = ""; // (the same file again is a change too)
              if (file) void load(file);
            }}
          />
        </div>
        {error ? (
          <p className="text-ko">{error}</p>
        ) : (
          chosen !== started && (
            // The page again: the game starts over in the chosen language (a Hero's from their last save: ?hero=)
            <p className="flex flex-wrap items-center gap-x-4 text-grey">
              Applies the next time the game starts.
              <span>
                <button type="button" className="text-white" onClick={() => location.reload()}>
                  Restart now
                </button>{" "}
                (from your last save)
              </span>
            </p>
          )
        )}
      </td>
    </tr>
  );
}
