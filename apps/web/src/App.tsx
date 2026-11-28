import { SignIn, useAuth } from "@clerk/clerk-react";
import { useEffect, useState } from "react";
import { type GameBuild, loadGameBuild } from "./game/build";
import { persist, readFile, writeFile } from "./storage";
import { GameView } from "./ui/GameView";
import { RomPicker } from "./ui/RomPicker";

type Step =
  | { s: "loading" }
  | { s: "need-rom" }
  | { s: "need-build"; reason: string }
  | { s: "ready"; rom: Uint8Array; save: Uint8Array | null; build: GameBuild };

/**
 * The whole flow: sign in (when the server has accounts), bring your ROM
 * once, then play. `accounts` is false when no Clerk key is configured.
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
        <SignIn />
      </div>
    );
  return <Flow token={() => getToken()} />;
}

function Flow({ token }: { token: () => Promise<string | null> }) {
  const [step, setStep] = useState<Step>({ s: "loading" });

  const load = async () => {
    const rom = await readFile("rom.nds");
    if (!rom) return setStep({ s: "need-rom" });
    const build = await loadGameBuild();
    if (!build.ok) return setStep({ s: "need-build", reason: build.reason });
    setStep({ s: "ready", rom, save: await readFile("dqix.sav"), build: build.build });
  };

  useEffect(() => {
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
    case "need-build":
      return (
        <div className="center">
          <p className="error">{step.reason}</p>
        </div>
      );
    case "ready":
      return <GameView rom={step.rom} save={step.save} build={step.build} token={token} />;
  }
}
