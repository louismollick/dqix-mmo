import type { Tables } from "@dqix/rom/treasure";
import { useEffect, useState } from "react";
import { createRoot } from "react-dom/client";
import { languages } from "./ui/Controls.tsx";
import { GameView } from "./ui/GameView.tsx";
import { Heroes } from "./ui/Heroes.tsx";
import { NameTab, TitleWindow } from "./ui/kit.tsx";
import { RomPicker, storedRom } from "./ui/RomPicker.tsx";
import { Title } from "./ui/Title.tsx";

function SignIn({ done, back }: { done: () => void; back: () => void }) {
  const [error, setError] = useState("");
  const [busy, setBusy] = useState(false);
  return (
    <TitleWindow turned={false}>
      <form
        className="win relative grid w-[min(360px,100%)] gap-4 bg-fill-solid! p-6"
        onSubmit={async (e) => {
          e.preventDefault();
          if (busy) return;
          setBusy(true);
          try {
            const body = String(new FormData(e.currentTarget).get("code"));
            const response = await fetch("/api/session", { method: "POST", body });
            if (response.ok) done();
            else setError("Check your sign-in code.");
          } catch {
            setError("Couldn’t reach the server.");
          } finally {
            setBusy(false);
          }
        }}
      >
        <NameTab>Sign in</NameTab>
        <label>
          Preview code
          <input
            className="mt-1 block w-full rounded border border-rim bg-black px-2 py-2"
            name="code"
            type="password"
            autoComplete="current-password"
            required
          />
        </label>
        {error && (
          <p role="alert" className="text-ko">
            {error}
          </p>
        )}
        <div className="flex justify-between">
          <button type="button" onClick={back}>
            Back
          </button>
          <button className="text-gold" type="submit" disabled={busy}>
            Sign in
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
  const [language, setLanguage] = useState(() => Number(localStorage.getItem("nativeLanguage")) || 1);
  useEffect(() => {
    void Promise.all([
      storedRom(),
      fetch("/api/heroes")
        .then((r) => r.ok)
        .catch(() => false),
    ]).then(([file, authenticated]) => {
      setRom(file);
      setSigned(authenticated);
      setLogin(!!file && !authenticated);
      if (file && authenticated) setHero(new URLSearchParams(location.search).get("hero"));
    });
  }, []);
  function preferLanguage(value: number) {
    setLanguage(value);
    localStorage.setItem("nativeLanguage", String(value));
  }
  function select(id: string | null) {
    history.replaceState(null, "", id ? `/?hero=${encodeURIComponent(id)}` : "/");
    setHero(id);
  }
  if (rom === undefined) return null;
  const form = (
    <SignIn
      done={() => {
        setLogin(false);
        setSigned(true);
      }}
      back={() => {
        setLogin(false);
        setRom(null);
      }}
    />
  );
  if (login && !rom) return form;
  const signOut = async () => {
    const res = await fetch("/api/session", { method: "DELETE" });
    if (!res.ok && res.status !== 401) return;
    setSigned(false);
    select(null);
    setLogin(true);
  };
  if (!rom)
    return (
      <RomPicker
        onRom={(file) => {
          setRom(file);
          setLogin(!signed);
        }}
        signIn={
          <button type="button" onClick={signed ? signOut : () => setLogin(true)}>
            {signed ? "Sign out" : "Sign in"}
          </button>
        }
      />
    );
  if (hero)
    return (
      <GameView
        rom={rom}
        hero={hero}
        language={language}
        setLanguage={preferLanguage}
        exit={(expired) => {
          select(null);
          if (expired) {
            setSigned(false);
            setLogin(true);
          }
        }}
      />
    );
  return (
    <>
      <Title file={rom} onTables={setTables} />
      {login ? (
        form
      ) : (
        <>
          <Heroes play={select} tables={tables} />
          <div className="fixed top-3 right-4 flex gap-4 [body:has(.collection)_&]:hidden">
            <select
              aria-label="Language for new games"
              value={language}
              onChange={(event) => preferLanguage(Number(event.target.value))}
            >
              {languages.map((name, i) => (
                <option key={name} value={i + 1}>
                  {name}
                </option>
              ))}
            </select>
            <button type="button" onClick={signOut}>
              Sign out
            </button>
          </div>
        </>
      )}
    </>
  );
}
const root = document.getElementById("root");
if (root) createRoot(root).render(<App />);
