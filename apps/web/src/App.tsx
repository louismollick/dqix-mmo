import { SignIn, useAuth } from "@clerk/clerk-react";
import { useEffect, useRef, useState } from "react";
import { type BuildProgress, type GameBuild, loadGame } from "./game/build";
import { persist, readBlob, readFile, writeFile } from "./storage";
import { Building } from "./ui/Building";
import { GameView } from "./ui/GameView";
import { RomPicker } from "./ui/RomPicker";
import { onVisitRequest } from "./visit/launch";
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
 * once, build the game from it (first visit only), then play. `accounts` is false when no Clerk key is configured.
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

function Flow({ token }: { token: () => Promise<string | null> }) {
  const [step, setStep] = useState<Step>({ s: "loading" });
  const started = useRef(false);

  const load = async () => {
    const rom = await readBlob("rom.nds");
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

  // A Visit asked for from the app (visit/launch.ts): leave the game, join it.
  useEffect(
    () =>
      onVisitRequest(async (params) => {
        const rom = await readBlob("rom.nds");
        if (!rom) return setStep({ s: "need-rom" });
        const build = await loadGame(rom, (progress) => setStep({ s: "building", progress }));
        setStep({ s: "visit", params, rom, save: await readFile("dqix.sav"), build });
      }),
    [],
  );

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
            await persist();
            await writeFile("rom.nds", rom);
            await load();
          }}
        />
      );
    case "building":
      return <Building progress={step.progress} />;
    case "failed":
      return (
        <div className="center">
          <p className="error">{step.reason}</p>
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
          onExit={() => {
            // Back to the game, with the save the Visit wrote (and without ?visit=).
            history.replaceState(null, "", location.pathname);
            load();
          }}
        />
      ) : (
        <div className="center">
          <p className="error">A Visit needs your save: play and save once first.</p>
        </div>
      );
  }
}
