import type { VisitCode } from "@dqix-mmo/protocol/visit";
import { useEffect, useRef, useState, useSyncExternalStore } from "react";
import type { GameBuild } from "../game/build";
import { writeFile } from "../storage";
import { Screens } from "../ui/screens";
import { VisitRoomClient } from "./room";
import { DS_FPS, VisitRunner } from "./runner";

/** How this page takes part in a Visit (for now from the dev URL, see visitFromUrl). */
export interface VisitParams {
  code: VisitCode;
  host: boolean;
  name: string;
  fps: number;
  /** Host only: fixed input delay, clock and time zone instead of measured / current ones. */
  delay?: number;
  rtc?: number;
  utcOffset?: number;
  /** Extra environment for this player's console (dev: DQIX_INPUT scripted presses). */
  env: Record<string, string>;
}

/**
 * A Visit, full window: the lobby (who's in, the Host's Start), then this
 * player's console. Ends with the reason when the room ends it.
 */
export function VisitView(props: {
  params: VisitParams;
  rom: Blob;
  save: Uint8Array;
  build: GameBuild;
  token: () => Promise<string | null>;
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
        env: params.env,
        onSave: (save) => void writeFile("dqix.sav", save),
        onLog: (k, line) => console.log(`console ${k}: ${line}`),
        onError: (message) => {
          setError(message);
          room.close();
          runner?.stop();
        },
      });
      if (import.meta.env.DEV) Object.assign(window, { __visit: { runner, room } }); // for e2e scripts
    };
    room.onEnd = () => runner?.stop();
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
  return (
    <div className="game">
      <canvas ref={canvas} />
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
        {view.status === "lobby" && params.host && view.players.length >= 2 && (
          <button type="button" onClick={start}>
            Start
          </button>
        )}
        {(error ?? view.reason) && <p className="error">{error ?? view.reason}</p>}
      </div>
    </div>
  );
}

/**
 * A Visit from the page URL, until the Party UI exists (dev):
 * ?visit=CODE&host=1&name=Ann, and optionally fps (0: uncapped), delay, rtc,
 * utc (seconds east of UTC), and in dev DQIX_* variables for this player's console.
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
  return {
    code: code.toUpperCase(),
    host,
    name: (q.get("name") ?? (host ? "Host" : "Guest")).slice(0, 16),
    fps: num("fps") ?? DS_FPS,
    ...(delay !== undefined && { delay }),
    ...(rtc !== undefined && { rtc }),
    ...(utcOffset !== undefined && { utcOffset }),
    env: import.meta.env.DEV
      ? Object.fromEntries([...q.entries()].filter(([k]) => k.startsWith("DQIX_")))
      : {},
  };
}
