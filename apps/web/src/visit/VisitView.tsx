import type { Spot } from "@dqix-mmo/protocol/save";
import type { VisitCode } from "@dqix-mmo/protocol/visit";
import { useEffect, useRef, useState, useSyncExternalStore } from "react";
import { loadDisplay } from "../display";
import type { GameBuild } from "../game/build";
import { heroesIn, heroSpotIn, mapIn } from "../game/hero";
import { ramOf } from "../game/ram";
import type { HeroSaver } from "../net/heroes";
import { SocialClient } from "../net/social";
import { Chat } from "../ui/Chat";
import { Controls } from "../ui/Controls";
import { HudFrame } from "../ui/hud-frame";
import { PartyCards } from "../ui/Social";
import { Screens } from "../ui/screens";
import { endingText, startingText } from "./bot";
import { VisitRoomClient } from "./room";
import { DS_FPS, VisitRunner } from "./runner";

/** How this page takes part in a Visit: from its URL (visitUrl, visitFromUrl). */
export interface VisitParams {
  code: VisitCode;
  /** Dev Visits only: this player hosts (a Party's Host is its leader, the room knows). */
  host: boolean;
  name: string;
  /** Dev Host: start as soon as this many players (the Host included) are in. */
  players?: number;
  fps: number;
  /** The Visit bot starts the Visit behind a loading screen (false: the players do it, dev). */
  bot: boolean;
  /** Host only: fixed input delay, clock and time zone instead of measured / current ones. */
  delay?: number;
  rtc?: number;
  utcOffset?: number;
  /** Host only: the wide side instead of 16:9's (room.ts; 0: the DS's own view). */
  wideSide?: number;
  /** Host only, a restart: where the Host stood when the last Visit ended; everyone meets there. */
  meet?: Spot;
  /** Extra environment for this player's console (dev: DQIX_INPUT scripted presses). */
  env: Record<string, string>;
}

/** How long a restarted Visit's page waits for the leader's new Visit before going home (ms). */
const RESTART_WAIT_MS = 60_000;
/** The URL part that tells the Host's page where to meet (visitFromUrl's `meet`). */
const meetParam = ({ map, x, y, z }: Spot) => `&meet=${map},${x},${y},${z}`;

/** Back to the player's own world: the Home World page with this Hero, from scratch (nothing of the Visit stays). */
const homeOf = (hero: string) => () => location.replace(`/?hero=${hero}`);

/**
 * A Visit, full window, on its own page: the lobby (who's in, the Host's
 * Start), the loading screen while the Visit bot starts it, then this
 * player's console. End Visit asks everyone back to the Quester's Rest,
 * then sends everyone home through Pavo, saving, behind the same screen;
 * then back to the Home World page. Ends with the reason when the room ends it.
 *
 * While playing, the same HUD as the Home World page's instead of the
 * second DS screen, from this player's own console (hud-mirror.ts): the
 * party's cards, the minimap with a dot for each other player, the Party's
 * chat (everyone on the Visit is in it), the game's two-page menus in one
 * panel.
 *
 * The Hero's save on the server changes only once their game is home and
 * saved: until then the Visit's saves stay here, so a Visit that fails
 * leaves the save from before it. The page keeps its own connection to the
 * Social room, so the Party outlasts the Visit.
 */
export function VisitView(props: {
  params: VisitParams;
  rom: Blob;
  save: Uint8Array;
  /** Stores the Hero's save on the server (this page opened the Hero). */
  saver: HeroSaver;
  build: GameBuild;
  token: () => Promise<string | null>;
}) {
  const { params } = props;
  const home = homeOf(props.saver.id);
  const canvas = useRef<HTMLCanvasElement>(null);
  /** This player's console draws here in Enhanced (from its Worker); `canvas` over it in Classic. */
  const glCanvas = useRef<HTMLCanvasElement>(null);
  const [room] = useState(
    () =>
      new VisitRoomClient(
        params.code,
        {
          name: params.name,
          host: params.host,
          save: props.save,
          hero: { id: props.saver.id, lease: props.saver.lease },
        },
        props.token,
      ),
  );
  const view = useSyncExternalStore(
    (fn) => room.subscribe(fn),
    () => room.current,
  );
  const [error, setError] = useState<string | null>(null);
  /** A restart's meeting spot: where this page's Hero (the Host) stood when it was asked. */
  const meet = useRef<Spot | null>(null);
  /** The loading screen's line (starting or ending the Visit), or null while playing. */
  const [screen, setScreen] = useState<string | null>(null);
  /** Asked to end: who isn't back in the Quester's Rest yet, or null. */
  const [away, setAway] = useState<string | null>(null);
  /** Why the Visit ended without this player's save (what they earned there is lost), or null. */
  const [lost, setLost] = useState<string | null>(null);
  const [runner, setRunner] = useState<VisitRunner | null>(null);
  const [hud] = useState(() => new HudFrame());
  const [social] = useState(() => new SocialClient(props.token));
  const s = useSyncExternalStore(
    (fn) => social.subscribe(fn),
    () => social.current,
  );
  const storing = useSyncExternalStore(
    (fn) => {
      props.saver.onChange = fn;
      return () => {
        props.saver.onChange = () => {};
      };
    },
    () => props.saver.failing,
  );
  const game = useSyncExternalStore(
    (fn) => hud.subscribe(fn),
    () => hud.party,
  );

  useEffect(() => {
    const el = canvas.current;
    const gl = glCanvas.current;
    if (!el || !gl) return;
    const screens = new Screens(el);
    const module = WebAssembly.compile(props.build.wasm);
    let runner: VisitRunner | null = null;
    /** Someone asked to end this Visit to start it again with the whole Party: go straight on to it. */
    let restarting = false;
    /** The leader's new Visit (Social), once it comes: this page goes on to it after its own end. */
    let next: string | null = null;
    social.onVisit((v) => {
      const name = props.params.name;
      next =
        visitUrl(v.code, name, props.saver.id) +
        (v.host === social.current.you && meet.current ? meetParam(meet.current) : "");
      if (restarting && runner?.stats.endedAt != null && stored) location.assign(next);
    });
    /** This player's save after the Visit is stored. */
    let stored = false;
    /** The newest save this player's game wrote on the Visit: kept once it is home. */
    let staged: Uint8Array<ArrayBuffer> | null = null;
    room.onStart = (start) => {
      const names = start.players.map((p) => p.name);
      runner = VisitRunner.start({
        start,
        room,
        rom: props.rom,
        build: props.build,
        module,
        screens,
        canvas: gl,
        display: loadDisplay(),
        fps: params.fps,
        bot: params.bot,
        env: params.env,
        onSave: (save) => {
          staged = save;
        },
        onBots: (bots) => {
          const ending = runner?.stats.endingAt != null;
          setAway(null);
          setScreen(ending ? endingText(names, bots, start.you) : startingText(names, bots, start.you));
        },
        onLeaving: (consoles) => {
          const others = consoles.filter((k) => k !== start.you).map((k) => names[k] ?? `Player ${k + 1}`);
          // (the Host goes back last, once every Guest is)
          const mine = consoles.includes(start.you) && (start.you !== 0 || !others.length);
          setAway(
            mine
              ? "End Visit: back to the Quester's Rest 1F once you're out of battles and menus"
              : `End Visit: waiting for ${others.join(", ")} (out of battles and menus first)`,
          );
        },
        onRestart: () => {
          restarting = true;
        },
        onEnded: async () => {
          runner?.stop();
          if (!runner?.home || !staged) {
            room.close();
            return setLost("your game didn't get home to save in time");
          }
          setScreen(restarting ? "Restarting the Visit with the whole Party" : "Visit over");
          try {
            await props.saver.flush(staged); // replaces the old save whole, or not at all
          } catch (e) {
            room.close(); // (not bye: the others may still store it)
            return setLost(`your save couldn't be written (${String(e)})`);
          }
          stored = true;
          room.bye();
          if (!restarting) return home();
          // The leader starts the new Visit; everyone who was on this one goes on to it.
          if (start.you === 0) social.startVisit();
          if (next) return location.assign(next);
          setTimeout(() => home(), RESTART_WAIT_MS); // (it never came)
        },
        onLog: (k, line) => console.log(`console ${k}: ${line}`),
        onHud: (src, enhanced) => {
          // the other players: characters on the Map besides the Hero (everyone on the Visit is in the Party)
          const { hero, others } = heroesIn(src.ram);
          if (import.meta.env.DEV)
            Object.assign(window, { __visitHud: { others: others.length, hero: !!hero } }); // e2e
          hud.tick(
            src,
            mapIn(src.ram),
            hero,
            others.map((o) => ({ ...o, mate: true })),
            enhanced ? [] : screens.classicScreens,
          );
        },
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
      social.close();
      hud.dispose();
      screens.dispose();
    };
  }, []);

  const host = view.players.find((p) => p.id === view.you)?.host ?? false;
  const start = () => {
    const { delay, rtc, utcOffset, wideSide, meet } = params;
    room.start({
      ...(delay !== undefined && { delay }),
      ...(rtc !== undefined && { rtc }),
      ...(utcOffset !== undefined && { utcOffset }),
      ...(wideSide !== undefined && { wideSide }),
      ...(meet && { meet }),
    });
  };
  /** Party members not on this Visit (the leader may restart it with them). */
  const missing = (s.party?.members.length ?? 0) - view.players.length;
  /** The leader: end this Visit and start it again at once with the whole Party, meeting where the Host stands. */
  const restart = () => {
    if (!runner) return;
    meet.current = heroSpotIn(ramOf(runner.ram));
    runner.askEnd(true);
  };
  if (import.meta.env.DEV) Object.assign(window, { __restart: restart }); // e2e/party.ts --restart
  const playing = view.status === "playing" && screen === null && runner !== null && params.bot;

  // Host: start once everyone expected is in (a Party's members who said yes, or `players`).
  const expected = view.invited ?? params.players;
  const everyone = host && expected !== undefined && view.players.length >= expected;
  useEffect(() => {
    if (everyone && view.status === "lobby") start();
  }, [everyone, view.status]);

  if (lost)
    return (
      <div className="center">
        <div className="stack">
          <p className="error">Not saved: {lost}.</p>
          <p>What you earned on this Visit is lost. Your game goes back to your save from before it.</p>
          <button type="button" onClick={home}>
            Back to your world
          </button>
        </div>
      </div>
    );
  return (
    <div className="game">
      <canvas id="dqix-gl" ref={glCanvas} />
      <canvas ref={canvas} className="over" />
      <div
        className="pagebar"
        hidden
        ref={(el) => {
          hud.pageBar = el;
        }}
      >
        <span />
        <span className="dim" />
      </div>
      {storing && <p className="error">Not saved to the server yet: retrying</p>}
      {(view.status !== "playing" || screen) && !error && (
        <div className="loading">{view.status === "playing" ? screen : `Visit ${params.code}`}</div>
      )}
      {playing && (
        <div className="hud-tl" ref={hud.ref("party")}>
          <PartyCards party={game} />
        </div>
      )}
      <div className="hud-tr">
        {playing && <canvas className="minimap" ref={hud.ref("minimap")} />}
        <div className="who" ref={playing ? hud.ref("who") : undefined}>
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
          {view.status === "lobby" && host && view.players.length >= 2 && (
            <button type="button" onClick={start}>
              Start
            </button>
          )}
          {playing && !away && (
            <button type="button" onClick={() => runner?.askEnd()}>
              End Visit
            </button>
          )}
          {playing && !away && host && missing > 0 && (
            <button type="button" onClick={restart}>
              Restart with the whole Party
            </button>
          )}
          {playing && away && <p data-urgent>{away}</p>}
          {(error ?? view.reason) && (
            <p className="error" data-urgent>
              {error ?? view.reason}
            </p>
          )}
          {/* Before the players have the buttons nothing is lost by leaving. */}
          {(!runner?.stats.readyAt || error) && (
            <button type="button" onClick={home}>
              Back to your world
            </button>
          )}
        </div>
      </div>
      {playing && (
        <Chat
          ref={hud.ref("chat")}
          lines={s.lines}
          you={s.you}
          canSend={s.status === "open"}
          whisperTo={null}
          onSend={(m) => {
            if (m.scope === "whisper") social.whisper(m.to, m.text);
            else social.say(m.text); // (no Map chat on a Visit: the Party's)
          }}
        />
      )}
      <Controls />
    </div>
  );
}

/** The Visit page's URL for a Party's Visit (Social: the leader's Start Visit), with the Hero going. */
export function visitUrl(code: string, name: string, hero: string): string {
  return `/?${new URLSearchParams({ visit: code, name, hero })}`;
}

/**
 * A Visit from the page URL: ?visit=CODE&name=Ann&hero=ID (a Party's, visitUrl;
 * without `hero` the page asks which Hero first),
 * and for a dev Visit (no accounts) host=1, and optionally players (Host:
 * start when that many are in), fps (0: uncapped), bot=0 (no Visit bot:
 * press through it yourself, or DQIX_INPUT; nothing is saved), delay, rtc,
 * utc (seconds east of UTC), wide (the wide side, 0-128), meet (a restart's
 * meeting spot, map,x,y,z: the Host's page), and in dev DQIX_* variables for this player's console.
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
  const wideSide = num("wide");
  const m = (q.get("meet") ?? "").split(",").map(Number);
  const meet =
    m.length === 4 && m.every(Number.isInteger)
      ? { map: m[0] ?? 0, x: m[1] ?? 0, y: m[2] ?? 0, z: m[3] ?? 0 }
      : undefined;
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
    ...(wideSide !== undefined && { wideSide }),
    ...(meet && { meet }),
    env: import.meta.env.DEV
      ? Object.fromEntries([...q.entries()].filter(([k]) => k.startsWith("DQIX_")))
      : {},
  };
}
