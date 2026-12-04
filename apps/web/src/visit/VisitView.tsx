import { heroTitle } from "@dqix-mmo/protocol/collection";
import { type Spot, summarize } from "@dqix-mmo/protocol/save";
import type { VisitCode } from "@dqix-mmo/protocol/visit";
import { useEffect, useRef, useState, useSyncExternalStore } from "react";
import { publishVisit } from "../dev";
import { loadDisplay } from "../display";
import type { GameBuild } from "../game/build";
import { heroesIn, heroSpotIn, mapIn } from "../game/hero";
import { ramOf } from "../game/ram";
import type { LanguageSetup } from "../language";
import type { HeroSaver } from "../net/heroes";
import { SocialClient } from "../net/social";
import { report } from "../report";
import { Chat } from "../ui/Chat";
import { Controls } from "../ui/Controls";
import { Feedback } from "../ui/Feedback";
import { HudFrame } from "../ui/hud-frame";
import {
  Banner,
  Command,
  Cover,
  GAME,
  GL_CANVAS,
  HUD_PART,
  Menu,
  NameTab,
  OVER_CANVAS,
  PAGE,
} from "../ui/kit";
import { ASKS_AT, Asks, HUD_TR, MINIMAP, PARTY_W, PartyCards, WHO } from "../ui/Social";
import { Screens } from "../ui/screens";
import { TouchControls } from "../ui/TouchControls";
import { BotPhase, endingText, startingText } from "./bot";
import { VisitRoomClient } from "./room";
import { DS_FPS, VisitRunner } from "./runner";

/** How this page takes part in a Visit: from its URL (visitUrl, visitFromUrl). */
export interface VisitParams {
  code: VisitCode;
  /** Dev Visits only: this player hosts (else the room knows whose world it is). */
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
  /** Host only, after a restart: where the Host stood when the last Visit ended; everyone meets there. */
  meet?: Spot;
  /** Host only, after a restart: start once everyone let in is here (they were all playing a moment ago). */
  again: boolean;
  /** Extra environment for this player's console (dev: DQIX_INPUT scripted presses). */
  env: Record<string, string>;
}

/** A Guest leaving alone, until their game is back in the Quester's Rest. */
const LEAVING = "Leaving the Visit: back to the Quester's Rest 1F once you're out of battles and menus";
/** How long the server's copy may take to store this player's save once their game is home (ms). */
const SERVER_SAVED_LIMIT_MS = 120_000;

/** The URL part that tells the Host's page where to meet (visitFromUrl's `meet`). */
const meetParam = ({ map, x, y, z }: Spot) => `&meet=${map},${x},${y},${z}`;

/** Back to the player's own world: the Home World page with this Hero, from scratch (nothing of the Visit stays). */
const homeOf = (hero: string) => () => location.replace(`/?hero=${hero}`);

/**
 * A Visit, full window, on its own page: the lobby (who's in, the Host's
 * Start), the loading screen while the Visit bot starts it, then this
 * player's console. Ending it asks everyone back to the Quester's Rest,
 * then sends everyone home through Pavo, saving, behind the same screen;
 * then back to the Home World page. A Guest can also leave alone, the same
 * way, while the others play on. Ends with the reason when the room ends it.
 *
 * While playing, the same HUD as the Home World page's instead of the
 * second DS screen, from this player's own console (hud-mirror.ts): the
 * party's cards, the minimap with a dot for each other player, Visit chat,
 * the game's two-page menus in one panel.
 *
 * The page keeps its own connection to the Social room, for whispers and
 * for the Host to let one more player in: in the lobby they just come; once
 * playing, the Social room opens the next Visit with everyone plus them and
 * sends the Host's page there, which ends this Visit with that Visit's code
 * ("leaving" `next`, runner.ts): every page goes straight on to it.
 *
 * The Hero's save on the server changes only once their game is home and
 * saved: until then the Visit's saves stay here, so a Visit that fails
 * leaves the save from before it. With a shadow on the server
 * (docs/adr/0006-server-shadow.md) this page stores nothing: the server's
 * own copy of the Visit stores what the player keeps, and the page goes home
 * once it has.
 */
export function VisitView(props: {
  params: VisitParams;
  rom: Blob;
  save: Uint8Array;
  /** Stores the Hero's save on the server (this page opened the Hero). */
  saver: HeroSaver;
  /** The server has a shadow: the server's copy of the Visit stores the save, not this page. */
  shadowed: boolean;
  build: GameBuild;
  /** The player's language as this page started (language.ts): their console's, on every PC. */
  language: LanguageSetup;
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
          language: props.language.language,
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
  /**
   * Why the Visit ended without this player's save (what they earned there is
   * lost), or null; `others`: the other PCs may still take this player's
   * game home, and the server's copy save it then.
   */
  const [lost, setLost] = useState<{ why: string; others?: boolean } | null>(null);
  // A Visit that ended with this player's progress lost: a console that stopped, one out of sync, a save not stored.
  useEffect(() => {
    if (lost) report("visit", lost.why);
  }, [lost]);
  const [runner, setRunner] = useState<VisitRunner | null>(null);
  const [hud] = useState(() => new HudFrame());
  const [social] = useState(() => {
    const c = new SocialClient(props.token);
    const h = summarize(props.save);
    if (h?.name)
      c.sendHero({ name: h.name, vocation: h.vocation, level: h.level, title: heroTitle(props.save) });
    return c;
  });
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
    /** The Visit to go straight on to after this one (someone was let in while it played), or null. */
    let next: string | null = null;
    /** The Host let one more in while this Visit plays: the Social room's next Visit, to end this one for. */
    let letIn: string | null = null;
    // Only for this Visit's Host: a page that is a Guest here hosts nothing now.
    social.onVisit((v) => {
      const me = room.current.players.find((p) => p.id === room.current.you);
      if (v.code === params.code || v.host !== social.current.you || !me?.host) return;
      letIn = v.code;
      restartWhenReady();
    });
    /** Ends this Visit for the next one, once it plays (it can't end before; the room ends a Visit that never does). */
    const restartWhenReady = () => {
      if (!runner || !letIn) return; // (before the start: onStart comes back here)
      if (runner.stats.readyAt === null) return void setTimeout(restartWhenReady, 1000);
      meet.current = heroSpotIn(ramOf(runner.ram));
      runner.askEnd(letIn);
    };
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
        language: props.language,
        onSave: (save) => {
          staged = save;
        },
        onBots: (bots) => {
          if (runner?.stats.endedAt != null) return; // (over here: its own screen)
          const ending = runner?.stats.endingAt != null;
          const phase = bots[start.you]?.phase;
          if (!ending && runner?.stats.leavingAt != null) {
            // leaving alone: back to the Quester's Rest while the player still has the buttons, then the loading screen
            if (phase === BotPhase.done) return setAway(LEAVING);
            setAway(null);
            return setScreen(
              phase === BotPhase.home ? "Left the Visit: saving" : "Leaving the Visit: going home",
            );
          }
          setAway(null);
          setScreen(ending ? endingText(names, bots, start.you) : startingText(names, bots, start.you));
        },
        onLeaving: (consoles) => {
          if (runner?.stats.endedAt != null) return;
          const others = consoles.filter((k) => k !== start.you).map((k) => names[k] ?? `Player ${k + 1}`);
          // (the Host goes back last, once every Guest is)
          const mine = consoles.includes(start.you) && (start.you !== 0 || !others.length);
          setAway(
            mine
              ? "Ending the Visit: back to the Quester's Rest 1F once you're out of battles and menus"
              : `Ending the Visit: waiting for ${others.join(", ")} (out of battles and menus first)`,
          );
        },
        onRestart: (code) => {
          if (runner?.stats.leavingAt == null) next = code; // (one who left alone goes home)
        },
        onEnded: async () => {
          // Left alone: this PC's game runs on until the save is stored and the room knows (bye), as
          // the others' games wait for its buttons until then. Else the Visit is over here.
          const alone = runner?.stats.leavingAt != null;
          if (alone) next = null; // (left alone: home, even if a restart came before Leave)
          if (!alone) runner?.stop();
          if (!runner?.home || (!props.shadowed && !staged)) {
            runner?.stop();
            room.close();
            return setLost({ why: "your game didn't get home to save in time", others: props.shadowed });
          }
          setScreen(next ? "Restarting the Visit to let one more in" : "Visit over");
          try {
            if (props.shadowed) await room.serverSaved(SERVER_SAVED_LIMIT_MS);
            else if (staged) await props.saver.flush(staged); // replaces the old save whole, or not at all
          } catch (e) {
            runner.stop();
            room.close(); // (not bye: the others may still store it)
            return setLost({
              why: `your save couldn't be written (${e instanceof Error ? e.message : String(e)})`,
            });
          }
          room.bye();
          runner.stop();
          if (!next) return home();
          // Everyone who was on this one goes on to the next; the Host meets them on its spot.
          const host = start.you === 0;
          location.assign(
            visitUrl(next, params.name, props.saver.id) +
              (host ? `&again=1${meet.current ? meetParam(meet.current) : ""}` : ""),
          );
        },
        onLog: (k, line) => console.log(`console ${k}: ${line}`),
        onHud: (src, enhanced) => {
          // the other players: characters on the Map besides the Hero (everyone else on the Visit)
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
          report("visit", message);
          setError(message);
          room.close();
          runner?.stop();
          if (started()) setLost({ why: message });
        },
      });
      setRunner(runner);
      if (params.bot) setScreen("Starting Visit");
      restartWhenReady(); // (Allow right after Start: the next Visit came before this one started)
      if (import.meta.env.DEV) publishVisit(runner, room); // for e2e scripts
    };
    // Another PC closing at the end is the end, once this player is home and saved.
    room.onEnd = (reason) => {
      if (runner?.home) return runner.ended();
      if (runner) report("visit", reason); // over while the consoles ran: out of sync, a PC gone, a stop
      runner?.stop();
      if (started()) setLost({ why: reason });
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
  const playing = view.status === "playing" && screen === null && runner !== null && params.bot;
  /** Players let in who aren't in the lobby yet. */
  const coming = view.status === "lobby" && view.invited !== null ? view.invited - view.players.length : 0;

  // Start by itself: after a restart once everyone let in is back, a dev Host's once `players` are in (else the Host presses Start).
  const expected = view.invited === null ? params.players : params.again ? view.invited : undefined;
  const everyone = host && expected !== undefined && view.players.length >= expected;
  useEffect(() => {
    if (everyone && view.status === "lobby") start();
  }, [everyone, view.status]);

  // Only the Host answers asks here, and only to visit this world: the rest get a No.
  const mine = (a: { kind: string }) => host && a.kind === "visit";
  useEffect(() => {
    if (!view.players.some((p) => p.id === view.you)) return; // (who hosts isn't known before)
    for (const a of s.asks) if (!mine(a)) social.answer(a.from, false);
  }, [s.asks, view.you, host]);
  // (not once the Visit is ending: everyone is on the way home)
  const asks = view.status === "lobby" || (playing && !away) ? s.asks.filter(mine) : [];

  if (lost)
    return (
      <div className={`center ${PAGE} grid place-items-center p-4`}>
        <div className="win max-w-[480px] px-5 py-4">
          <p className="error mb-2 font-serif font-medium text-ko">Not saved: {lost.why}.</p>
          <p className="mb-3">
            {lost.others
              ? "If the others take your Hero home, the server's copy keeps what you earned. If not, it goes back to your save from before the Visit."
              : "What you earned on this Visit is lost. Your game goes back to your save from before it."}
          </p>
          <Command onClick={home}>Back to your world</Command>
          <Feedback className="mt-2" />
        </div>
      </div>
    );
  /** Before the players have the buttons nothing is lost by leaving. */
  const canLeave = !runner?.stats.readyAt || !!error;
  const leave = () => {
    if (view.status === "lobby") room.bye(); // (backing out: frees this place for someone else)
    home();
  };
  const problem = error ?? view.reason;
  return (
    <div className={GAME}>
      <canvas id="dqix-gl" ref={glCanvas} className={GL_CANVAS} />
      <canvas ref={canvas} className={OVER_CANVAS} />
      {storing && <Banner error>Not saved to the server yet: retrying</Banner>}
      {(view.status !== "playing" || screen) && !error && (
        <Cover>
          {view.status === "lobby" ? (
            <div className="who win relative mt-[19px] min-w-[260px] px-4 pt-4 pb-3">
              <NameTab>Visit {params.code}</NameTab>
              {view.players.map((p) => (
                <div key={p.id} className="flex justify-between gap-6">
                  <span>
                    {p.name}
                    {p.host && " (Host)"}
                  </span>
                  <span className="text-grey">{p.rtt === null ? "" : `${p.rtt} ms`}</span>
                </div>
              ))}
              {coming > 0 && <div className="text-grey">{coming} on the way</div>}
              {problem && (
                <p className="error mt-1 text-ko" data-urgent>
                  {problem}
                </p>
              )}
              {((host && view.players.length >= 2) || canLeave) && (
                <Menu
                  className="mt-2 border-t-2 border-white/15 pt-1.5"
                  items={[
                    ...(host && view.players.length >= 2 ? [{ label: "Start", onClick: start }] : []),
                    ...(canLeave ? [{ label: "Back to your world", onClick: leave }] : []),
                  ]}
                />
              )}
            </div>
          ) : (
            <div className="win flex flex-col items-center gap-2 px-5 py-3">
              {problem && <p className="error text-ko">{problem}</p>}
              <p className="font-serif font-medium">
                {view.status === "playing" ? screen : `Visit ${params.code}`}
              </p>
              {canLeave && <Command onClick={leave}>Back to your world</Command>}
            </div>
          )}
        </Cover>
      )}
      {playing && (
        <div className={`hud-tl absolute top-2 left-2 ${PARTY_W} ${HUD_PART}`} ref={hud.ref("party")}>
          <PartyCards party={game} />
        </div>
      )}
      {asks.length > 0 && (
        <div className={`${ASKS_AT} ${playing ? "z-10" : "z-[60]"}`}>
          <Asks
            asks={asks}
            answer={(a, yes) => social.answer(a.from, yes)}
            {...(playing && { note: "Everyone reloads for a moment; nothing earned is lost." })}
          />
        </div>
      )}
      <div className={`hud-tr ${HUD_TR}`}>
        {playing && <canvas className={`minimap ${MINIMAP} ${HUD_PART}`} ref={hud.ref("minimap")} />}
        {(view.status !== "lobby" || error) && (
          <div
            className={`who ${WHO} ${HUD_PART} flex flex-col items-end text-right`}
            ref={playing ? hud.ref("who") : undefined}
          >
            <div className="text-grey">
              Visit {params.code}, {view.status}
            </div>
            {playing && !away && <Command onClick={() => runner?.askEnd()}>End the party's Visit</Command>}
            {playing && !away && !host && (
              <Command
                onClick={() => {
                  runner?.askLeave();
                  setAway(LEAVING);
                }}
              >
                Leave the Visit
              </Command>
            )}
            {playing && away && <p data-urgent>{away}</p>}
            {problem && (
              <p className="error text-ko" data-urgent>
                {problem}
              </p>
            )}
            {error && <Command onClick={leave}>Back to your world</Command>}
          </div>
        )}
      </div>
      {playing && (
        <Chat
          lines={[...view.lines, ...s.lines].sort((a, b) => a.at - b.at)}
          you={s.you}
          canSend
          here="Visit"
          whisperTo={null}
          onSend={(m) => {
            if (m.scope === "whisper") social.whisper(m.to, m.text);
            // from a Visit only its Host can let one more in; asking to visit elsewhere waits for home
            else if (m.scope === "ask" && host && m.kind === "invite") social.ask(m.to, m.kind);
            else if (m.scope === "ask")
              social.tell(
                host ? "Back in your world first, to visit someone." : "Only the Host can invite here.",
              );
            else room.say(m.text); // (no Map chat on a Visit: the Visit's own)
          }}
        />
      )}
      {playing && <TouchControls />}
      <Controls />
    </div>
  );
}

/** The Visit page's URL for a Visit the Social room opened (an ask answered yes), with the Hero going. */
export function visitUrl(code: string, name: string, hero: string): string {
  return `/?${new URLSearchParams({ visit: code, name, hero })}`;
}

/**
 * A Visit from the page URL: ?visit=CODE&name=Ann&hero=ID (visitUrl;
 * without `hero` the page asks which Hero first),
 * and for a dev Visit (no accounts) host=1, and optionally players (Host:
 * start when that many are in), fps (0: uncapped), bot=0 (no Visit bot:
 * press through it yourself, or DQIX_INPUT; nothing is saved), delay, rtc,
 * utc (seconds east of UTC), wide (the wide side, 0-128), meet (a restart's
 * meeting spot, map,x,y,z: the Host's page), again=1 (the Host's page after a restart: start once all are back), and in dev DQIX_* variables for this player's console.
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
    again: q.get("again") === "1",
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
