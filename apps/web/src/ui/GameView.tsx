import { heroTitle } from "@dqix-mmo/protocol/collection";
import { PORTRAIT } from "@dqix-mmo/protocol/heroes";
import { emptyCard } from "@dqix-mmo/protocol/save";
import { TITLE_WAIT_S } from "@dqix-mmo/protocol/shadow";
import { type ReactNode, useEffect, useRef, useState, useSyncExternalStore } from "react";
import { type DisplayMode, displayEnv, loadDisplay, saveDisplay } from "../display";
import { GameAudio } from "../engine/audio";
import { type Engine, type FrameContext, startEngine } from "../engine/engine";
import type { GameBuild } from "../game/build";
import { Canvassing } from "../game/canvass";
import { Ghosts, ghostTable } from "../game/ghosts";
import { readHero, readHeroAt, readMap } from "../game/hero";
import { engineHud } from "../game/hud";
import { trackKeys } from "../game/input";
import { ram } from "../game/ram";
import { titleSkip } from "../game/title";
import { openHero, type Saver, type Token, uploadPortrait } from "../net/heroes";
import { MapRoomClient } from "../net/map-room";
import { type BootClock, ShadowSaver, soloSaver } from "../net/shadow";
import { SocialClient } from "../net/social";
import { report } from "../report";
import { visitUrl } from "../visit/VisitView";
import { Controls } from "./Controls";
import { Feedback } from "./Feedback";
import { HudFrame } from "./hud-frame";
import { Banner, Command, Cover, GAME, GL_CANVAS, OVER_CANVAS, PageBar } from "./kit";
import { type Picked, Social } from "./Social";
import { Screens } from "./screens";
import { TouchControls } from "./TouchControls";

/** The game's own frame count (dqix_frame: the journal's). */
const gameFrame = (m: FrameContext["module"]) => m.HEAPU32[m._dqix_frame() >> 2] ?? 0;

/** Resolves once `done()` holds (checked 10 times a second). */
const until = (done: () => boolean) =>
  new Promise<void>((resolve) => {
    const check = () => (done() ? resolve() : setTimeout(check, 100));
    check();
  });

/**
 * Where the title screen holds the game until a Hero is picked, when nothing
 * is pressed: on its logo, at the end of its opening movie (about two
 * minutes). Its menu reads the card at frame 7003, and a Hero's save can go
 * in only before that (docs/spikes/title-save-swap.md).
 */
const HOLD_AT = 6780;

/** A Hero playing on this page: where its saves go, and the MMO layer's connections (opened when it starts). */
interface Session {
  saver: Saver;
  room: MapRoomClient;
  social: SocialClient;
  /** The title its save earned (collection.ts), for its Hero card: again on every save. */
  title: ReturnType<typeof heroTitle>;
  /** A picture of the Hero is due (the first once they can walk, then after a save): when, at the soonest (ms). */
  portraitAt: number | null;
  /** When the last one was taken (ms). */
  portraitLast: number;
}

const startSession = (hero: { save: Uint8Array | null; saver: Saver }, token: Token): Session => ({
  ...hero,
  room: new MapRoomClient(token),
  social: new SocialClient(token),
  title: heroTitle(hero.save),
  portraitAt: 0,
  portraitLast: 0,
});

/** A picture's mean brightness (0-255). */
function brightness(c: HTMLCanvasElement): number {
  const px = c.getContext("2d")?.getImageData(0, 0, c.width, c.height).data ?? new Uint8ClampedArray(4);
  let sum = 0;
  for (let i = 0; i < px.length; i += 4) sum += (px[i] ?? 0) + (px[i + 1] ?? 0) + (px[i + 2] ?? 0);
  return sum / (px.length / 4) / 3;
}

/** The least time between two pictures of the Hero (ms): the Hero list shows the last. */
const PORTRAIT_EVERY = 2 * 60_000;

/**
 * The game, full window. With a Hero (`hero`, from ?hero=) it boots with
 * their save and plays at once. Without one it boots on the game's own title
 * screen with `title` over it (the sign-in window, or the Hero list): the
 * Hero picked there has their save put in the running game before START is
 * pressed (Engine.insertSave), as if it had been on the card all along, so
 * nothing reloads. Either way the page then presses through the game's own
 * title for the Hero, under black (game/title.ts), into the field or
 * character creation. Once a Hero plays, the MMO layer comes over it (Social:
 * who's on this Map, asks to visit, chat): each frame it reads the local
 * Hero, keeps the Map room in sync and draws everyone else there as Ghosts.
 */
export function GameView(props: {
  rom: Uint8Array;
  build: GameBuild;
  token: Token;
  /** The engine's environment besides the display (App: what the server's copy needs, dev params). */
  env: Record<string, string>;
  /** The clock and DQVC week the game boots with (net/shadow.ts): a Hero picked on the title screen plays on it. */
  clock: BootClock;
  /** The Hero to play from the start: their save, and where their saves go. Null: the title screen first. */
  hero: { save: Uint8Array | null; saver: Saver } | null;
  /** Over the title screen while no Hero plays; `play` starts one (rejects with why it couldn't). */
  title?: (play: (id: string) => Promise<void>) => ReactNode;
}) {
  const canvas = useRef<HTMLCanvasElement>(null);
  /** Enhanced: the engine draws into #dqix-gl, `canvas` over it carries the nameplates. */
  const glCanvas = useRef<HTMLCanvasElement>(null);
  /** The display setting the engine starts with (display.ts). */
  const [display] = useState(loadDisplay);
  /** A switch the player asked for, for the engine's next frame (null: none). */
  const switchTo = useRef<DisplayMode | null>(null);
  /** What the engine draws now: Classic too when Enhanced can't be (no WebGL2, the GPU dropped the page). */
  const [running, setRunning] = useState<DisplayMode>(display);
  const [hud] = useState(() => new HudFrame());
  const [error, setError] = useState<string | null>(null);
  /** The engine's module, once it runs (for the quick save before a Visit). */
  const module = useRef<FrameContext["module"] | null>(null);
  /** The engine, starting (it rejects with why it couldn't). */
  const engine = useRef<Promise<Engine> | null>(null);
  /** The engine's quick-save count when the page last read the card (onSave): it holds those. */
  const read = useRef(0);
  /** The game's own title pressed through for the Hero playing (game/title.ts), until it's over; null: not, or done. */
  const skip = useRef<ReturnType<typeof titleSkip> | null>(null);
  /** Black over the game while `skip` says so (shown and hidden from the engine's frames, not a render later). */
  const cover = useRef<HTMLDivElement>(null);
  const [session, setSession] = useState<Session | null>(() =>
    props.hero ? startSession(props.hero, props.token) : null,
  );
  /** The session, for the engine's frames. */
  const live = useRef(session);
  /** A click on a Ghost's nameplate (Playing picks it). */
  const plate = useRef<((p: Picked) => void) | null>(null);

  /** The Hero picked on the title screen: their save into the running game, then they play. */
  const play = async (id: string) => {
    const q = new URLSearchParams(location.search);
    q.set("hero", id);
    // Too long on the title for the server's copy to take this clock, or START already
    // pressed (the game has read its card): the Hero's game from power-on instead.
    const again = () => location.assign(`?${q}`);
    if (Date.now() - props.clock.at > (TITLE_WAIT_S - 2 * 60) * 1000) return again();
    const g = await engine.current; // (the list can show before the engine runs)
    if (!g) throw new Error("The game isn't running.");
    const opened = await openHero(props.token, id);
    if (!g.insertSave(opened.save ?? emptyCard())) return again();
    if (!props.env.DQIX_INPUT) {
      skip.current = titleSkip(true);
      if (cover.current) cover.current.hidden = false; // (before the list goes: never the title between them)
    }
    g.hold(false);
    history.replaceState(null, "", `?${q}`);
    const s = startSession({ save: opened.save, saver: soloSaver(opened, props.clock) }, props.token);
    live.current = s;
    setSession(s);
  };

  useEffect(() => {
    const el = canvas.current;
    if (!el) return;
    const gl = glCanvas.current;
    if (!gl) return;
    const screens = new Screens(el);
    const portrait = Object.assign(document.createElement("canvas"), PORTRAIT);
    /** Frames the Hero has been free to walk in a row. */
    let free = 0;
    screens.onPlate = (id, at) => plate.current?.({ id, at });
    /** The player's keys and controller: the game's only once a Hero plays (the title's window has the keyboard until then). */
    let keys: ReturnType<typeof trackKeys> | null = null;
    const audio = new GameAudio();
    let lookKey = "";
    let canvassing: Canvassing | null = null;
    const ghosts = new Ghosts();
    let shown = display;
    let hudOn = false;
    let mod: FrameContext["module"] | null = null;
    // A Hero named in the URL boots on the game's own title: pressed through too (not in dev/e2e runs whose scripted presses do it).
    if (props.hero && !props.env.DQIX_INPUT) skip.current = titleSkip(false);
    // A new character's name: the keys typed press the game's own keyboard's keys (engine/runtime/name_keys.c),
    // before game/input.ts takes them for buttons.
    const typed = (e: KeyboardEvent) => {
      if (
        !hud.typing ||
        !mod ||
        e.ctrlKey ||
        e.metaKey ||
        e.altKey ||
        e.target instanceof HTMLInputElement ||
        e.target instanceof HTMLTextAreaElement // (feedback, ui/Feedback.tsx)
      )
        return;
      const c =
        e.key === "Backspace"
          ? 8
          : e.key === "Enter"
            ? 10
            : [...e.key].length === 1
              ? e.key.codePointAt(0)
              : undefined;
      if (c === undefined) return;
      e.preventDefault();
      e.stopImmediatePropagation();
      if (!e.repeat || c === 8) mod._dqix_type(c);
    };
    addEventListener("keydown", typed, { capture: true });
    engine.current = startEngine({
      canvas: gl,
      glueUrl: props.build.glueUrl,
      wasm: props.build.wasm,
      rom: props.rom,
      extract: props.build.extract,
      fonts: props.build.fonts,
      // a new game starts from the card as the game sets it up, as the server's copy's does (save.ts emptyCard)
      save: props.hero?.save ?? emptyCard(),
      env: { ...displayEnv(display), ...props.env },
      onSave: (save) => {
        const s = live.current;
        if (!s) return;
        read.current = module.current?._dqix_quick_saves() ?? 0;
        // the title of the save the server keeps (not the title screen's backup copy)
        if (s.saver.push(save)) {
          s.title = heroTitle(save);
          s.portraitAt ??= Math.max(Date.now(), s.portraitLast + PORTRAIT_EVERY); // (one due already stays as it is)
        }
      },
      onFrame(f) {
        mod = f.module;
        module.current = f.module;
        if (!hudOn) {
          // our one screen, as the game's: no touch screen with a START nobody can press
          hudOn = true;
          f.module._dqix_set_hud(1);
        }
        if (switchTo.current) {
          f.module._dqix_set_enhanced(switchTo.current === "enhanced" ? 1 : 0);
          switchTo.current = null;
        }
        const now = f.module._dqix_gl_enhanced() ? "enhanced" : "classic";
        if (now !== shown) {
          shown = now;
          setRunning(now);
        }
        audio.push(f.audio);
        const s = live.current;
        if (import.meta.env.DEV)
          Object.assign(window, {
            __dqix: { module: f.module, room: s?.room, social: s?.social, saver: s?.saver }, // for e2e scripts
          });
        // The title screen: no Hero yet, no input (the journal keeps every frame for the server's copy),
        // and held before its menu reads the card, until one is picked.
        if (!s) {
          screens.draw(f.screen, [], f.layout);
          if (gameFrame(f.module) >= HOLD_AT) void engine.current?.then((g) => !live.current && g.hold(true));
          return;
        }
        const { saver, room, social } = s;
        if (saver instanceof ShadowSaver) saver.frame(f.module, f.frame);
        else f.module._dqix_journal_take(); // no server's copy to send it to: not piling up in the engine
        keys ??= trackKeys();
        const map = readMap(f.module);
        room.setMap(map);
        const hero = readHero(f.module);
        if (hero) {
          const key = JSON.stringify(hero.look) + s.title;
          if (key !== lookKey) {
            lookKey = key;
            const id = saver.id;
            room.sendLook({ ...hero.look, title: s.title, hero: id });
            const { name, vocation, level } = hero.look;
            social.sendHero({ name, vocation, level, title: s.title, hero: id });
          }
          room.sendState(hero.state);
        }
        room.tick();
        const { players, you } = room.current;
        screens.draw(
          f.screen,
          ghosts.tick(ghostTable(f.module), players, you, hero?.state ?? null, performance.now()),
          f.layout,
        );
        // A picture of the Hero for the Hero list, when one is due and they have stood free in full view
        // a moment (the picture fades in after a load); not one that came out (nearly) black.
        free = hero ? free + 1 : 0;
        if (free >= 90 && s.portraitAt !== null && Date.now() >= s.portraitAt) {
          const box = new Int32Array(f.module.HEAPU8.buffer, f.module._dqix_hero_box(), 4);
          if (screens.portrait(box, gl, portrait)) {
            const now = Date.now();
            if (brightness(portrait) < 12)
              s.portraitAt = now + 5000; // dark: again in a moment
            else {
              s.portraitAt = null;
              s.portraitLast = now;
              portrait.toBlob(
                async (jpeg) => {
                  // (not stored, e.g. offline: again in a while)
                  const stored = jpeg && (await uploadPortrait(props.token, saver.id, saver.lease, jpeg));
                  if (!stored && !saver.stopped) s.portraitAt ??= Date.now() + 30_000; // (stopped: not ours any more)
                },
                "image/jpeg",
                0.85,
              );
            }
          }
        }
        const input = { ...keys.read(), pointer: screens.pointer, touch: screens.touch };
        const step = skip.current?.(ram(f.module), gameFrame(f.module)) ?? null;
        if (!step) skip.current = null;
        if (cover.current) cover.current.hidden = !step?.cover;
        // (meanwhile the player's buttons, stick and stylus are not the game's)
        f.setInput(
          step ? { keys: step.keys, sticks: { lx: 0, ly: 0, rx: 0 }, pointer: null, touch: null } : input,
        );
        const dots = [...players.values()].flatMap((p) =>
          p.id !== you && p.state ? [{ x: p.state.x, z: p.state.z, mate: false }] : [],
        );
        hud.tick(
          engineHud(f.module, f),
          map,
          readHeroAt(f.module),
          dots,
          f.layout ? [] : screens.classicScreens,
        );
        canvassing ??= new Canvassing(f.module);
        canvassing.tick(f.frame, players.values(), (card) => room.sendCard(card));
      },
    });
    engine.current.catch((e: unknown) => {
      report("engine", e);
      setError(String(e));
    });
    return () => {
      removeEventListener("keydown", typed, { capture: true });
      keys?.dispose();
      audio.dispose();
      screens.dispose();
      hud.dispose();
    };
  }, []);

  // The window over the title screen sits outside the game's page: that page turns sideways on a phone held upright (styles.css), the window shouldn't.
  return (
    <>
      <div className={GAME}>
        <canvas id="dqix-gl" ref={glCanvas} className={GL_CANVAS} />
        <canvas ref={canvas} className={OVER_CANVAS} />
        <PageBar
          bar={(el) => {
            hud.pageBar = el;
          }}
        />
        <div ref={cover} hidden className="title-cover absolute inset-0 bg-black" />
        {error && <Banner error>{error}</Banner>}
        {session && (
          <Playing
            session={session}
            hud={hud}
            token={props.token}
            module={module}
            read={read}
            plate={plate}
            display={{
              mode: running,
              set: (next) => {
                saveDisplay(next);
                switchTo.current = next;
              },
            }}
          />
        )}
      </div>
      {!session && props.title && (
        // (scrolls when the window is taller than the screen, its top still reachable)
        <div className="fixed inset-0 overflow-y-auto bg-black/35">
          <div className="grid min-h-full place-items-center p-4">{props.title(play)}</div>
        </div>
      )}
    </>
  );
}

/** The MMO layer over a Hero's game, and what the page says about its saves and Visits. */
function Playing(props: {
  session: Session;
  hud: HudFrame;
  token: Token;
  module: { current: FrameContext["module"] | null };
  read: { current: number };
  plate: { current: ((p: Picked) => void) | null };
  display: { mode: DisplayMode; set: (mode: DisplayMode) => void };
}) {
  const { saver, room, social } = props.session;
  const [picked, pick] = useState<Picked | null>(null);
  props.plate.current = pick;
  const view = useSyncExternalStore(
    (fn) => room.subscribe(fn),
    () => room.current,
  );
  const [error, setError] = useState<string | null>(null);
  /** Going to a Visit: the quick save it starts from is being made. */
  const [leaving, setLeaving] = useState(false);
  /**
   * To the Visit page, once a quick save of right now is written and stored:
   * that page opens the Hero from the server and boots from it, so nothing
   * since the last save is lost. The engine makes it once the player is
   * free to walk (out of menus, lines and battles).
   */
  const going = useRef(false);
  const go = async (url: string) => {
    if (going.current) return; // (one Visit at a time: a second yes waits for the next)
    going.current = true;
    setLeaving(true);
    try {
      const m = props.module.current;
      if (m) {
        const [made, failed] = [m._dqix_quick_saves(), m._dqix_quick_saves_failed()];
        m._dqix_quick_save();
        await until(() => m._dqix_quick_saves() > made || m._dqix_quick_saves_failed() > failed);
        // the page has read the card with it (engine.ts reads it every 2 s); without one, the save stored before
        if (m._dqix_quick_saves() > made) await until(() => props.read.current > made);
      }
      await saver.settled();
      location.assign(url);
    } catch (e) {
      going.current = false;
      setLeaving(false);
      setError(String(e));
    }
  };
  const saving = useSyncExternalStore(
    (fn) => {
      saver.onChange = fn;
      return () => {
        saver.onChange = () => {};
      };
    },
    () => saver.stopped ?? (saver.failing ? "failing" : "ok"),
  );

  // An ask was answered yes (ours or theirs): both already said so, so off to the Visit.
  useEffect(
    () => social.onVisit((v) => void go(visitUrl(v.code, social.card?.name ?? "Player", saver.id))),
    [],
  );
  useEffect(
    () => () => {
      room.close();
      social.close();
    },
    [],
  );

  return (
    <>
      {error && <Banner error>{error}</Banner>}
      {saving === "failing" && <Banner error>Not saved to the server yet: retrying</Banner>}
      {leaving && (saving === "ok" || saving === "failing") && (
        <Banner>Saving before the Visit (once you're out of menus and battles)</Banner>
      )}
      {saving !== "ok" && saving !== "failing" && (
        <Cover>
          <div className="win max-w-[480px] px-5 py-4">
            <p className="mb-3 font-serif font-medium">{saving}</p>
            <Command onClick={() => location.replace("/")}>Your Heroes</Command>
            <Feedback className="mt-2" />
          </div>
        </Cover>
      )}
      <Social
        token={props.token}
        room={room}
        view={view}
        social={social}
        hud={props.hud}
        picked={picked}
        pick={pick}
        leaving={leaving}
      />
      <TouchControls />
      <Controls display={props.display} />
    </>
  );
}
