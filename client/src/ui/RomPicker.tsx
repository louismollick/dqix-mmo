import { type ReactNode, useEffect, useEffectEvent, useRef, useState } from "react";
import { readRom } from "../rom";
import map from "./landing/map.svg";
import { Sword } from "./Sword";
import "../styles.css";
import "@fontsource/bree-serif/latin-400.css";
import "./landing/home.css";

export { storedRom } from "../rom";

export const DISCORD = "https://discord.gg/TEcjyS5tc";
export const GITHUB = "https://github.com/louismollick/dqix-mmo";
/** A phone or tablet: no file to drop, only to choose. */
const TOUCH = globalThis.matchMedia?.("(pointer: coarse)").matches ?? false;

/**
 * The first visit's page: what DQIX MMO is, who's playing it right now, and
 * the ROM drop that starts it. Fits one laptop screen. The ROM is asked for once and stays in this browser.
 * A file dropped anywhere on the page counts (and lights the drop zone), so a
 * near miss doesn't make the browser download the ROM again.
 */
export function RomPicker({ onRom, signIn }: { onRom: (rom: Blob) => void; signIn?: ReactNode }) {
  const [error, setError] = useState<string | null>(null);
  const [over, setOver] = useState(false);
  const [checking, setChecking] = useState(false);

  const take = async (file: File | undefined) => {
    if (!file || checking) return;
    setError(null);
    setChecking(true);
    const r = await readRom(file).catch(() => ({
      ok: false as const,
      reason: "That file couldn't be read.",
    }));
    if (r.ok) {
      void navigator.storage?.persist?.().catch(() => {});
      return onRom(r.rom);
    }
    setChecking(false);
    setError(r.reason);
  };
  const takeDrop = useEffectEvent(take);

  useEffect(() => {
    const dragOver = (e: DragEvent) => {
      // only files: dragging text or an image within the page isn't a ROM
      if (!e.dataTransfer?.types.includes("Files")) return;
      e.preventDefault();
      setOver(true);
    };
    // relatedTarget is null only when the drag leaves the window
    const dragLeave = (e: DragEvent) => e.relatedTarget === null && setOver(false);
    const drop = (e: DragEvent) => {
      e.preventDefault();
      setOver(false);
      void takeDrop(e.dataTransfer?.files[0]);
    };
    window.addEventListener("dragover", dragOver);
    window.addEventListener("dragleave", dragLeave);
    window.addEventListener("drop", drop);
    return () => {
      window.removeEventListener("dragover", dragOver);
      window.removeEventListener("dragleave", dragLeave);
      window.removeEventListener("drop", drop);
    };
  }, []);

  const help = useRef<HTMLDialogElement>(null);
  return (
    <main className="landing">
      <nav className="flex items-center gap-5 font-extrabold">
        <Online />
        <button type="button" className="ml-auto" onClick={() => help.current?.showModal()}>
          How to play
        </button>
        {signIn}
      </nav>
      <Logo />
      <div className="field" aria-hidden="true">
        <div className="status win">
          <div className="flex justify-between">
            Lyra<span className="text-grey">Lv 91</span>
          </div>
          <div className="my-1 grid grid-cols-2 gap-2">
            <span className="h-1 bg-hp" />
            <span className="h-1 bg-mp" />
          </div>
          <div className="flex justify-between text-[.85em]">
            HP 481<span>MP 552</span>
          </div>
        </div>
        <img className="chart" src={map} alt="" />
      </div>
      <section className="launch">
        <p>Raid grottos with friends, right in your browser.</p>
        <div className="mx-auto w-full max-w-[376px]">
          {checking ? (
            <div className="bg-black/75 p-3 text-left" role="status">
              <div className="font-extrabold">Checking ROM</div>
              <div className="my-2 h-2 bg-white/20" />
              Keep this tab open.
            </div>
          ) : (
            <>
              <label className="flex min-h-[60px] cursor-pointer items-center justify-center gap-3 rounded-[5px] bg-white font-black text-black hover:bg-gold has-focus-visible:outline-2 has-focus-visible:outline-offset-4 has-focus-visible:outline-gold">
                <svg
                  aria-hidden
                  width="26"
                  height="26"
                  viewBox="0 0 24 24"
                  fill="none"
                  stroke="currentColor"
                  strokeWidth="2.4"
                  strokeLinejoin="round"
                >
                  <path d="M3 15v6h18v-6M12 17V3M5 10l7-7 7 7" />
                </svg>
                {over ? "Drop your ROM here" : "Choose your USA ROM"}
                <input
                  type="file"
                  accept=".nds,.zip"
                  className="sr-only"
                  onChange={(e) => void take(e.target.files?.[0])}
                />
              </label>
              <p role="alert" className="error mt-2 text-ko">
                {error}
              </p>
              {!error && (
                <p className="text-grey">
                  {over ? (
                    ".nds or .zip"
                  ) : (
                    <>{TOUCH ? "Your" : "Drop your"} .nds or .zip. It stays in your browser.</>
                  )}
                </p>
              )}
            </>
          )}
        </div>
      </section>
      <LandingFooter />
      <dialog
        ref={help}
        className="win m-auto w-[min(410px,92vw)] overflow-y-auto bg-fill-solid p-6 text-base text-white backdrop:bg-black/65"
      >
        <h2 className="mb-3 font-serif text-xl">How to play</h2>
        <b className="text-gold">Your DQIX ROM</b>
        <p className="mb-4">Choose a clean USA .nds or .zip in Chrome or Safari.</p>
        <b className="text-gold">Sign in</b>
        <p className="mb-4">Choose a Hero. Next time, this browser skips setup.</p>
        <b className="text-gold">Controls</b>
        <p className="mb-4">
          Walk with the arrows or WASD. Enter confirms, Escape cancels, Tab opens the menu and M shows the
          map. On a phone, use the on-screen controls.
        </p>
        <button type="button" className="font-extrabold" onClick={() => help.current?.close()}>
          Back
        </button>
      </dialog>
    </main>
  );
}

export function Logo() {
  return (
    <h1 className="wordmark flex items-center justify-center gap-[.2em] font-pixel font-bold leading-none text-white">
      <Sword />
      <span className="text-gold">DQIX</span> MMO
    </h1>
  );
}

export function LandingFooter() {
  const privacy = useRef<HTMLDialogElement>(null);
  return (
    <footer className="landing-footer flex flex-wrap items-center justify-center gap-x-5 text-grey">
      <span>Unofficial fan project</span>
      <a href={DISCORD} target="_blank" rel="noreferrer">
        Discord
      </a>
      <a href={GITHUB} target="_blank" rel="noreferrer">
        GitHub
      </a>
      <button type="button" onClick={() => privacy.current?.showModal()}>
        Privacy
      </button>
      <dialog
        ref={privacy}
        className="win m-auto w-[min(410px,92vw)] bg-fill-solid p-6 text-left text-base text-white backdrop:bg-black/65"
      >
        <h2 className="mb-3 font-serif text-xl">Privacy</h2>
        <p className="mb-4">Your ROM stays in this browser. You can remove it by clearing site data.</p>
        <p className="mb-4">
          The preview server stores your account, Heroes, saves, and the game state and controls needed to
          resume. Deleted Heroes stay in the preview database. A cookie keeps you signed in for seven days.
        </p>
        <p className="mb-4">
          At the Quester’s Rest, nearby players who can see and hear each other automatically swap guest
          cards. Your Hero’s name, appearance, title, greeting, records and first cleared treasure map can
          stay in another player’s save. Keep personal details out of your greeting.
        </p>
        <button type="button" className="font-extrabold" onClick={() => privacy.current?.close()}>
          Back
        </button>
      </dialog>
    </footer>
  );
}

function Online() {
  const [count, setCount] = useState(0);
  useEffect(() => {
    fetch("/api/online")
      .then(async (r) => {
        if (!r.ok) return;
        const { count }: { count: number } = await r.json();
        if (Number.isSafeInteger(count) && count > 0) setCount(count);
      })
      .catch(() => {});
  }, []);
  if (!count) return null;

  return (
    <span className="flex items-center gap-2">
      <span className="size-2 rounded-full bg-mate" />
      {count} online
    </span>
  );
}
