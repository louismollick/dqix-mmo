import { heroTitle } from "@dqix-mmo/protocol/collection";
import { PORTRAIT } from "@dqix-mmo/protocol/heroes";
import { emptyCard, hasAdventureLog, resumeSlot } from "@dqix-mmo/protocol/save";
import { OPENING_SKIP_S, TITLE_WAIT_S } from "@dqix-mmo/protocol/shadow";
import { type ReactNode, useEffect, useRef, useState, useSyncExternalStore } from "react";
import { publishDqix } from "../dev";
import { type DisplayMode, displayEnv, loadDisplay, saveDisplay } from "../display";
import { GameAudio } from "../engine/audio";
import { type Engine, type EngineInput, type FrameContext, startEngine } from "../engine/engine";
import type { GameBuild } from "../game/build";
import { Canvassing } from "../game/canvass";
import { Ghosts, ghostTable } from "../game/ghosts";
import { readHero, readHeroAt, readMap } from "../game/hero";
import { engineHud, readEngineHud } from "../game/hud";
import { DS_BIT, trackKeys } from "../game/input";
import { ram } from "../game/ram";
import { DRAW_EVERY, inScene, OFFER_AFTER, sceneSkip } from "../game/scene";
import { structs } from "../game/structs";
import { MOVIE_AT, titleSkip } from "../game/title";
import type { LanguageChoice, LanguageSetup } from "../language";
import { openHero, type Token, uploadPortrait } from "../net/heroes";
import { MapRoomClient } from "../net/map-room";
import { type BootClock, type ShadowSaver, soloSaver } from "../net/shadow";
import { SocialClient } from "../net/social";
import { report } from "../report";
import { visitUrl } from "../visit/VisitView";
import { Controls } from "./Controls";
import { HudFrame } from "./hud-frame";
import { Banner, Command, Cover, GAME, GL_CANVAS, Menu, OVER_CANVAS, OVER_GAME } from "./kit";
import { SkipAsk, Skipping } from "./Skip";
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
 * in only before that.
 */
const HOLD_AT = 6780;

const DS_FPS = 59.8261;

/**
 * A new Hero's opening scenes can be skipped (game/scene.ts): X (Tab) or
 * START in one, or the Skip button, asks first ("ask", the game held), then
 * the scene runs unpaced, silent and mostly undrawn under a veil ("run")
 * until the player is back in control; the next scene asks again. Only in
 * the session that began from the empty card, once the Hero is named: the
 * server's copy lets that one run ahead of real time by OPENING_SKIP_S (the
 * page never goes further: unpaced only while within it).
 *   none: no scene; can: one that can be skipped; ask: asking; run: skipping.
 */
type Scene = "none" | "can" | "ask" | "run";

/** A Hero playing on this page: where its saves go, and the MMO layer's connections (opened when it starts). */
interface Session {
  /** The save it began from: null for a new Hero (the empty card), whose opening can be skipped. */
  save: Uint8Array | null;
  saver: ShadowSaver;
  room: MapRoomClient;
  social: SocialClient;
  /** The title its save earned (collection.ts), for its Hero card: again on every save. */
  title: ReturnType<typeof heroTitle>;
  /** A picture of the Hero is due (the first once they can walk, then after a save): when, at the soonest (ms). */
  portraitAt: number | null;
  /** When the last one was taken (ms). */
  portraitLast: number;
}

const startSession = (hero: { save: Uint8Array | null; saver: ShadowSaver }, token: Token): Session => ({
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

/** A Hero's save the title starts a new game from (character creation): none, or nothing in it to resume. */
const newGame = (save: Uint8Array | null) => !save || resumeSlot(save) === null;

/** The least time between two pictures of the Hero (ms): the Hero list shows the last. */
const PORTRAIT_EVERY = 2 * 60_000;

/**
 * The game, full window. With a Hero (`hero`, from ?hero=) it boots with
 * their save and plays at once. Without one it boots on the game's own title
 * screen, its logos and credits run unseen so its opening movie shows from the start,
 * with `title` over it (the sign-in window, or the Hero list): the
 * Hero picked there has their save put in the running game before START is
 * pressed (Engine.insertSave), as if it had been on the card all along, so
 * nothing reloads. Either way the page then presses through the game's own
 * title for the Hero, under black and unpaced (game/title.ts), into the field or
 * character creation. Once a Hero plays, the MMO layer comes over it (Social:
 * who's on this Map, asks to visit, chat): each frame it reads the local
 * Hero, keeps the Map room in sync and draws everyone else there as Ghosts.
 */
export function GameView(props: {
  /** The ROM's file: the game reads what it needs from it (engine/rom-reader.ts). */
  rom: Blob;
  build: GameBuild;
  token: Token;
  /** The engine's environment besides the display (App: what the server's copy needs, dev params). */
  env: Record<string, string>;
  /** The clock and DQVC week the game boots with (net/shadow.ts): a Hero picked on the title screen plays on it. */
  clock: BootClock;
  /** The language the game boots with (language.ts): its environment and files are this page's engine's. */
  language: LanguageSetup;
  /** The Hero to play from the start: their save, and where their saves go. Null: the title screen first. */
  hero: { save: Uint8Array | null; saver: ShadowSaver } | null;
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
  const skipLogos = !props.env.DQIX_INPUT;
  /** For a Hero in the URL, cover the controls from mount. The engine takes over on its first frame. */
  const cover = useRef<HTMLDivElement>(null);
  /** Skipping the opening's scenes (Scene): the frames' state, and React's copy for the windows. */
  const [scene, showScene] = useState<Scene>("none");
  const sceneNow = useRef<Scene>("none");
  /** The scene being skipped (game/scene.ts), while "run". */
  const skipping = useRef<ReturnType<typeof sceneSkip> | null>(null);
  const setScene = (next: Scene) => {
    if (sceneNow.current === next) return;
    sceneNow.current = next;
    showScene(next);
    skipping.current = next === "run" ? sceneSkip() : null;
    module.current?._dqix_set_unseen(next === "run" ? DRAW_EVERY : 0);
    void engine.current?.then((g) => {
      g.hold(next === "ask");
      if (next !== "run") g.fast(false);
    });
  };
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
    if (skipLogos) {
      skip.current = titleSkip(newGame(opened.save));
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
    /**
     * The input onFrame gave the game, and which of the player's buttons are the game's: lateInput adds
     * those pressed since (null: none are, a skip presses its own).
     */
    let mine: { input: EngineInput; mask: number } | null = null;
    const audio = new GameAudio();
    let lookKey = "";
    let canvassing: Canvassing | null = null;
    const ghosts = new Ghosts();
    let shown = display;
    let hudOn = false;
    let mod: FrameContext["module"] | null = null;
    /** The engine, once it runs (Engine.fast while a scene is skipped). */
    let game: Engine | null = null;
    /** The new Hero has been named (their opening's scenes follow): the name's keyboard has shown. */
    let named = false;
    /** A church save is stored: the opening is over, no more skips (the auto-save's quick saves come earlier, in the prologue). */
    let saved = false;
    /** A skip ended on the time the server's copy allows: none after it (the game, a little slower than real time, would soon be within again). */
    let spent = false;
    /** X or START held last frame (a press asks to skip once). */
    let asking = false;
    /** Frames a scene has shown in a row (the skip is offered after OFFER_AFTER). */
    let shownFor = 0;
    /** The game is covered (the logos and credits, the title skip): it runs unpaced and unseen meanwhile, as a skipped scene does. */
    let rushed = false;
    /**
     * Black over the game while `covered`, the game under it unpaced, one frame in DRAW_EVERY drawn, and
     * back at the DS's pace with every frame drawn the frame it isn't. The black lifts a frame later, on
     * the first drawn again: this one was undrawn.
     */
    const coverGame = (covered: boolean, m: FrameContext["module"]) => {
      const ended = rushed && !covered;
      if (game && rushed !== covered) {
        rushed = covered;
        game.fast(rushed);
        m._dqix_set_unseen(rushed ? DRAW_EVERY : 0);
      }
      if (cover.current) cover.current.hidden = !covered && !ended;
    };
    // Not in dev/e2e runs whose scripted presses (DQIX_INPUT) count on the game's own pace and pictures:
    // without a Hero, the logos and credits run under black, so the title shows its opening movie from the start;
    // a Hero named in the URL boots on the game's own title, pressed through under black too.
    if (props.hero && skipLogos) skip.current = titleSkip(newGame(props.hero.save));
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
      env: { ...displayEnv(display), ...props.language.env, ...props.env },
      files: props.language.files,
      onSave: (save) => {
        const s = live.current;
        if (!s) return;
        read.current = module.current?._dqix_quick_saves() ?? 0;
        // the title of the save the server keeps (not the title screen's backup copy)
        if (s.saver.push(save)) {
          if (hasAdventureLog(save)) saved = true;
          s.title = heroTitle(save);
          s.portraitAt ??= Math.max(Date.now(), s.portraitLast + PORTRAIT_EVERY); // (one due already stays as it is)
        }
      },
      lateInput() {
        if (!keys || !mine) return null;
        const { keys: pressed, sticks } = keys.read();
        return { ...mine.input, keys: mine.input.keys | (pressed & mine.mask), sticks };
      },
      onFrame(f) {
        // (whether the engine drew its canvas this frame, before a switch to Classic below changes what it says)
        const glDrawn = f.module._dqix_gl_presented() === 1;
        mod = f.module;
        mine = null;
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
        if (sceneNow.current !== "run" && !rushed) audio.push(f.audio); // (a skipped scene, the covered title: silent)
        const s = live.current;
        if (import.meta.env.DEV) publishDqix(f.module, s); // for e2e scripts
        // The title screen: no Hero yet, no input (the journal keeps every frame for the server's copy),
        // and held before its menu reads the card, until one is picked.
        if (!s) {
          coverGame(skipLogos && gameFrame(f.module) < MOVIE_AT, f.module);
          if (f.drawn) screens.draw(f.screen, [], f.layout);
          if (gameFrame(f.module) >= HOLD_AT) void engine.current?.then((g) => !live.current && g.hold(true));
          return;
        }
        const { saver, room, social } = s;
        saver.frame(f.module, f.frame);
        keys ??= trackKeys();
        const map = readMap(f.module);
        room.setMap(map);
        const hero = readHero(f.module);
        const src = engineHud(f.module, f); // (once a frame: reading it moves the Hero's mark on)
        const flags = readEngineHud(src.hud);
        if (flags.nameKeys) named = true;
        const at = gameFrame(f.module);
        // skips only while within how far ahead of real time the server's copy lets this session run (a margin of 30 s)
        const within = at - ((Date.now() - props.clock.at) / 1000) * DS_FPS < (OPENING_SKIP_S - 30) * DS_FPS;
        if (sceneNow.current === "run") {
          const keys = skipping.current?.({ hud: flags, free: !!hero }, at, at % DRAW_EVERY === 0) ?? null;
          if (!within) spent = true;
          if (keys === null || spent) setScene("none");
          else {
            game?.fast(true);
            f.setInput({ keys, sticks: { lx: 0, ly: 0, rx: 0 }, pointer: null, touch: null });
            room.tick();
            // the frames drawn are shown under the veil, and the HUD keeps up (its rules hide it in scenes)
            if (at % DRAW_EVERY === 0) {
              screens.draw(f.screen, [], f.layout);
              hud.tick(src, map, readHeroAt(f.module), [], f.layout ? [] : screens.classicScreens);
            }
            return;
          }
        }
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
        const labels = ghosts.tick(
          ghostTable(f.module),
          structs(f.module),
          players,
          you,
          hero?.state ?? null,
          performance.now(),
        );
        if (f.drawn) screens.draw(f.screen, labels, f.layout); // (a skipped frame: the last picture stays)
        // A picture of the Hero for the Hero list, when one is due and they have stood free in full view
        // a moment (the picture fades in after a load); not one that came out (nearly) black.
        free = hero ? free + 1 : 0;
        // (a frame whose picture is the last one's draws nothing on the GPU canvas: nothing to read there)
        if (free >= 90 && f.drawn && glDrawn && s.portraitAt !== null && Date.now() >= s.portraitAt) {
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
        const step = skip.current?.(ram(f.module), gameFrame(f.module), f.layout?.[14] ?? null) ?? null;
        if (step === null) skip.current = null;
        let mask = ~0;
        if (sceneNow.current !== "ask") {
          shownFor = inScene({ hud: flags, free: !!hero }) ? shownFor + 1 : 0;
          const can =
            s.save === null &&
            named &&
            !saved &&
            step === null &&
            within &&
            !spent &&
            shownFor >= OFFER_AFTER;
          setScene(can ? "can" : "none");
          const ask = (1 << DS_BIT.x) | (1 << DS_BIT.start);
          const asks = (input.keys & ask) !== 0;
          if (can && asks && !asking) setScene("ask");
          asking = asks;
          if (can) {
            input.keys &= ~ask; // (they ask: not the game's)
            mask = ~ask;
          }
        }
        // The title skip under the cover (no scene skip meanwhile: `can` needs no step), and meanwhile
        // the player's buttons, stick and stylus are not the game's.
        coverGame(step !== null, f.module);
        mine = step === null ? { input, mask } : null;
        f.setInput(
          step !== null ? { keys: step, sticks: { lx: 0, ly: 0, rx: 0 }, pointer: null, touch: null } : input,
        );
        const dots = [...players.values()].flatMap((p) =>
          p.id !== you && p.state ? [{ x: p.state.x, z: p.state.z, mate: false }] : [],
        );
        hud.tick(src, map, readHeroAt(f.module), dots, f.layout ? [] : screens.classicScreens);
        canvassing ??= new Canvassing(f.module);
        canvassing.tick(f.frame, players.values(), (card) => room.sendCard(card));
      },
    });
    void engine.current.then((g) => {
      game = g;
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

  // The window over the title screen (a TitleWindow: it says whether it turns with the game's page) sits outside that page.
  return (
    <>
      <div className={GAME}>
        <canvas id="dqix-gl" ref={glCanvas} className={GL_CANVAS} />
        <canvas ref={canvas} className={OVER_CANVAS} />
        {/* (over the HUD too: nothing of the Hero's shows before their game does; none once the game failed, under its error) */}
        {!error && (
          <div
            ref={cover}
            hidden={!props.hero || !skipLogos}
            className="title-cover absolute inset-0 z-30 bg-black"
          />
        )}
        {error && <Banner error>{error}</Banner>}
        {scene === "can" && (
          // (on a touch screen: tapped, or its X; the HUD's minimap is away in scenes)
          <Command
            onClick={() => setScene("ask")}
            className={`absolute top-3 right-4 z-30 font-serif text-lg font-medium ${OVER_GAME}`}
          >
            Skip<span className="pointer-coarse:hidden"> (Tab)</span>
          </Command>
        )}
        {scene === "ask" && <SkipAsk answer={(yes) => setScene(yes ? "run" : "can")} />}
        {scene === "run" && <Skipping />}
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
            language={props.language.choice}
          />
        )}
      </div>
      {!session && props.title?.(play)}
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
  /** The language the game started with (the Controls panel changes the next start's). */
  language: LanguageChoice;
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
  const stopped = saving !== "ok" && saving !== "failing";
  /** The player answered No to restarting: the game goes on, with a line that it isn't saved. */
  const [playOn, setPlayOn] = useState(false);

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
      {stopped &&
        (playOn ? (
          !error && <Banner error>Not saving</Banner> // (an error, in the same place, says why already)
        ) : (
          // Yes reloads this Hero from its newest stored save; No plays on, unsaved
          <Cover>
            <div className="win max-w-[480px] px-5 py-4 font-serif font-medium">
              <p>{saving}</p>
              <p className="mt-3">Restart now?</p>
              <Menu
                row
                className="mt-1"
                items={[
                  { label: "Yes", onClick: () => location.reload() },
                  { label: "No", onClick: () => setPlayOn(true) },
                ]}
              />
            </div>
          </Cover>
        ))}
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
      <Controls display={props.display} language={props.language} />
    </>
  );
}
