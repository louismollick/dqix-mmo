import { SOCIAL_LIMITS } from "@dqix-mmo/protocol/social";
import { useEffect, useRef, useState, useSyncExternalStore } from "react";
import { type DisplayMode, displayEnv, loadDisplay, saveDisplay } from "../display";
import { GameAudio } from "../engine/audio";
import { startEngine } from "../engine/engine";
import type { GameBuild } from "../game/build";
import { Canvassing } from "../game/canvass";
import { Ghosts, ghostTable } from "../game/ghosts";
import { readHero, readHeroAt, readMap } from "../game/hero";
import { trackKeys } from "../game/input";
import { MapRoomClient } from "../net/map-room";
import { SocialClient } from "../net/social";
import { writeFile } from "../storage";
import { visitUrl } from "../visit/VisitView";
import { Controls } from "./Controls";
import { HudFrame } from "./hud-frame";
import { type Picked, Social, type VisitAsk } from "./Social";
import { Screens } from "./screens";

/**
 * The game, full window, with the MMO layer over it (Social: who's on this
 * Map, the Party, chat). Each frame it reads the local Hero, keeps the Map room in sync and
 * draws everyone else there as Ghosts.
 */
export function GameView(props: {
  rom: Uint8Array;
  save: Uint8Array | null;
  build: GameBuild;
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
  /** A Visit this player is asked to join, or null. */
  const [ask, setAsk] = useState<VisitAsk | null>(null);
  const askRef = useRef<VisitAsk | null>(null);
  askRef.current = ask;
  const view = useSyncExternalStore(
    (fn) => room.subscribe(fn),
    () => room.current,
  );
  const [error, setError] = useState<string | null>(null);

  // The Party's leader started a Visit: the leader goes (they asked), the others are asked.
  useEffect(
    () =>
      social.onVisit((v) => {
        const you = social.current.you;
        const name = (id: string) => v.party?.members.find((m) => m.id === id)?.hero?.name ?? "Player";
        const url = visitUrl(v.code, name(you ?? ""));
        if (v.host === you) return location.assign(url);
        const asked: VisitAsk = { code: v.code, host: name(v.host), url };
        setAsk(asked);
        // Not answering is a No, so the Host isn't left waiting.
        setTimeout(() => {
          if (askRef.current !== asked) return;
          social.declineVisit(asked.code);
          setAsk(null);
        }, SOCIAL_LIMITS.inviteMs);
      }),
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
    let canvassing: Canvassing | null = null;
    const ghosts = new Ghosts();
    let shown = display;
    let hudOn = false;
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
        // e2e scripts pass scripted presses as ?DQIX_INPUT= (engine/runtime/input.c format) and the like
        ...(import.meta.env.DEV && Object.fromEntries(new URLSearchParams(location.search).entries())),
      },
      onSave: (save) => void writeFile("dqix.sav", save),
      onFrame(f) {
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
        if (import.meta.env.DEV) Object.assign(window, { __dqix: { module: f.module, room, social } }); // for e2e scripts
        const map = readMap(f.module);
        room.setMap(map);
        const hero = readHero(f.module);
        if (hero) {
          const key = JSON.stringify(hero.look);
          if (key !== lookKey) {
            lookKey = key;
            room.sendLook(hero.look);
            const { name, vocation, level } = hero.look;
            social.sendHero({ name, vocation, level });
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
        const mates = new Set(social.current.party?.members.map((m) => m.id));
        const dots = [...players.values()].flatMap((p) =>
          p.id !== you && p.state ? [{ x: p.state.x, z: p.state.z, mate: mates.has(p.id) }] : [],
        );
        hud.tick(f, map !== null, readHeroAt(f.module), dots, f.layout ? null : screens.classicTop);
        canvassing ??= new Canvassing(f.module);
        canvassing.tick(f.frame, players.values(), (card) => room.sendCard(card));
      },
    }).catch((e: unknown) => setError(String(e)));
    return () => {
      keys.dispose();
      audio.dispose();
      screens.dispose();
      hud.dispose();
      room.close();
      social.close();
    };
  }, []);

  return (
    <div className="game">
      <canvas id="dqix-gl" ref={glCanvas} />
      <canvas ref={canvas} className="over" />
      <button
        ref={hud.ref("display")}
        type="button"
        className="display"
        title="Classic: the DS's own picture. Enhanced: sharp 3D, widescreen."
        onClick={() => {
          const next = running === "enhanced" ? "classic" : "enhanced";
          saveDisplay(next);
          switchTo.current = next;
        }}
      >
        {running === "enhanced" ? "Enhanced" : "Classic"}
      </button>
      {error && <p className="error">{error}</p>}
      <Social
        room={room}
        view={view}
        social={social}
        hud={hud}
        picked={picked}
        pick={pick}
        ask={ask}
        answer={(join) => {
          if (!ask) return;
          setAsk(null);
          if (join) location.assign(ask.url);
          else social.declineVisit(ask.code);
        }}
      />
      <Controls />
    </div>
  );
}
