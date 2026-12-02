import { heroTitle } from "@dqix-mmo/protocol/collection";
import { dqvcEnv } from "@dqix-mmo/protocol/dqvc";
import { useEffect, useRef, useState, useSyncExternalStore } from "react";
import { type DisplayMode, displayEnv, loadDisplay, saveDisplay } from "../display";
import { GameAudio } from "../engine/audio";
import { type FrameContext, startEngine } from "../engine/engine";
import type { GameBuild } from "../game/build";
import { Canvassing } from "../game/canvass";
import { Ghosts, ghostTable } from "../game/ghosts";
import { readHero, readHeroAt, readMap } from "../game/hero";
import { engineHud } from "../game/hud";
import { trackKeys } from "../game/input";
import type { Saver } from "../net/heroes";
import { MapRoomClient } from "../net/map-room";
import { ShadowSaver } from "../net/shadow";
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

/** Resolves once `done()` holds (checked 10 times a second). */
const until = (done: () => boolean) =>
  new Promise<void>((resolve) => {
    const check = () => (done() ? resolve() : setTimeout(check, 100));
    check();
  });

/**
 * The game, full window, with the MMO layer over it (Social: who's on this
 * Map, asks to visit, chat). Each frame it reads the local Hero, keeps the Map room in sync and
 * draws everyone else there as Ghosts.
 */
export function GameView(props: {
  rom: Uint8Array;
  save: Uint8Array | null;
  /** Where the Hero's saves go as the game writes them: the server, or its shadow (net/shadow.ts). */
  saver: Saver;
  build: GameBuild;
  /** DQVC's week by the server's calendar: the built-in Wi-Fi serves its stock (protocol dqvc.ts). */
  dqvcWeek: number;
  token: () => Promise<string | null>;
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
  const [room] = useState(() => new MapRoomClient(props.token));
  const [hud] = useState(() => new HudFrame());
  const [social] = useState(() => new SocialClient(props.token));
  const [picked, pick] = useState<Picked | null>(null);
  const view = useSyncExternalStore(
    (fn) => room.subscribe(fn),
    () => room.current,
  );
  const [error, setError] = useState<string | null>(null);
  /** The engine, once it runs (for the quick save before a Visit). */
  const engine = useRef<FrameContext["module"] | null>(null);
  /** The engine's quick-save count when the page last read the card (onSave): it holds those. */
  const read = useRef(0);
  /** Going to a Visit: the quick save it starts from is being made. */
  const [leaving, setLeaving] = useState(false);
  /**
   * To the Visit page, once a quick save of right now is written and stored:
   * that page opens the Hero from the server and boots from it, so nothing
   * since the last church is lost. The engine makes it once the player is
   * free to walk (out of menus, lines and battles).
   */
  const going = useRef(false);
  const go = async (url: string) => {
    if (going.current) return; // (one Visit at a time: a second yes waits for the next)
    going.current = true;
    setLeaving(true);
    try {
      const m = engine.current;
      if (m) {
        const [made, failed] = [m._dqix_quick_saves(), m._dqix_quick_saves_failed()];
        m._dqix_quick_save();
        await until(() => m._dqix_quick_saves() > made || m._dqix_quick_saves_failed() > failed);
        // the page has read the card with it (engine.ts reads it every 2 s); without one, the save stored before
        if (m._dqix_quick_saves() > made) await until(() => read.current > made);
      }
      await props.saver.settled();
      location.assign(url);
    } catch (e) {
      going.current = false;
      setLeaving(false);
      setError(String(e));
    }
  };
  const saving = useSyncExternalStore(
    (fn) => {
      props.saver.onChange = fn;
      return () => {
        props.saver.onChange = () => {};
      };
    },
    () => props.saver.stopped ?? (props.saver.failing ? "failing" : "ok"),
  );

  // An ask was answered yes (ours or theirs): both already said so, so off to the Visit.
  useEffect(
    () => social.onVisit((v) => void go(visitUrl(v.code, social.card?.name ?? "Player", props.saver.id))),
    [],
  );

  useEffect(() => {
    const el = canvas.current;
    if (!el) return;
    const gl = glCanvas.current;
    if (!gl) return;
    const screens = new Screens(el);
    screens.onPlate = (id, at) => pick({ id, at });
    const keys = trackKeys();
    const audio = new GameAudio();
    let lookKey = "";
    /** The title our save earned (collection.ts), for our Hero card: again on every save. */
    let title = heroTitle(props.save);
    let canvassing: Canvassing | null = null;
    const ghosts = new Ghosts();
    let shown = display;
    let hudOn = false;
    let mod: FrameContext["module"] | null = null;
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
    startEngine({
      canvas: gl,
      glueUrl: props.build.glueUrl,
      wasm: props.build.wasm,
      rom: props.rom,
      extract: props.build.extract,
      fonts: props.build.fonts,
      save: props.save,
      env: {
        ...displayEnv(display),
        // the built-in Wi-Fi (DQVC at the Quester's Rest), on the server's week
        ...dqvcEnv(props.dqvcWeek),
        // e2e scripts pass scripted presses as ?DQIX_INPUT= (engine/runtime/input.c format) and the like
        ...(import.meta.env.DEV && Object.fromEntries(new URLSearchParams(location.search).entries())),
        // A game the server's shadow follows: the journal on, and the clock and culling both copies share (last: nothing overrides them).
        ...(props.saver instanceof ShadowSaver && props.saver.env),
      },
      onSave: (save) => {
        read.current = engine.current?._dqix_quick_saves() ?? 0;
        // the title of the save the server keeps (not the title screen's backup copy)
        if (props.saver.push(save)) title = heroTitle(save);
      },
      onFrame(f) {
        mod = f.module;
        engine.current = f.module;
        if (props.saver instanceof ShadowSaver) props.saver.frame(f.module, f.frame);
        if (!hudOn) {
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
        if (import.meta.env.DEV)
          Object.assign(window, { __dqix: { module: f.module, room, social, saver: props.saver } }); // for e2e scripts
        const map = readMap(f.module);
        room.setMap(map);
        const hero = readHero(f.module);
        if (hero) {
          const key = JSON.stringify(hero.look) + title;
          if (key !== lookKey) {
            lookKey = key;
            const id = props.saver.id;
            room.sendLook({ ...hero.look, title, hero: id });
            const { name, vocation, level } = hero.look;
            social.sendHero({ name, vocation, level, title, hero: id });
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
        f.setInput({ ...keys.read(), pointer: screens.pointer, touch: screens.touch });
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
    }).catch((e: unknown) => {
      report("engine", e);
      setError(String(e));
    });
    return () => {
      removeEventListener("keydown", typed, { capture: true });
      keys.dispose();
      audio.dispose();
      screens.dispose();
      hud.dispose();
      room.close();
      social.close();
    };
  }, []);

  return (
    <div className={GAME}>
      <canvas id="dqix-gl" ref={glCanvas} className={GL_CANVAS} />
      <canvas ref={canvas} className={OVER_CANVAS} />
      <PageBar
        bar={(el) => {
          hud.pageBar = el;
        }}
      />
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
        hud={hud}
        picked={picked}
        pick={pick}
        leaving={leaving}
      />
      <TouchControls />
      <Controls
        display={{
          mode: running,
          set: (next) => {
            saveDisplay(next);
            switchTo.current = next;
          },
        }}
      />
    </div>
  );
}
