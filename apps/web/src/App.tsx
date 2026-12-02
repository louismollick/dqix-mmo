import { SignIn, useAuth } from "@clerk/clerk-react";
import { withoutQuickSave } from "@dqix-mmo/protocol/save";
import { type ReactNode, useEffect, useRef, useState } from "react";
import { type BuildProgress, type GameBuild, loadGame } from "./game/build";
import { type HeroSaver, openHero, type Saver } from "./net/heroes";
import { ShadowSaver } from "./net/shadow";
import { identify, report } from "./report";
import { SUPPORTED_ROM } from "./rom";
import { persist, readBlob, writeFile } from "./storage";
import { Building } from "./ui/Building";
import { Feedback } from "./ui/Feedback";
import { GameView } from "./ui/GameView";
import { Heroes } from "./ui/Heroes";
import { Command, Menu, PAGE } from "./ui/kit";
import { RomPicker } from "./ui/RomPicker";
import { type VisitParams, VisitView, visitFromUrl } from "./visit/VisitView";

type Step =
  | { s: "loading" }
  | { s: "unsupported" }
  | { s: "need-rom" }
  | { s: "building"; progress: BuildProgress }
  | { s: "failed"; reason: string }
  | { s: "heroes"; rom: Blob; build: GameBuild }
  | { s: "ready"; rom: Uint8Array; save: Uint8Array | null; saver: Saver; build: GameBuild; dqvcWeek: number }
  | {
      s: "visit";
      params: VisitParams;
      rom: Blob;
      save: Uint8Array | null;
      saver: HeroSaver;
      /** The server has a shadow: the server's copy of the Visit stores the save. */
      shadowed: boolean;
      build: GameBuild;
    };

/**
 * The whole flow: sign in (when the server has accounts), bring your ROM
 * once, build the game from it (first visit only), pick a Hero (its save is
 * on the server), then play. ?hero=ID picks it in the URL, so a reload or the
 * way back from a Visit goes straight into the game. A Visit is its own page
 * (?visit=..., visitFromUrl), with the Hero in its URL too: the Home World
 * and a Visit never run in one page. `accounts` is false when no Clerk key
 * is configured.
 */
export function App({ accounts }: { accounts: boolean }) {
  return accounts ? <WithAccount /> : <Flow token={async () => null} />;
}

function WithAccount() {
  const { isLoaded, isSignedIn, getToken, userId } = useAuth();
  useEffect(() => {
    if (userId) identify(userId);
  }, [userId]);
  if (!isLoaded) return null;
  if (!isSignedIn)
    return (
      <div className={`center ${PAGE} grid place-items-center p-4`}>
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
    // The engine pauses its wasm for the GPU and files (JSPI, ADR 0002): without it the build would fail after minutes.
    if (!("Suspending" in WebAssembly)) return setStep({ s: "unsupported" });
    const rom = picked ?? (await storedRom());
    if (!rom) return setStep({ s: "need-rom" });
    try {
      await enter(rom, await loadGame(rom, (progress) => setStep({ s: "building", progress })));
    } catch (e) {
      report("build", e);
      setStep({ s: "failed", reason: e instanceof Error ? e.message : String(e) });
    }
  };

  /** The game is built: the Hero in the URL (its game, or its Visit), else the Hero list. */
  const enter = async (rom: Blob, build: GameBuild) => {
    try {
      const q = new URLSearchParams(location.search);
      const hero = q.get("hero");
      if (!hero) return setStep({ s: "heroes", rom, build });
      const opened = await openHero(token, hero);
      const { saver } = opened;
      // ?church=1 (the Hero list's Load church save): the title offers Continue, not the quick save
      const church = q.has("church") && opened.save !== null;
      const save = church && opened.save ? withoutQuickSave(opened.save) : opened.save;
      if (q.has("church")) {
        q.delete("church");
        history.replaceState(null, "", `?${q}`);
      }
      const visit = visitFromUrl(location.search);
      const { shadow, dqvcWeek } = opened;
      if (visit) return setStep({ s: "visit", params: visit, rom, save, saver, shadowed: !!shadow, build });
      const bytes = new Uint8Array(await rom.arrayBuffer());
      // With a shadow on the server its copy of the game stores the saves (a Visit's too: VisitView).
      const solo = shadow
        ? new ShadowSaver(saver.id, shadow.url, shadow.ticket, church, opened.save, dqvcWeek)
        : saver;
      setStep({ s: "ready", rom: bytes, save, saver: solo, build, dqvcWeek });
    } catch (e) {
      report("open hero", e);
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
    case "unsupported":
      return <Notice error="This browser can't run the game.">Try the latest Safari or Chrome.</Notice>;
    case "need-rom":
      return (
        <RomPicker
          onRom={async (rom) => {
            // Build from the ROM in hand: storing it is only for next time (meanwhile,
            // not first), and iOS has been seen to store it as an empty file without an error.
            void persist()
              .catch(() => {})
              .then(() => writeFile("rom.nds", rom))
              .catch(() => {});
            await load(rom);
          }}
        />
      );
    case "building":
      return <Building progress={step.progress} />;
    case "heroes":
      return (
        <Heroes
          token={token}
          onPlay={(id, church) => {
            const q = new URLSearchParams(location.search);
            q.set("hero", id);
            if (church) q.set("church", "1");
            history.replaceState(null, "", `?${q}`);
            void enter(step.rom, step.build);
          }}
        />
      );
    case "failed":
      return (
        <Notice error={step.reason}>
          <Menu
            items={[
              { label: "Choose your ROM again", onClick: () => setStep({ s: "need-rom" }) },
              { label: "Your Heroes", onClick: () => location.replace("/") },
            ]}
          />
        </Notice>
      );
    case "ready":
      return (
        <GameView
          rom={step.rom}
          save={step.save}
          saver={step.saver}
          build={step.build}
          dqvcWeek={step.dqvcWeek}
          token={token}
        />
      );
    case "visit":
      return step.save ? (
        <VisitView
          key={step.params.code}
          params={step.params}
          rom={step.rom}
          save={step.save}
          saver={step.saver}
          shadowed={step.shadowed}
          build={step.build}
          token={token}
        />
      ) : (
        <Notice error="A Visit needs your save: play and save once first.">
          <Command onClick={() => location.replace(`/?hero=${step.saver.id}`)}>Back to your world</Command>
        </Notice>
      );
  }
}

/** A page of our own with one window in the middle: what went wrong, where to go, and a word to us about it. */
function Notice({ error, children }: { error: string; children: ReactNode }) {
  return (
    <div className={`center ${PAGE} grid place-items-center p-4`}>
      <div className="win max-w-[480px] px-5 py-4">
        <p className="error mb-3 font-serif font-medium text-ko">{error}</p>
        {children}
        <Feedback className="mt-3" />
      </div>
    </div>
  );
}
