import { useRef, useSyncExternalStore } from "react";
import { Command } from "../ui/kit";

const KEY = "dqix.yomitan";
const listeners = new Set<() => void>();
function stored() {
  try {
    return localStorage.getItem(KEY) ?? "";
  } catch {
    return "";
  }
}
// Keep the install alive when the player dismisses Controls. The worker and
// dictionary code aren't loaded just by opening this panel.
function installation(value: string) {
  const partial = value === "partial",
    removing = value === "removing";
  const revision = value.includes("|") ? value.slice(0, value.indexOf("|")) : "";
  return {
    value,
    installed: revision ? value.slice(revision.length + 1) : value === "ready" ? "ready" : "",
    revision,
    partial,
    removing,
  };
}
let state = { ...installation(stored()), busy: "", error: "" };
function update(changes: Partial<typeof state>) {
  state = { ...state, ...changes };
  for (const fn of listeners) fn();
}
window.addEventListener("storage", (e) => {
  if (e.key === KEY || e.key === null) update({ ...installation(stored()), error: "" });
});

// A card must finish against the settings shown when the panel opened.
// All tabs take this lock before changing settings or adding a card.
export function withSettings<T>(value: string, run: () => Promise<T>) {
  return navigator.locks.request(KEY, async () => {
    if (stored() !== value) throw new Error("Dictionary settings changed. Please try again.");
    return run();
  });
}

function subscribe(fn: () => void) {
  listeners.add(fn);
  return () => {
    listeners.delete(fn);
  };
}
export const useDictionary = () => useSyncExternalStore(subscribe, () => state);

async function change(action: "install" | "remove" | File) {
  if (state.busy) return;
  update({ busy: "…", error: "" });
  try {
    await withSettings(state.value, async () => {
      const dict = await import("./dictionary");
      if (typeof action === "string") {
        // A killed tab or full disk may leave just the first few dictionaries.
        const pending = action === "remove" ? "removing" : "partial";
        localStorage.setItem(KEY, pending);
        update(installation(pending));
      }
      let installed = "";
      if (action === "install") {
        await dict.install((busy) => update({ busy }));
        installed = "ready";
      } else if (action === "remove") await dict.remove();
      else {
        if (action.size > 8 << 20) throw new Error("Settings file too large.");
        const { server, deck, revision } = await dict.importAnki(JSON.parse(await action.text()));
        installed = `${revision}|${deck} · ${server}`;
      }
      localStorage.setItem(KEY, installed);
      update(installation(installed));
    });
  } catch (e) {
    update({
      error: e instanceof SyntaxError ? "Invalid JSON" : e instanceof Error ? e.message : "Try again",
    });
  } finally {
    update({ busy: "" });
  }
}
export function DictionarySettings() {
  const input = useRef<HTMLInputElement>(null);
  const { installed, partial, removing, busy, error } = useDictionary();
  return (
    <>
      <tr>
        <td className="pr-3 pt-1 font-bold align-top">Yomitan</td>
        <td colSpan={2} className="px-2 pt-1">
          <div className="sword-space flex flex-wrap items-center gap-x-6">
            {removing && !busy ? (
              <Command onClick={() => void change("remove")}>Finish removal</Command>
            ) : (
              busy ||
              (installed ? (
                <span className="text-mate">4 dictionaries installed</span>
              ) : (
                <Command className="!whitespace-normal text-left" onClick={() => void change("install")}>
                  {partial
                    ? "Resume download"
                    : "Download Yomitan + 4 dictionaries (46 MB, ~350 MB installed)"}
                </Command>
              ))
            )}
            {!busy && (installed || partial) && (
              <Command
                onClick={() => {
                  if (confirm("Remove Yomitan, its dictionaries and Anki settings from this browser?"))
                    void change("remove");
                }}
              >
                Remove
              </Command>
            )}
            {error && (
              <span role="alert" className="max-w-72 break-words text-ko">
                {error}
              </span>
            )}
          </div>
        </td>
      </tr>
      {installed && (
        <tr>
          <td className="pr-3 pt-1 font-bold align-top">AnkiConnect</td>
          <td colSpan={2} className="px-2 pt-1">
            <div className="sword-space flex flex-wrap items-center gap-x-6">
              {installed !== "ready" && <span className="max-w-64 break-words">{installed}</span>}
              <input
                ref={input}
                hidden
                type="file"
                accept=".json,application/json"
                onChange={(event) => {
                  const file = event.target.files?.[0];
                  event.target.value = "";
                  if (file) void change(file);
                }}
              />
              <Command disabled={!!busy} onClick={() => input.current?.click()}>
                {installed !== "ready" ? "Replace file" : "Import Yomitan settings (.json)"}
              </Command>
            </div>
          </td>
        </tr>
      )}
    </>
  );
}
