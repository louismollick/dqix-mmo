import type { PlayerId } from "@dqix-mmo/protocol";
import type { HeroCard } from "@dqix-mmo/protocol/social";
import { useEffect, useMemo, useRef, useState, useSyncExternalStore } from "react";
import { vocationName } from "../game/vocations";
import type { MapRoomClient, RoomView } from "../net/map-room";
import type { SocialClient } from "../net/social";
import { Chat, type WhisperTo } from "./Chat";
import type { GameParty, HudFrame } from "./hud-frame";

/** A Visit the Party's leader started, for this member to join or not. */
export interface VisitAsk {
  code: string;
  /** The Host's Hero name. */
  host: string;
  /** The Visit's page. */
  url: string;
}

/** A Hero card asked for: whose, and where on the page (the click). */
export interface Picked {
  id: PlayerId;
  at: { x: number; y: number };
}

/**
 * The HUD over the game, in its corners (as mockup B): top left the game's
 * party cards (HP, MP from RAM; the one choosing commands outlined in
 * battles) and our Party's other players, its invites and Visit buttons; top
 * right the minimap and who's on this Map; bottom left the chat box (Map chat
 * from the Map room, the rest from the Social room). A picked player's Hero
 * card pops up where they were clicked. `hud` (hud-frame.ts) draws the
 * minimap and hides each corner when the game needs the screen.
 */
export function Social({
  room,
  view,
  social,
  hud,
  picked,
  pick,
  ask,
  answer,
}: {
  room: MapRoomClient;
  view: RoomView;
  social: SocialClient;
  hud: HudFrame;
  picked: Picked | null;
  pick: (p: Picked | null) => void;
  ask: VisitAsk | null;
  answer: (join: boolean) => void;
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
  /** The leader pressed Start Visit and is asked to confirm. */
  const [confirming, setConfirming] = useState(false);
  const party = s.party;
  const you = s.you ?? view.you;
  const lead = party?.leader === you;
  const inParty = (id: PlayerId) => !!party?.members.some((m) => m.id === id);

  /** A player's Hero card, from their Ghost on this Map or their place in the Party. */
  const hero = (id: PlayerId): HeroCard | null =>
    view.players.get(id)?.look ?? party?.members.find((m) => m.id === id)?.hero ?? null;
  const lines = useMemo(() => [...view.chat, ...s.lines].sort((a, b) => a.at - b.at), [view.chat, s.lines]);
  const others = [...view.players.values()].filter((p) => p.id !== view.you);
  const pickAt = (id: PlayerId) => (e: React.MouseEvent) => pick({ id, at: { x: e.clientX, y: e.clientY } });

  return (
    <>
      <div className="hud-tl" ref={hud.ref("party")}>
        <PartyCards party={game} />
        {(party || s.invites.length > 0 || ask) && (
          <div className="party-panel">
            {party?.members
              .filter((m) => m.id !== you)
              .map((m) => (
                <div key={m.id} className={m.online ? "" : "dim"}>
                  <button type="button" className="link mate" onClick={pickAt(m.id)}>
                    {m.hero?.name ?? "..."}
                  </button>{" "}
                  <span className="dim">
                    {m.hero && `Lv ${m.hero.level} ${vocationName(m.hero.vocation)}`}
                    {m.id === party.leader && " · lead"}
                    {!m.online && " · away"}
                  </span>
                  {lead && m.id !== you && (
                    <button type="button" className="link dim kick" onClick={() => social.kick(m.id)}>
                      kick
                    </button>
                  )}
                </div>
              ))}
            {/* Going into a Visit leaves this game: what wasn't saved is lost. */}
            {lead && confirming && (
              <div className="row" data-urgent>
                <span>Start a Visit? Progress since your last save is lost.</span>
                <button
                  type="button"
                  onClick={() => {
                    setConfirming(false);
                    social.startVisit();
                  }}
                >
                  Start
                </button>
                <button type="button" onClick={() => setConfirming(false)}>
                  No
                </button>
              </div>
            )}
            {ask && (
              <div className="row" data-urgent>
                <span>Join {ask.host}'s Visit? Progress since your last save is lost.</span>
                <button type="button" onClick={() => answer(true)}>
                  Join
                </button>
                <button type="button" onClick={() => answer(false)}>
                  No
                </button>
              </div>
            )}
            {party && (
              <div className="row">
                {lead && !confirming && (
                  <button type="button" onClick={() => setConfirming(true)}>
                    Start Visit
                  </button>
                )}
                <button type="button" onClick={() => social.leave()}>
                  Leave
                </button>
              </div>
            )}
            {s.invites.map((i) => (
              <div key={i.from} className="row" data-urgent>
                <span>
                  {i.hero?.name ?? "Someone"} invites you{" "}
                  {i.hero && <span className="dim">Lv {i.hero.level}</span>}
                </span>
                <button type="button" onClick={() => social.answer(i.from, true)}>
                  Join
                </button>
                <button type="button" onClick={() => social.answer(i.from, false)}>
                  No
                </button>
              </div>
            ))}
          </div>
        )}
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
                <button
                  type="button"
                  className={`link${inParty(p.id) ? " mate" : ""}`}
                  onClick={pickAt(p.id)}
                >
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
          canInvite={picked.id !== you && !inParty(picked.id) && (!party || lead)}
          canWhisper={picked.id !== you}
          onInvite={() => {
            social.invite(picked.id);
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
          else if (m.scope === "party") social.say(m.text);
          else social.whisper(m.to, m.text);
        }}
      />
    </>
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

/** A player's Hero card: name, level and vocation; Invite and Whisper. Closes on a click elsewhere or Escape. */
function Card(props: {
  at: { x: number; y: number };
  hero: HeroCard | null;
  canInvite: boolean;
  canWhisper: boolean;
  onInvite: () => void;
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
      {(props.canInvite || props.canWhisper) && (
        <div className="row">
          {props.canInvite && (
            <button type="button" onClick={props.onInvite}>
              Invite
            </button>
          )}
          {props.canWhisper && (
            <button type="button" onClick={props.onWhisper}>
              Whisper
            </button>
          )}
        </div>
      )}
    </div>
  );
}
