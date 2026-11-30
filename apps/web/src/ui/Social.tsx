import type { PlayerId } from "@dqix-mmo/protocol";
import type { AskKind, HeroCard } from "@dqix-mmo/protocol/social";
import { useEffect, useMemo, useRef, useState, useSyncExternalStore } from "react";
import { vocationName } from "../game/vocations";
import type { MapRoomClient, RoomView } from "../net/map-room";
import type { Ask, SocialClient } from "../net/social";
import { Chat, type WhisperTo } from "./Chat";
import type { GameParty, HudFrame } from "./hud-frame";

/** A Hero card asked for: whose, and where on the page (the click). */
export interface Picked {
  id: PlayerId;
  at: { x: number; y: number };
}

/**
 * The HUD over the game, in its corners (as mockup B): top left the game's
 * party cards (HP, MP from RAM; the one choosing commands outlined in
 * battles) and the asks waiting for our answer; top right the minimap and
 * who's on this Map; bottom left the chat box (Map chat from the Map room,
 * the rest from the Social room). A picked player's Hero card pops up where
 * they were clicked, to ask to visit their world, invite them to ours or
 * whisper. Yes to an ask, ours or theirs, takes both to the Visit
 * (GameView's onVisit). `hud` (hud-frame.ts) draws the minimap and hides
 * each corner when the game needs the screen.
 */
export function Social({
  room,
  view,
  social,
  hud,
  picked,
  pick,
  leaving,
}: {
  room: MapRoomClient;
  view: RoomView;
  social: SocialClient;
  hud: HudFrame;
  picked: Picked | null;
  pick: (p: Picked | null) => void;
  /** Off to a Visit: no more asks to answer here. */
  leaving: boolean;
}) {
  const s = useSyncExternalStore(
    (fn) => social.subscribe(fn),
    () => social.current,
  );
  const game = useSyncExternalStore(
    (fn) => hud.subscribe(fn),
    () => hud.party,
  );
  const [whisperTo, setWhisperTo] = useState<WhisperTo | null>(null);
  const you = s.you ?? view.you;

  /** A player's Hero card, from their Ghost on this Map. */
  const hero = (id: PlayerId): HeroCard | null => view.players.get(id)?.look ?? null;
  const lines = useMemo(() => [...view.chat, ...s.lines].sort((a, b) => a.at - b.at), [view.chat, s.lines]);
  const others = [...view.players.values()].filter((p) => p.id !== view.you);
  const pickAt = (id: PlayerId) => (e: React.MouseEvent) => pick({ id, at: { x: e.clientX, y: e.clientY } });

  return (
    <>
      <div className="hud-tl" ref={hud.ref("party")}>
        <PartyCards party={game} />
        <Asks asks={leaving ? [] : s.asks} answer={(a, yes) => social.answer(a.from, yes)} />
      </div>

      <div className="hud-tr">
        <canvas className="minimap" ref={hud.ref("minimap")} />
        {view.map !== null && (
          <div className="who" ref={hud.ref("who")}>
            <div className="dim">
              <canvas
                className="place"
                ref={(el) => {
                  hud.placeCanvas = el;
                }}
              />
              <span className="map-id">Map {view.map}</span> · ch {view.channel}
              {view.status !== "open" && ` · ${view.status}`}
            </div>
            {others.map((p) => (
              <div key={p.id}>
                <button type="button" className="link" onClick={pickAt(p.id)}>
                  {p.look?.name ?? "..."}
                </button>
                {p.look && <span className="dim">Lv {p.look.level}</span>}
              </div>
            ))}
          </div>
        )}
      </div>

      {picked && (
        <Card
          at={picked.at}
          hero={hero(picked.id)}
          onClose={() => pick(null)}
          other={picked.id !== you}
          onAsk={(kind) => {
            social.ask({ id: picked.id }, kind);
            pick(null);
          }}
          onWhisper={() => {
            setWhisperTo({ id: picked.id, name: hero(picked.id)?.name ?? "?", n: Date.now() });
            pick(null);
          }}
        />
      )}

      <Chat
        ref={hud.ref("chat")}
        lines={lines}
        you={you}
        canSend={view.status === "open" || s.status === "open"}
        whisperTo={whisperTo}
        onSend={(m) => {
          if (m.scope === "map") room.sendChat(m.text);
          else if (m.scope === "ask") social.ask(m.to, m.kind);
          else social.whisper(m.to, m.text);
        }}
      />
    </>
  );
}

/**
 * The asks waiting for our answer: someone who wants to visit our world
 * ("Allow Cid into your world?"), or invites us to theirs ("Visit Ann's
 * world?"). `note` goes under an ask to visit (a Visit page's: everyone reloads).
 */
export function Asks({
  asks,
  answer,
  note,
}: {
  asks: readonly Ask[];
  answer: (a: Ask, yes: boolean) => void;
  note?: string;
}) {
  if (!asks.length) return null;
  return (
    <div className="asks">
      {asks.map((a) => {
        const who = a.hero?.name ?? "Someone";
        return (
          <div key={a.from} data-urgent>
            <div>
              {a.kind === "visit" ? `Allow ${who} into your world?` : `Visit ${who}'s world?`}
              {a.hero && <span className="dim"> Lv {a.hero.level}</span>}
            </div>
            {a.kind === "visit" && note && <div className="dim">{note}</div>}
            <div className="row">
              <button type="button" onClick={() => answer(a, true)}>
                {a.kind === "visit" ? "Allow" : "Visit"}
              </button>
              <button type="button" onClick={() => answer(a, false)}>
                No
              </button>
            </div>
          </div>
        );
      })}
    </div>
  );
}

/** The game's party: name and level, HP and MP as bars and numbers; the one choosing commands outlined. */
export function PartyCards({ party }: { party: GameParty }) {
  return party.members.map((m, i) => (
    <div key={i} className={`pc${i === party.active ? " on" : ""}`}>
      <div className="row">
        <b>{m.name}</b>
        <span className="dim">Lv {m.level}</span>
      </div>
      <Bar now={m.hp} max={m.hpMax} kind="hp" />
      <Bar now={m.mp} max={m.mpMax} kind="mp" />
      <div className="row dim">
        <span>HP {m.hp}</span>
        <span>MP {m.mp}</span>
      </div>
    </div>
  ));
}

function Bar({ now, max, kind }: { now: number; max: number; kind: "hp" | "mp" }) {
  return (
    <div className={`gauge ${kind}`}>
      <i style={{ width: `${max ? (100 * now) / max : 0}%` }} />
    </div>
  );
}

/**
 * A player's Hero card: name, level and vocation; for someone else, Visit
 * (ask to visit their world), Invite (to ours) and Whisper. Closes on a
 * click elsewhere or Escape.
 */
function Card(props: {
  at: { x: number; y: number };
  hero: HeroCard | null;
  other: boolean;
  onAsk: (kind: AskKind) => void;
  onWhisper: () => void;
  onClose: () => void;
}) {
  const el = useRef<HTMLDivElement>(null);
  const close = useRef(props.onClose);
  close.current = props.onClose;
  useEffect(() => {
    const down = (e: PointerEvent) => {
      if (!el.current?.contains(e.target as Node)) close.current();
    };
    const key = (e: KeyboardEvent) => e.key === "Escape" && close.current();
    // After the click that opened it.
    const t = setTimeout(() => addEventListener("pointerdown", down));
    addEventListener("keydown", key);
    return () => {
      clearTimeout(t);
      removeEventListener("pointerdown", down);
      removeEventListener("keydown", key);
    };
  }, []);
  const left = Math.min(props.at.x, innerWidth - 180);
  const top = Math.min(props.at.y + 8, innerHeight - 90);
  return (
    <div ref={el} className="card" style={{ left, top }}>
      <div>{props.hero?.name ?? "..."}</div>
      {props.hero && (
        <div className="dim">
          Lv {props.hero.level} {vocationName(props.hero.vocation)}
        </div>
      )}
      {props.other && (
        <div className="row">
          <button type="button" title="Ask to visit their world" onClick={() => props.onAsk("visit")}>
            Visit
          </button>
          <button type="button" title="Invite them to your world" onClick={() => props.onAsk("invite")}>
            Invite
          </button>
          <button type="button" onClick={props.onWhisper}>
            Whisper
          </button>
        </div>
      )}
    </div>
  );
}
