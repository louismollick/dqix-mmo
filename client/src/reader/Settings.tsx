import { useSyncExternalStore } from "react";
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
  return { installed: value === "partial" ? "" : value, partial: value === "partial" };
}
let state = { ...installation(stored()), busy: "", error: "" };
function update(changes: Partial<typeof state>) {
  state = { ...state, ...changes };
  for (const fn of listeners) fn();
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
    const dict = await import("./dictionary");
    if (typeof action === "string") {
      // A killed tab or full disk may leave just the first few dictionaries.
      localStorage.setItem(KEY, "partial");
      update(installation("partial"));
    }
    let installed = "";
    if (action === "install") {
      await dict.install((busy) => update({ busy }));
      installed = "ready";
    } else if (action === "remove") await dict.remove();
    else {
      if (action.size > 8 << 20) throw new Error("Settings file too large.");
      const { server, deck } = await dict.importAnki(JSON.parse(await action.text()));
      installed = `${deck} · ${server}`;
    }
    localStorage.setItem(KEY, installed);
    update(installation(installed));
  } catch (e) {
    update({
      error: e instanceof SyntaxError ? "Invalid JSON" : e instanceof Error ? e.message : "Try again",
    });
  } finally {
    update({ busy: "" });
  }
}
function selectFile() {
  const input = document.createElement("input");
  input.type = "file";
  input.accept = ".json,application/json";
  input.onchange = () => {
    const file = input.files?.[0];
    if (file) void change(file);
  };
  input.click();
}
export function DictionarySettings() {
  const { installed, partial, busy, error } = useDictionary();
  return (
    <>
      <tr>
        <td className="pr-3 pt-1 font-bold align-top">Yomitan</td>
        <td colSpan={2} className="px-2 pt-1">
          <div className="sword-space flex flex-wrap items-center gap-x-6">
            {busy ||
              (installed ? (
                <span className="text-mate">4 dictionaries installed</span>
              ) : (
                <Command className="!whitespace-normal text-left" onClick={() => void change("install")}>
                  {partial
                    ? "Resume download"
                    : "Download Yomitan + 4 dictionaries (46 MB, ~350 MB installed)"}
                </Command>
              ))}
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
              <Command disabled={!!busy} onClick={selectFile}>
                {installed !== "ready" ? "Replace file" : "Import Yomitan settings (.json)"}
              </Command>
            </div>
          </td>
        </tr>
      )}
    </>
  );
}
