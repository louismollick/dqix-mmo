import type { Tables } from "@dqix/rom/treasure";
import { useEffect, useState } from "react";
import { createRoot } from "react-dom/client";
import { reconnect } from "./game/reconnect";
import { type Language, languageChoice, languages, savedLanguages } from "./language";
import { preference, remember } from "./preferences";
import { GameView } from "./ui/GameView.tsx";
import { Heroes } from "./ui/Heroes.tsx";
import { NameTab, TitleWindow } from "./ui/kit.tsx";
import { RomPicker, storedRom } from "./ui/RomPicker.tsx";
import { SignInWindow } from "./ui/SignInWindow.tsx";
import { Title } from "./ui/Title.tsx";

const clerkKey = import.meta.env.VITE_CLERK_PUBLISHABLE_KEY;

async function session(method: "POST" | "DELETE", body?: string) {
  const request = new AbortController();
  const timeout = setTimeout(() => request.abort(), 8000);
  try {
    return await fetch("/api/session", { method, body: body ?? null, signal: request.signal });
  } finally {
    clearTimeout(timeout);
  }
}

function SignIn({ done, back }: { done: () => void; back: () => void }) {
  const [error, setError] = useState("");
  const [busy, setBusy] = useState(false);
  const [provider, setProvider] = useState<string | null>();
  useEffect(() => {
    const request = new AbortController();
    void fetch("/api/auth", { signal: request.signal })
      .then(async (response) => {
        if (!response.ok) throw new Error();
        const { provider } = await response.json();
        if (provider !== null && (typeof provider !== "string" || !provider)) throw new Error();
        setProvider(provider);
      })
      .catch(() => {
        if (!request.signal.aborted) setError("Couldn’t reach the server.");
      });
    return () => request.abort();
  }, []);
  return (
    <TitleWindow>
      <form
        className="win relative grid w-[min(360px,100%)] gap-4 bg-fill-solid! p-6"
        onSubmit={async (e) => {
          e.preventDefault();
          if (busy || provider === undefined) return;
          if (provider) return location.assign("/api/sign-in");
          setBusy(true);
          try {
            const body = String(new FormData(e.currentTarget).get("code"));
            const response = await session("POST", body);
            if (response.ok) done();
            else
              setError(response.status === 401 ? "Check your sign-in code." : "Couldn’t reach the server.");
          } catch {
            setError("Couldn’t reach the server.");
          } finally {
            setBusy(false);
          }
        }}
      >
        <NameTab>Sign in</NameTab>
        {provider && (
          <p className="wrap-anywhere">
            Continue to <b>{provider}</b> to sign in.
          </p>
        )}
        {provider === null && (
          <div className="min-h-[65px]">
            <label className="typing">
              Preview code
              <input
                className="mt-1 block w-full rounded border border-rim bg-black px-2 py-2"
                name="code"
                type="password"
                autoComplete="current-password"
                required
              />
            </label>
          </div>
        )}
        {error && (
          <p role="alert" className="text-ko">
            {error}
          </p>
        )}
        <div className="flex justify-between">
          <button type="button" disabled={busy} onClick={back}>
            Back
          </button>
          <button className="text-gold" type="submit" disabled={busy || provider === undefined}>
            {provider ? "Continue" : "Sign in"}
          </button>
        </div>
      </form>
    </TitleWindow>
  );
}

function App() {
  const [rom, setRom] = useState<Blob | null>();
  const [tables, setTables] = useState<Tables>();
  const [signed, setSigned] = useState(false);
  const [login, setLogin] = useState(false);
  const [hero, setHero] = useState<string | null>(null);
  const [language, setLanguage] = useState(() => languageChoice(preference("nativeLanguage")));
  const [files, setFiles] = useState<string[]>([]);
  useEffect(() => {
    void savedLanguages().then(setFiles);
  }, []);
  const [outage, setOutage] = useState(false);
  const [signingOut, setSigningOut] = useState(false);
  const [signOutError, setSignOutError] = useState(false);
  useEffect(() => {
    const requested = new URLSearchParams(location.search).get("hero");
    // Resolve the session and ROM while the preloaded fonts become usable.
    // A stalled font request must never prevent access to the game.
    const fonts = Promise.allSettled(
      ["Nunito Variable", "Merriweather Variable", "Pixelify Sans Variable", "Bree Serif"].map((name) =>
        document.fonts.load(`16px "${name}"`),
      ),
    );
    const file = Promise.all([
      storedRom(),
      Promise.race([fonts, new Promise((resolve) => setTimeout(resolve, 1200))]),
    ]);
    let tries = 0;
    const slow = setTimeout(() => setOutage(true), 1500);
    const stop = reconnect(
      requested,
      () => (tries++ === 0 ? 0 : Math.min(8000, 500 * tries)),
      async (result) => {
        const [rom] = await file;
        clearTimeout(slow);
        setRom(rom);
        setSigned(result !== "signin");
        setLogin(!!rom && result === "signin");
        // Private browsing may require another ROM pick. Keep the verified Hero through it.
        if (result === "ready") setHero(requested);
        else if (requested) history.replaceState(null, "", "/");
      },
    );
    return () => {
      clearTimeout(slow);
      stop();
    };
  }, []);
  function preferLanguage(value: Language) {
    if (typeof value === "string" && !files.includes(value.slice(5))) setFiles([...files, value.slice(5)]);
    setLanguage(value);
    remember("nativeLanguage", String(value));
  }
  function select(id: string | null) {
    history.replaceState(null, "", id ? `/?hero=${encodeURIComponent(id)}` : "/");
    setHero(id);
  }
  function expired() {
    setSigned(false);
    setSignOutError(false);
    select(null);
    setLogin(true);
  }
  // Signing out clears a cookie. Wait for that response before a new
  // sign-in can set a fresh cookie with the same name.
  if (rom === undefined || signingOut)
    return outage || signingOut ? (
      <TitleWindow>
        <div className="win p-5" role="status">
          {signingOut ? "Signing out…" : "Connecting to the server…"}
        </div>
      </TitleWindow>
    ) : null;
  function signedIn() {
    setLogin(false);
    setSigned(true);
  }
  const form = clerkKey ? (
    <SignInWindow publishableKey={clerkKey} landing={!rom} done={signedIn} />
  ) : (
    <SignIn
      done={signedIn}
      back={() => {
        setLogin(false);
        setRom(null);
      }}
    />
  );
  if (login && !rom && !clerkKey) return form;
  const signOut = async () => {
    if (signingOut) return;
    setSigningOut(true);
    const res = await session("DELETE").catch(() => null);
    setSigningOut(false);
    if (!res || (!res.ok && res.status !== 401)) return setSignOutError(true);
    if (res.headers.has("X-Clerk-Sign-Out")) return location.assign("/api/sign-out");
    expired();
  };
  if (!rom)
    return (
      <RomPicker
        onRom={(file) => {
          setRom(file);
          setLogin(!signed);
        }}
        signIn={
          clerkKey && !signed ? (
            form
          ) : (
            <button type="button" onClick={signed ? signOut : () => setLogin(true)}>
              {signed ? (signOutError ? "Retry sign out" : "Sign out") : "Sign in"}
            </button>
          )
        }
      />
    );
  if (hero)
    return (
      <GameView
        rom={rom}
        hero={hero}
        files={files}
        language={language}
        setLanguage={preferLanguage}
        exit={(ended) => (ended ? expired() : select(null))}
      />
    );
  return (
    <>
      <Title file={rom} onTables={setTables} />
      {login ? (
        form
      ) : (
        <>
          <Heroes play={select} tables={tables} expired={expired} />
          <div className="fixed top-3 right-4 flex gap-4 [body:has(.collection)_&]:hidden">
            <select
              aria-label="Language for new games"
              value={language}
              onChange={(event) => preferLanguage(languageChoice(event.target.value))}
            >
              {languages.map((name, i) => (
                <option key={name} value={i + 1}>
                  {name}
                </option>
              ))}
              {files.map((name) => (
                <option key={name} value={`file:${name}`}>
                  {name}
                </option>
              ))}
            </select>
            <button type="button" onClick={signOut}>
              {signOutError ? "Retry sign out" : "Sign out"}
            </button>
          </div>
        </>
      )}
    </>
  );
}
// On iOS only the visual viewport shrinks when the keyboard opens.
const viewport = window.visualViewport;
if (viewport) {
  const update = () =>
    document.documentElement.style.setProperty("--keyboard-top", `${viewport.offsetTop + viewport.height}px`);
  viewport.addEventListener("resize", update);
  viewport.addEventListener("scroll", update);
  update();
}
const root = document.getElementById("root");
if (root) createRoot(root).render(<App />);
