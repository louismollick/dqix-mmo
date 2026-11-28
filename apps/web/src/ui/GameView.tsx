import { useEffect, useRef, useState, useSyncExternalStore } from "react";
import { startEngine } from "../engine/engine";
import type { GameBuild } from "../game/build";
import { Canvassing } from "../game/canvass";
import { Ghosts, ghostTable } from "../game/ghosts";
import { readHero, readMap } from "../game/hero";
import { trackKeys } from "../game/input";
import { MapRoomClient } from "../net/map-room";
import { writeFile } from "../storage";
import { Chat } from "./Chat";
import { Screens } from "./screens";

/**
 * The game, full window, with the MMO layer over it: who's on this Map and
 * Map chat. Each frame it reads the local Hero, keeps the Map room in sync and
 * draws everyone else there as Ghosts.
 */
export function GameView(props: {
  rom: Uint8Array;
  save: Uint8Array | null;
  build: GameBuild;
  token: () => Promise<string | null>;
}) {
  const canvas = useRef<HTMLCanvasElement>(null);
  const [room] = useState(() => new MapRoomClient(props.token));
  const view = useSyncExternalStore(
    (fn) => room.subscribe(fn),
    () => room.current,
  );
  const [error, setError] = useState<string | null>(null);

  useEffect(() => {
    const el = canvas.current;
    if (!el) return;
    const screens = new Screens(el);
    const keys = trackKeys();
    let lookKey = "";
    let canvassing: Canvassing | null = null;
    const ghosts = new Ghosts();
    startEngine({
      glueUrl: props.build.glueUrl,
      wasm: props.build.wasm,
      rom: props.rom,
      extract: props.build.extract,
      save: props.save,
      // e2e scripts pass scripted presses as ?input= (engine/runtime/input.c format)
      ...(import.meta.env.DEV && { env: Object.fromEntries(new URLSearchParams(location.search).entries()) }),
      onSave: (save) => void writeFile("dqix.sav", save),
      onFrame(f) {
        if (import.meta.env.DEV) Object.assign(window, { __dqix: { module: f.module, room } }); // for e2e scripts
        room.setMap(readMap(f.module));
        const hero = readHero(f.module);
        if (hero) {
          const key = JSON.stringify(hero.look);
          if (key !== lookKey) {
            lookKey = key;
            room.sendLook(hero.look);
          }
          room.sendState(hero.state);
        }
        room.tick();
        const { players, you } = room.current;
        screens.draw(
          f.screen,
          ghosts.tick(ghostTable(f.module), players, you, hero?.state ?? null, performance.now()),
        );
        f.setInput({ keys: keys.keys(), touch: screens.touch });
        canvassing ??= new Canvassing(f.module);
        canvassing.tick(f.frame, players.values(), (card) => room.sendCard(card));
      },
    }).catch((e: unknown) => setError(String(e)));
    return () => {
      keys.dispose();
      screens.dispose();
      room.close();
    };
  }, []);

  const others = [...view.players.values()].filter((p) => p.id !== view.you);
  return (
    <div className="game">
      <canvas ref={canvas} />
      {error && <p className="error who">{error}</p>}
      {view.map !== null && (
        <div className="who">
          <div className="dim">
            Map {view.map} · ch {view.channel} · {view.status}
          </div>
          {others.map((p) => (
            <div key={p.id}>
              {p.look?.name ?? "..."} {p.look && <span className="dim">Lv {p.look.level}</span>}
            </div>
          ))}
        </div>
      )}
      <Chat lines={view.chat} canSend={view.status === "open"} onSend={(t) => room.sendChat(t)} />
    </div>
  );
}
