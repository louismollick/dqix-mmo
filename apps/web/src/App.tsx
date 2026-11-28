import { SignIn, useAuth } from "@clerk/clerk-react";
import { useEffect, useRef, useState } from "react";
import { type BuildProgress, type GameBuild, loadGame } from "./game/build";
import { SUPPORTED_ROM } from "./rom";
import { persist, readBlob, readFile, writeFile } from "./storage";
import { Building } from "./ui/Building";
import { GameView } from "./ui/GameView";
import { RomPicker } from "./ui/RomPicker";
import { type VisitParams, VisitView, visitFromUrl } from "./visit/VisitView";

type Step =
  | { s: "loading" }
  | { s: "need-rom" }
  | { s: "building"; progress: BuildProgress }
  | { s: "failed"; reason: string }
  | { s: "ready"; rom: Uint8Array; save: Uint8Array | null; build: GameBuild }
  | { s: "visit"; params: VisitParams; rom: Blob; save: Uint8Array | null; build: GameBuild };

/**
 * The whole flow: sign in (when the server has accounts), bring your ROM
 * once, build the game from it (first visit only), then play. A Visit is
 * its own page (?visit=..., visitFromUrl): the Home World and a Visit never
 * run in one page. `accounts` is false when no Clerk key is configured.
 */
export function App({ accounts }: { accounts: boolean }) {
  return accounts ? <WithAccount /> : <Flow token={async () => null} />;
}

function WithAccount() {
  const { isLoaded, isSignedIn, getToken } = useAuth();
  if (!isLoaded) return null;
  if (!isSignedIn)
    return (
      <div className="center">
        {/* Redirects, never popups: cross-origin isolation (COOP) cuts a popup off from this page. */}
        <SignIn oauthFlow="redirect" />
      </div>
    );
  return <Flow token={() => getToken()} />;
}

/** The ROM stored on an earlier visit, unless it didn't store whole. */
async function storedRom(): Promise<Blob | null> {
  const rom = await readBlob("rom.nds");
  return rom?.size === SUPPORTED_ROM.size ? rom : null;
}

function Flow({ token }: { token: () => Promise<string | null> }) {
  const [step, setStep] = useState<Step>({ s: "loading" });
  const started = useRef(false);

  /** @param picked the ROM just picked; otherwise the one stored on an earlier visit. */
  const load = async (picked?: Blob) => {
    const rom = picked ?? (await storedRom());
    if (!rom) return setStep({ s: "need-rom" });
    try {
      const build = await loadGame(rom, (progress) => setStep({ s: "building", progress }));
      const visit = visitFromUrl(location.search);
      if (visit) return setStep({ s: "visit", params: visit, rom, save: await readFile("dqix.sav"), build });
      const bytes = new Uint8Array(await rom.arrayBuffer());
      setStep({ s: "ready", rom: bytes, save: await readFile("dqix.sav"), build });
    } catch (e) {
      setStep({ s: "failed", reason: e instanceof Error ? e.message : String(e) });
    }
  };

  useEffect(() => {
    // once, even when StrictMode runs effects twice: a build is expensive
    if (started.current) return;
    started.current = true;
    load();
  }, []);

  switch (step.s) {
    case "loading":
      return null;
    case "need-rom":
      return (
        <RomPicker
          onRom={async (rom) => {
            // Build from the ROM in hand: storing it is only for next time, and iOS
            // has been seen to store it as an empty file without an error.
            await persist();
            await writeFile("rom.nds", rom).catch(() => {});
            await load(new Blob([rom]));
          }}
        />
      );
    case "building":
      return <Building progress={step.progress} />;
    case "failed":
      return (
        <div className="center">
          <div className="stack">
            <p className="error">{step.reason}</p>
            <button type="button" onClick={() => setStep({ s: "need-rom" })}>
              Choose your ROM again
            </button>
          </div>
        </div>
      );
    case "ready":
      return <GameView rom={step.rom} save={step.save} build={step.build} token={token} />;
    case "visit":
      return step.save ? (
        <VisitView
          key={step.params.code}
          params={step.params}
          rom={step.rom}
          save={step.save}
          build={step.build}
          token={token}
        />
      ) : (
        <div className="center">
          <div className="stack">
            <p className="error">A Visit needs your save: play and save once first.</p>
            <button type="button" onClick={() => location.replace("/")}>
              Back to your world
            </button>
          </div>
        </div>
      );
  }
}
