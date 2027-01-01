import { FRAME_MS, type Opening, STALE_CLIENT, stickButtons } from "@dqix/wire/messages";
import { useCallback, useEffect, useRef, useState, useSyncExternalStore } from "react";
import { openingKeys, stick, trackKeys } from "../game/input.ts";
import { play } from "../game/play.ts";
import { reconnect } from "../game/reconnect.ts";
import { controlsBelow, touchPad } from "../game/touch.ts";
import type { ChatEvent, ToPage } from "../game/worker.ts";
import type { Language } from "../language";
import { preference, remember } from "../preferences";
import { ReaderState } from "../reader/history";
import { Reader } from "../reader/Reader";
import { Chat } from "./Chat.tsx";
import { Controls } from "./Controls.tsx";
import { hudButton } from "./kit";
import { type MapFeed, Minimap } from "./Minimap.tsx";
import { SkipAsk } from "./Skip.tsx";
import { TouchControls } from "./TouchControls.tsx";
import { gamePoint, gameRect, turned } from "./turn";

function onResize(update: () => void) {
  window.addEventListener("resize", update);
  return () => window.removeEventListener("resize", update);
}

type Props = {
  rom: Blob;
  hero: string;
  files: string[];
  language: Language;
  setLanguage: (language: Language) => void;
  exit: (signIn?: boolean) => void;
};
export function GameView({ rom, hero, files, language, setLanguage, exit }: Props) {
  // A language preference change must not restart a running game.
  const [bootLanguage] = useState(language);
  const [reader] = useState(() => new ReaderState());
  const [reading, setReading] = useState(false);
  const [asking, setAsking] = useState<Opening>();
  const blocked = useRef(false);
  const ask = useCallback((stage: Opening) => {
    blocked.current = true;
    setAsking(stage);
  }, []);
  const question = useRef<HTMLDivElement>(null);
  const answer = useCallback(
    (yes: boolean) => {
      if (yes && asking) current.current?.skip(asking);
      setAsking(undefined);
    },
    [asking],
  );
  const [expired, setExpired] = useState(false);
  const [attempt, setAttempt] = useState(0);
  const [message, setMessage] = useState("Connecting…");
  const [stats, setStats] = useState("");
  const [controls, setControls] = useState(false);
  const [report, setReport] = useState("");
  async function reportMoment() {
    setReport("…");
    try {
      const body = await current.current?.capture(true);
      if (!body) throw Error();
      const response = await fetch(`/api/heroes/${hero}/moment`, {
        method: "POST",
        body,
        signal: AbortSignal.timeout(15000),
        headers: {
          "X-Width": String(innerWidth),
          "X-Height": String(innerHeight),
          "X-Ratio": String(devicePixelRatio),
        },
      });
      if (!response.ok) throw Error();
      setReport("Report saved");
    } catch {
      setReport("Couldn’t save report");
    }
    setTimeout(() => setReport(""), 3000);
  }
  const panel = useRef<HTMLDivElement>(null);
  const chatOverlay = useRef<HTMLDivElement>(null);
  const [saver, setSaver] = useState(() => preference("dqix.saver") === "on");
  useEffect(() => {
    const key = (e: KeyboardEvent) => {
      if (
        reader.open ||
        chatOverlay.current ||
        e.altKey ||
        e.ctrlKey ||
        e.metaKey ||
        e.isComposing ||
        asking ||
        message
      )
        return;
      if (e.target instanceof HTMLInputElement || e.target instanceof HTMLTextAreaElement) return;
      if (e.key === "?" || (controls && e.key === "Escape")) {
        if (!e.repeat) setControls(!controls);
        e.preventDefault();
      } else if (!controls) return;
      e.stopPropagation();
    };
    addEventListener("keydown", key, true);
    return () => removeEventListener("keydown", key, true);
  }, [asking, controls, message, reader]);
  const current = useRef<ReturnType<typeof play> | null>(null);
  const receiver = useRef<((event: ChatEvent) => void) | null>(null);
  const subscribe = useCallback((receive: (event: ChatEvent) => void) => {
    receiver.current = receive;
    return () => {
      receiver.current = null;
    };
  }, []);
  const failures = useRef(0);
  const badStart = useRef(false);
  const [maps] = useState<MapFeed>(() => ({ image: null }));
  const [hud, setHud] = useState<Extract<ToPage, { type: "layout" }>>();
  const surface = useRef<HTMLCanvasElement>(null);
  useEffect(() => {
    const canvas = surface.current;
    if (!canvas) return;
    const url = new URL("/game", location.href);
    url.protocol = location.protocol === "https:" ? "wss:" : "ws:";
    const build = new URL(import.meta.url).pathname;
    url.searchParams.set("build", build);
    url.searchParams.set("hero", hero);
    url.searchParams.set("language", String(typeof bootLanguage === "number" ? bootLanguage : 1));
    let stopRetry: (() => void) | undefined;
    function signIn() {
      setExpired(true);
      setMessage("Your session has ended.");
    }
    function refresh() {
      setMessage("The game has changed. Refresh the page to continue.");
      // A proxy can return the same old page. Only reload if we can record this attempt.
      try {
        const key = `reloaded:${build}`;
        if (!sessionStorage.getItem(key)) {
          sessionStorage.setItem(key, "1");
          location.reload();
        }
      } catch {
        // Private browsing may disable storage.
      }
    }
    let closed = false;
    let opening: Opening | undefined;
    let sailing = false;
    let tap: PointerEvent | undefined;
    const skipKeys = openingKeys();
    const translation = typeof bootLanguage === "string" ? bootLanguage.slice(5) : null;
    let refreshes = 0;
    const game = play(canvas, rom, url.href, translation, (m) => {
      if (closed) return;
      if (m.type === "leaveCreation") return exit();
      if (m.type === "stats") {
        const missed = Math.max(0, 1 - m.draws / Math.max(1, refreshes));
        setStats(`~${Math.round(missed * 100)}% missed · ${m.line}`);
        refreshes = 0;
      }
      if (m.type === "reader") reader.update(m.lines);
      if (m.type === "portrait") {
        remember(`portrait:${hero}`, m.url);
      }
      if (m.type === "social") receiver.current?.(m.event);
      if (m.type === "minimap") {
        maps.image = m.map;
        maps.draw?.();
      }
      if (m.type === "layout") {
        maps.image = m.map;
        failures.current = 0;
        badStart.current = false;
        opening = m.skip;
        sailing = !!m.sailing;
        if (!sailing) tap = undefined;
        setAsking((stage) => (stage === m.skip ? stage : undefined));
        setMessage("");
        const dpr = devicePixelRatio;
        setHud({
          ...m,
          windows: m.windows.map((r) => ({ x: r.x / dpr, y: r.y / dpr, w: r.w / dpr, h: r.h / dpr })),
        });
      }
      if (m.type !== "closed") return;
      closed = true;
      reader.update([]);
      setReading(false);
      setAsking(undefined);
      setControls(false);
      game.stop();
      if (m.code === STALE_CLIENT) return refresh();
      if (m.badStart) {
        if (badStart.current) return setMessage("Couldn’t read the game picture. Refresh the page to retry.");
        badStart.current = true;
      }
      if (m.code === 1006 || m.code === 4000 || m.code === 1001) {
        setMessage("Reconnecting…");
        stopRetry = reconnect(
          hero,
          () => Math.min(8000, 500 * 2 ** Math.min(failures.current++, 4)),
          (result, currentBuild) => {
            if (result === "ready" && currentBuild && currentBuild !== build) return refresh();
            if (result === "ready") setAttempt((a) => a + 1);
            else if (result === "missing") setMessage("This Hero is no longer available.");
            else signIn();
          },
        );
      } else if (m.code === 4001) {
        signIn();
      } else setMessage(m.reason || "Connection lost");
    });
    current.current = game;
    const keys = trackKeys();
    const direction = stick();
    let lastAngle: number | undefined;
    let last = 0;
    let frame = 0;
    let inPanel = false;
    let pointer: { x: number; y: number } | undefined;
    let lastPointer: typeof pointer;
    function send(buttons: number, angle?: number) {
      if (pointer) angle = undefined;
      if ((last === buttons && lastPointer === pointer && angle === lastAngle) || closed) return;
      last = buttons;
      lastPointer = pointer;
      lastAngle = angle;
      game.input(buttons, pointer, angle);
    }
    const release = () => {
      pointer = undefined;
      touchPad.clear();
      send(0);
    };
    const position = (e: PointerEvent) => {
      const rect = gameRect(canvas.getBoundingClientRect());
      const p = gamePoint(e.clientX, e.clientY);
      return { x: (p.x - rect.x) / rect.w, y: (p.y - rect.y) / rect.h };
    };
    canvas.onpointerup = (e) => {
      if (tap?.pointerId !== e.pointerId) return;
      if (e.timeStamp - tap.timeStamp < 10 * FRAME_MS) game.shipTap(position(e));
      tap = undefined;
    };
    canvas.onpointerdown = (e) => {
      if (sailing && e.isPrimary && e.button === 0) tap = e;
      if (e.pointerType !== "mouse" || e.button !== 0) return;
      canvas.setPointerCapture(e.pointerId);
      pointer = position(e);
      send(last);
    };
    canvas.onpointermove = (e) => {
      if (e.pointerType === "mouse" && canvas.hasPointerCapture(e.pointerId)) pointer = position(e);
    };
    canvas.onlostpointercapture = (e) => {
      if (e.pointerType !== "mouse") return;
      pointer = undefined;
      send(last);
    };
    function sample() {
      if (closed) return;
      const {
        keys: held,
        sticks: { lx, ly, rx },
      } = keys.read();
      let buttons = held;
      const angle = held & 240 ? undefined : direction(lx, ly, performance.now());
      if (angle !== undefined) buttons |= stickButtons(angle);
      if (Math.abs(rx) > 15000) buttons |= rx < 0 ? 512 : 256;
      // A controller button used to answer must be released before it
      // can choose an action. Movement may already be held at the exit.
      if (blocked.current && !question.current) {
        if (!(buttons & 3)) blocked.current = false;
        buttons &= ~3;
      }
      if (panel.current || chatOverlay.current || reader.open) inPanel = true;
      else if (!buttons) inPanel = false;
      const skip = skipKeys(buttons, !!opening);
      if (skip.ask && opening && !inPanel && !question.current && !document.hidden) ask(opening);
      if (question.current || inPanel) release();
      else if (document.hidden) send(0);
      else send(skip.buttons, angle);
    }
    // A stick can move and release between frames. Sample those edges
    // immediately too, and keep polling for the controller.
    function poll(time?: number) {
      if (closed) return;
      sample();
      refreshes++;
      game.flush(performance.now(), time);
      frame = requestAnimationFrame(poll);
    }
    poll();
    const edges = ["keydown", "keyup", "pointerdown", "pointermove", "pointerup", "pointercancel"];
    for (const edge of edges) addEventListener(edge, sample);
    const visibility = () => {
      keys.blur();
      release();
      if (!document.hidden && !closed) game.listen();
    };
    addEventListener("blur", release);
    document.addEventListener("visibilitychange", visibility);
    addEventListener("keydown", game.listen);
    addEventListener("pointerdown", game.listen);
    // A touch first activates the page on pointerup.
    addEventListener("pointerup", game.listen);
    return () => {
      if (!closed) game.stop();
      closed = true;
      canvas.onpointerup = canvas.onpointerdown = canvas.onpointermove = canvas.onlostpointercapture = null;
      stopRetry?.();
      current.current = null;
      touchPad.clear();
      cancelAnimationFrame(frame);
      for (const edge of edges) removeEventListener(edge, sample);
      keys.dispose();
      removeEventListener("blur", release);
      document.removeEventListener("visibilitychange", visibility);
      removeEventListener("keydown", game.listen);
      removeEventListener("pointerdown", game.listen);
      removeEventListener("pointerup", game.listen);
    };
  }, [rom, hero, bootLanguage, attempt, ask, reader, maps]);
  useEffect(() => {
    current.current?.setSaver(saver);
  }, [saver, attempt, rom, hero, bootLanguage]);
  // Measure the full game, not the canvas that shrinks when the controls move.
  const below = useSyncExternalStore(onResize, () =>
    turned() ? controlsBelow(hud, innerHeight, innerWidth) : controlsBelow(hud, innerWidth, innerHeight),
  );
  const menu = hud?.layout === "menu" || (hud?.layout === "pages" && !hud.creating && !hud.skip);
  // A tall list can reach the toolbar. The field can also return while
  // the merchant’s final windows are still visible.
  const tall = hud?.dialogue && hud.windows.some((r) => r.y < 46);
  const covered =
    menu || tall || (hud?.layout === "field" && !!hud.party && !hud.party.battle && hud.windows.length > 0);
  const toolbar =
    hud?.guestCard || (hud?.layout === "field" && !hud.party && !hud.skip)
      ? "left-1/2 -translate-x-1/2 top-1"
      : hud?.map
        ? "right-[calc(var(--map-size)+16px)] top-1"
        : "right-2 top-1";
  return (
    <div
      className="game relative h-full overflow-hidden [--map-size:min(clamp(112px,11vw,210px),22vmin)]"
      data-menu={menu || undefined}
      data-skills={hud?.layout === "skills" || undefined}
      data-controls-below={below || undefined}
      data-party-command={hud?.partyCommand}
    >
      <canvas
        key={`surface-${attempt}`}
        ref={surface}
        aria-label={hud?.creating ? "Character creation" : "Game"}
        className="block h-full w-full"
      />
      {typeof bootLanguage === "string" && !message && !asking && !controls && (
        <Reader
          reader={reader}
          onChange={setReading}
          capture={() => current.current?.capture() ?? Promise.resolve(null)}
        />
      )}
      {hud && !message && <Minimap feed={maps} map={hud.map} windows={hud.windows} talking={!hud.party} />}
      <Chat
        key={`chat-${attempt}`}
        hero={hero}
        asking={!!asking || controls || reading || !!message}
        hidden={covered}
        hud={message ? undefined : hud}
        overlayRef={chatOverlay}
        compact={!!hud?.guestCard || !!hud?.party?.battle || !hud?.party || hud.layout !== "field"}
        subscribe={subscribe}
        send={(action) => current.current?.social(action)}
      />
      <TouchControls sort={!!hud?.sort} />
      {stats && (
        <pre className="pointer-events-none absolute top-1 left-1/2 -translate-x-1/2 z-30 bg-black text-white text-xs">
          {stats}
        </pre>
      )}
      <div
        className={`absolute z-20 flex items-start gap-4 max-[760px]:gap-2 text-sm max-[760px]:text-xs font-bold text-white *:[text-shadow:0_1px_2px_#000,0_0_4px_#000,0_0_1px_#000] ${tall ? "left-2 top-1" : covered ? "right-2 top-1" : toolbar}`}
      >
        {!covered && (
          <>
            {hud?.skip && !message && !asking && (
              <button type="button" onClick={() => hud.skip && ask(hud.skip)}>
                Skip
              </button>
            )}
            <button type="button" onClick={() => setControls(true)}>
              Controls
            </button>
            {document.fullscreenEnabled && (
              <button
                type="button"
                onClick={() =>
                  document.fullscreenElement
                    ? document.exitFullscreen()
                    : document.documentElement.requestFullscreen()
                }
              >
                Fullscreen
              </button>
            )}
            <button type="button" onClick={() => exit()}>
              Heroes
            </button>
          </>
        )}
        <button
          type="button"
          aria-label="Something looks wrong"
          title="Something looks wrong"
          className={`${hudButton} hover:text-gold`}
          disabled={!!report}
          onClick={reportMoment}
        >
          <svg
            aria-hidden
            width="20"
            height="20"
            viewBox="0 0 20 20"
            fill="none"
            stroke="currentColor"
            strokeWidth="2"
            strokeLinejoin="round"
            strokeLinecap="round"
          >
            <path d="M3 18V3C8 0 12 6 17 3v9c-5 3-9-3-14 0" />
          </svg>
          <span
            role="status"
            className="absolute right-0 top-full mt-1 whitespace-nowrap bg-black text-white empty:hidden px-1"
          >
            {report}
          </span>
        </button>
      </div>
      {controls && (
        <div ref={panel}>
          <Controls
            files={files}
            language={language}
            setLanguage={setLanguage}
            saver={saver}
            close={() => setControls(false)}
            exit={() => exit()}
            setSaver={(value) => {
              setSaver(value);
              remember("dqix.saver", value ? "on" : "off");
            }}
          />
        </div>
      )}
      {asking && (
        <div ref={question}>
          <SkipAsk answer={answer} />
        </div>
      )}
      {message && (
        <div className="absolute inset-0 z-30 grid place-items-center bg-black/70">
          <div className="win grid gap-3 p-5 text-center" role="status">
            {message}
            <button type="button" className="text-gold" onClick={() => exit(expired)}>
              {expired ? "Sign in" : "Your Heroes"}
            </button>
          </div>
        </div>
      )}
    </div>
  );
}
