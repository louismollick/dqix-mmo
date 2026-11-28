import type { VisitCode } from "@dqix-mmo/protocol/visit";
import { useEffect, useRef, useState, useSyncExternalStore } from "react";
import type { GameBuild } from "../game/build";
import { writeFile } from "../storage";
import { Screens } from "../ui/screens";
import { endingText, startingText } from "./bot";
import { setActiveVisit } from "./launch";
import { VisitRoomClient } from "./room";
import { DS_FPS, VisitRunner } from "./runner";

/** How this page takes part in a Visit (startVisit in launch.ts, or the dev URL, see visitFromUrl). */
export interface VisitParams {
  code: VisitCode;
  host: boolean;
  name: string;
  /** Host: start as soon as this many players (the Host included) are in; without it, the Host presses Start. */
  players?: number;
  fps: number;
  /** The Visit bot starts the Visit behind a loading screen (false: the players do it, dev). */
  bot: boolean;
  /** Host only: fixed input delay, clock and time zone instead of measured / current ones. */
  delay?: number;
  rtc?: number;
  utcOffset?: number;
  /** Extra environment for this player's console (dev: DQIX_INPUT scripted presses). */
  env: Record<string, string>;
}

/**
 * A Visit, full window: the lobby (who's in, the Host's Start), the loading
 * screen while the Visit bot starts it, then this player's console. End
 * Visit (or endVisit()) sends everyone home through Pavo, saving, behind
 * the same screen; then onExit. Ends with the reason when the room ends it.
 */
export function VisitView(props: {
  params: VisitParams;
  rom: Blob;
  save: Uint8Array;
  build: GameBuild;
  token: () => Promise<string | null>;
  /** The Visit ended and this player's save is written. */
  onExit?: () => void;
}) {
  const { params } = props;
  const canvas = useRef<HTMLCanvasElement>(null);
  const [room] = useState(
    () =>
      new VisitRoomClient(
        params.code,
        { name: params.name, host: params.host, save: props.save },
        props.token,
      ),
  );
  const view = useSyncExternalStore(
    (fn) => room.subscribe(fn),
    () => room.current,
  );
  const [error, setError] = useState<string | null>(null);
  /** The loading screen's line (starting or ending the Visit), or null while playing. */
  const [screen, setScreen] = useState<string | null>(null);
  /** Why the Visit ended without this player's save (what they earned there is lost), or null. */
  const [lost, setLost] = useState<string | null>(null);
  const [runner, setRunner] = useState<VisitRunner | null>(null);

  useEffect(() => {
    const el = canvas.current;
    if (!el) return;
    const screens = new Screens(el);
    const module = WebAssembly.compile(props.build.wasm);
    let runner: VisitRunner | null = null;
    room.onStart = (start) => {
      runner = VisitRunner.start({
        start,
        room,
        rom: props.rom,
        build: props.build,
        module,
        screens,
        fps: params.fps,
        bot: params.bot,
        env: params.env,
        onSave: (save) => void writeFile("dqix.sav", save),
        onBots: (bots) => {
          const names = start.players.map((p) => p.name);
          const ending = runner?.stats.endingAt != null;
          setScreen(ending ? endingText(names, bots, start.you) : startingText(names, bots, start.you));
        },
        onEnded: () => {
          room.close();
          runner?.stop();
          if (!params.bot || runner?.home) {
            setScreen("Visit over");
            props.onExit?.();
          } else setLost("your game didn't get home to save in time");
        },
        onLog: (k, line) => console.log(`console ${k}: ${line}`),
        onError: (message) => {
          setError(message);
          room.close();
          runner?.stop();
          if (started()) setLost(message);
        },
      });
      setRunner(runner);
      if (params.bot) setScreen("Starting Visit");
      if (import.meta.env.DEV) Object.assign(window, { __visit: { runner, room } }); // for e2e scripts
    };
    // Another PC closing at the end is the end, once this player is home and saved.
    room.onEnd = (reason) => {
      if (runner?.home) return runner.ended();
      runner?.stop();
      if (started()) setLost(reason);
    };
    /** The players had the buttons: something was earned that only a save at home keeps. */
    const started = () => params.bot && runner?.stats.readyAt != null;
    room.connect();
    return () => {
      runner?.stop();
      room.close();
      screens.dispose();
    };
  }, []);

  const start = () => {
    const { delay, rtc, utcOffset } = params;
    room.start({
      ...(delay !== undefined && { delay }),
      ...(rtc !== undefined && { rtc }),
      ...(utcOffset !== undefined && { utcOffset }),
    });
  };
  const end = () => {
    if (!runner || runner.stats.readyAt === null) return;
    runner.end();
    setScreen("Ending Visit: saving");
  };
  useEffect(() => setActiveVisit(end), [runner]);
  const playing = view.status === "playing" && screen === null && runner !== null && params.bot;

  // Host: start once everyone expected is in.
  const everyone = params.host && params.players !== undefined && view.players.length >= params.players;
  useEffect(() => {
    if (everyone && view.status === "lobby") start();
  }, [everyone, view.status]);

  if (lost)
    return (
      <div className="center">
        <div className="stack">
          <p className="error">Not saved: {lost}.</p>
          <p>
            What you earned on this Visit is lost. Your game goes back to your save from the start of the
            Visit.
          </p>
          <button type="button" onClick={props.onExit}>
            Back to your world
          </button>
        </div>
      </div>
    );
  return (
    <div className="game">
      <canvas ref={canvas} />
      {(view.status !== "playing" || screen) && !error && (
        <div className="loading">{view.status === "playing" ? screen : `Visit ${params.code}`}</div>
      )}
      <div className="who">
        <div className="dim">
          Visit {params.code} · {view.status}
        </div>
        {view.status === "lobby" &&
          view.players.map((p) => (
            <div key={p.id}>
              {p.name}
              {p.host && " (Host)"} <span className="dim">{p.rtt === null ? "" : `${p.rtt} ms`}</span>
            </div>
          ))}
        {view.status === "lobby" &&
          params.host &&
          params.players === undefined &&
          view.players.length >= 2 && (
            <button type="button" onClick={start}>
              Start
            </button>
          )}
        {playing && (
          <button type="button" onClick={end}>
            End Visit
          </button>
        )}
        {(error ?? view.reason) && <p className="error">{error ?? view.reason}</p>}
      </div>
    </div>
  );
}

/**
 * A Visit from the page URL (dev; the Party UI calls startVisit instead):
 * ?visit=CODE&host=1&name=Ann, and optionally players (Host: start when
 * that many are in), fps (0: uncapped), bot=0 (no Visit bot: press
 * through it yourself, or DQIX_INPUT), delay, rtc, utc (seconds east of
 * UTC), and in dev DQIX_* variables for this player's console.
 */
export function visitFromUrl(search: string): VisitParams | null {
  const q = new URLSearchParams(search);
  const code = q.get("visit");
  if (!code || !/^[A-Za-z0-9]{4,16}$/.test(code)) return null;
  const host = q.get("host") === "1";
  const num = (key: string) => {
    const v = q.get(key);
    return v === null || v === "" || !Number.isFinite(Number(v)) ? undefined : Number(v);
  };
  const delay = num("delay");
  const rtc = num("rtc");
  const utcOffset = num("utc");
  const players = num("players");
  return {
    code: code.toUpperCase(),
    host,
    name: (q.get("name") ?? (host ? "Host" : "Guest")).slice(0, 16),
    fps: num("fps") ?? DS_FPS,
    bot: q.get("bot") !== "0",
    ...(players !== undefined && { players }),
    ...(delay !== undefined && { delay }),
    ...(rtc !== undefined && { rtc }),
    ...(utcOffset !== undefined && { utcOffset }),
    env: import.meta.env.DEV
      ? Object.fromEntries([...q.entries()].filter(([k]) => k.startsWith("DQIX_")))
      : {},
  };
}
