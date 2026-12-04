import { SignInButton, useAuth } from "@clerk/react";
import { dqvcEnv } from "@dqix-mmo/protocol/dqvc";
import { hasAdventureLog } from "@dqix-mmo/protocol/save";
import { type ReactNode, useEffect, useRef, useState } from "react";
import { type BuildProgress, type GameBuild, loadGame } from "./game/build";
import { type LanguageSetup, languageSetup } from "./language";
import { type HeroSaver, openHero, type Saver } from "./net/heroes";
import { type BootClock, bootClock, shadowEnv, soloSaver } from "./net/shadow";
import { forget, identify, report } from "./report";
import { SUPPORTED_ROM } from "./rom";
import { persist, readBlob, writeFile } from "./storage";
import { Feedback } from "./ui/Feedback";
import { GameView } from "./ui/GameView";
import { Heroes } from "./ui/Heroes";
import { Command, Menu, PAGE } from "./ui/kit";
import { RomPicker } from "./ui/RomPicker";
import { here, LOOK, SignInWindow } from "./ui/SignInWindow";
import { type VisitParams, VisitView, visitFromUrl } from "./visit/VisitView";

type Step =
  | { s: "loading" }
  | { s: "unsupported" }
  | { s: "need-rom" }
  | { s: "building"; progress: BuildProgress }
  | { s: "failed"; reason: string }
  /** Built, no Hero yet: the game's title screen, with the sign-in window (signed out) or the Hero list over it. */
  | {
      s: "title";
      rom: Uint8Array;
      build: GameBuild;
      clock: BootClock;
      env: Record<string, string>;
      language: LanguageSetup;
      signIn: boolean;
    }
  /** The Hero in the URL (?hero=), straight into their game. */
  | {
      s: "ready";
      rom: Uint8Array;
      build: GameBuild;
      clock: BootClock;
      env: Record<string, string>;
      language: LanguageSetup;
      hero: { save: Uint8Array | null; saver: Saver };
    }
  | {
      s: "visit";
      params: VisitParams;
      rom: Blob;
      save: Uint8Array | null;
      saver: HeroSaver;
      /** The server has a shadow: the server's copy of the Visit stores the save. */
      shadowed: boolean;
      build: GameBuild;
      language: LanguageSetup;
    };

/**
 * The whole flow: bring your ROM once, build the game from it (first visit
 * only), then the game's own title screen, running: sign in over it (when the
 * server has accounts), then pick a Hero over it (its save is on the server)
 * and play on from that same title screen. ?hero=ID picks it in the URL, so a
 * reload or the way back from a Visit goes straight into the game. A Visit is its own page
 * (?visit=..., visitFromUrl), with the Hero in its URL too: the Home World
 * and a Visit never run in one page. `accounts` is false when no Clerk key
 * is configured.
 */
export function App({ accounts }: { accounts: boolean }) {
  return accounts ? <WithAccount /> : <Flow token={async () => null} signedOut={false} />;
}

function WithAccount() {
  const { isLoaded, isSignedIn, getToken, userId } = useAuth();
  useEffect(() => {
    if (userId) identify(userId);
    else if (isLoaded) forget();
  }, [isLoaded, userId]);
  if (!isLoaded) return null;
  return <Flow token={() => getToken()} signedOut={!isSignedIn} />;
}

/** Dev and e2e: the page's URL params go to the engine as its environment (scripted presses as ?DQIX_INPUT=, engine/runtime/input.c format, and the like). */
const devEnv = (): Record<string, string> =>
  import.meta.env.DEV ? Object.fromEntries(new URLSearchParams(location.search)) : {};

/** The ROM stored on an earlier visit, unless it didn't store whole. */
async function storedRom(): Promise<Blob | null> {
  const rom = await readBlob("rom.nds");
  return rom?.size === SUPPORTED_ROM.size ? rom : null;
}

/** `signedOut`: the server has accounts and this browser isn't signed in (the sign-in step comes after the build). */
function Flow({ token, signedOut }: { token: () => Promise<string | null>; signedOut: boolean }) {
  const [step, setStep] = useState<Step>({ s: "loading" });
  const started = useRef(false);
  // Signed in or out since this page loaded (an emailed code over the title screen doesn't leave the page,
  // another tab can sign out): the page again, since the engine starts once per page and the flow depends on it.
  const signedOutAtLoad = useRef(signedOut);
  useEffect(() => {
    if (signedOut !== signedOutAtLoad.current) location.reload();
  }, [signedOut]);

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

  /** The game is built: the Hero in the URL (their game, or their Visit), else the title screen (signing in first if need be). */
  const enter = async (rom: Blob, build: GameBuild) => {
    const bytes = async () => new Uint8Array(await rom.arrayBuffer());
    const hero = signedOut ? null : new URLSearchParams(location.search).get("hero");
    // the player's language as this game starts with it (the Controls panel's choice: from the next start)
    const language = await languageSetup();
    if (!hero) {
      // The Hero isn't known yet, so neither is whether the server's copy will follow: the game boots as if it
      // will (journal, clock, culling, this page's DQVC week), even on a server without one (dev: then the same
      // Hero from ?hero= runs without them, on the server's week).
      const clock = bootClock(language.language);
      const env = { ...devEnv(), ...shadowEnv(clock) };
      return setStep({ s: "title", rom: await bytes(), build, clock, env, language, signIn: signedOut });
    }
    try {
      const opened = await openHero(token, hero);
      const { saver, save, shadow, dqvcWeek } = opened;
      const visit = visitFromUrl(location.search);
      if (visit)
        return setStep({ s: "visit", params: visit, rom, save, saver, shadowed: !!shadow, build, language });
      const clock = bootClock(language.language, dqvcWeek);
      // With a shadow on the server its copy of the game stores the saves (a Visit's too: VisitView),
      // and the game runs on the clock and culling both copies share (last: nothing overrides them).
      const env = shadow ? { ...devEnv(), ...shadowEnv(clock) } : { ...dqvcEnv(dqvcWeek), ...devEnv() };
      setStep({
        s: "ready",
        rom: await bytes(),
        build,
        clock,
        env,
        language,
        hero: { save, saver: soloSaver(opened, clock) },
      });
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
          signIn={
            signedOut && (
              <SignInButton mode="modal" appearance={LOOK} oauthFlow="redirect" forceRedirectUrl={here()}>
                <button type="button">Sign in</button>
              </SignInButton>
            )
          }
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
      // the landing page, the drop zone turned into the bar (same element as need-rom's: it stays mounted)
      return <RomPicker onRom={() => {}} progress={step.progress} />;
    case "title":
      return (
        <GameView
          rom={step.rom}
          build={step.build}
          token={token}
          env={step.env}
          clock={step.clock}
          language={step.language}
          hero={null}
          title={step.signIn ? () => <SignInWindow /> : (play) => <Heroes token={token} play={play} />}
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
          build={step.build}
          token={token}
          env={step.env}
          clock={step.clock}
          language={step.language}
          hero={step.hero}
        />
      );
    case "visit":
      // (a Hero still in the prologue has only the auto-save's quick save: the server would refuse them at Start)
      return step.save && hasAdventureLog(step.save) ? (
        <VisitView
          key={step.params.code}
          params={step.params}
          rom={step.rom}
          save={step.save}
          saver={step.saver}
          shadowed={step.shadowed}
          build={step.build}
          language={step.language}
          token={token}
        />
      ) : (
        <Notice error="A Visit needs a church save: play on until you can save at a church.">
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
