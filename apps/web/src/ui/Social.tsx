import type { PlayerId } from "@dqix-mmo/protocol";
import { titleName } from "@dqix-mmo/protocol/collection";
import type { AskKind, HeroCard } from "@dqix-mmo/protocol/social";
import { useEffect, useLayoutEffect, useMemo, useRef, useState, useSyncExternalStore } from "react";
import { vocationName } from "../game/vocations";
import type { Token } from "../net/heroes";
import type { MapRoomClient, RoomView } from "../net/map-room";
import type { Ask, SocialClient } from "../net/social";
import { Chat, type WhisperTo } from "./Chat";
import { CollectionPage } from "./Collection";
import type { GameParty, HudFrame } from "./hud-frame";
import { Cursor, Gauge, HUD_PART, Menu, type MenuItem, NameTab, OVER_GAME } from "./kit";
import { gamePoint } from "./turn";

/** A Hero card asked for: whose, and where on the page (the click). */
export interface Picked {
  id: PlayerId;
  at: { x: number; y: number };
}

/**
 * The HUD over the game, in DQIX's own look: top left the party's Status
 * window (HP, MP from RAM; in battles the cursor on the one choosing
 * commands); top centre the asks waiting for our answer, like the game's
 * system messages; top right the minimap and who's on this Map; bottom left
 * the chat (Map chat from the Map room, the rest from the Social room). A
 * picked player's Hero card pops up where they were clicked, to ask to visit
 * their world, invite them to ours, whisper, or open their collection over
 * the game. Yes to an ask, ours or theirs, takes both to the Visit
 * (GameView's onVisit). `hud` (hud-frame.ts) draws the minimap and hides each
 * part when the game needs the screen.
 */
export function Social({
  token,
  room,
  view,
  social,
  hud,
  picked,
  pick,
  leaving,
}: {
  token: Token;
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
  /** The collection open over the game: whose Hero. */
  const [viewing, setViewing] = useState<{ player: PlayerId; hero: string } | null>(null);
  const you = s.you ?? view.you;

  /** A player's Hero card, from their Ghost on this Map; ours as we sent it (before the room has it back). */
  const hero = (id: PlayerId): HeroCard | null =>
    (id === you ? social.card : null) ?? view.players.get(id)?.look ?? null;
  const lines = useMemo(() => [...view.chat, ...s.lines].sort((a, b) => a.at - b.at), [view.chat, s.lines]);
  const others = [...view.players.values()].filter((p) => p.id !== view.you);
  const pickAt = (id: PlayerId) => (e: React.MouseEvent) => pick({ id, at: gamePoint(e.clientX, e.clientY) });

  return (
    <>
      <div className={`hud-tl absolute top-2 left-2 ${PARTY_W} ${HUD_PART}`} ref={hud.ref("party")}>
        <PartyCards party={game} hero={social.card?.name} onHero={you ? pickAt(you) : undefined} />
      </div>

      {!leaving && s.asks.length > 0 && (
        <div className={`${ASKS_AT} z-10`}>
          <Asks asks={s.asks} answer={(a, yes) => social.answer(a.from, yes)} />
        </div>
      )}

      <div className={`hud-tr ${HUD_TR}`}>
        <canvas className={`minimap ${MINIMAP} ${HUD_PART}`} ref={hud.ref("minimap")} />
        {view.map !== null && (
          <div className={`who ${WHO} ${HUD_PART}`} ref={hud.ref("who")}>
            <div className="flex items-center justify-end gap-1.5 whitespace-nowrap text-grey">
              <canvas
                className="place h-4 min-w-0 object-contain object-right [image-rendering:pixelated] [&:not([data-shown])]:hidden"
                ref={(el) => {
                  hud.placeCanvas = el;
                }}
              />
              <span className="map-id [[data-shown]+&]:hidden">Map {view.map}</span>
              <span>
                ch {view.channel}
                {view.status !== "open" && `, ${view.status}`}
              </span>
            </div>
            {others.map((p) => (
              <div key={p.id} className="flex justify-end gap-2">
                <button type="button" className="link hover:underline" onClick={pickAt(p.id)}>
                  {p.look?.name ?? "..."}
                </button>
                {p.look && <span className="text-grey">Lv {p.look.level}</span>}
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
          onCollection={(h) => {
            setViewing({ player: picked.id, hero: h });
            pick(null);
          }}
        />
      )}

      {viewing && (
        <div className="collection-over absolute inset-0 z-20 overflow-y-auto bg-black/60">
          <CollectionPage
            token={token}
            player={viewing.player === you ? "me" : viewing.player}
            hero={viewing.hero}
            onClose={() => setViewing(null)}
          />
        </div>
      )}

      <Chat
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

/** The party's Status window, top left (GameView, VisitView): as wide as the room beside Classic's picture allows (--hud-side). */
export const PARTY_W =
  "w-[min(clamp(176px,13vw,260px),var(--hud-side,260px))] text-[clamp(12px,0.72vw,15px)]";
/** Asks, top centre over the game, like the game's own system messages (z: below the Controls panel; in a Visit's lobby, above its cover); on a touch screen under the chat's row. */
export const ASKS_AT =
  "absolute top-2 pointer-coarse:top-14 left-1/2 w-[min(400px,calc(100%-2*clamp(190px,14vw,280px)))] min-w-[260px] -translate-x-1/2";
/**
 * Top right: the minimap and who's here under it. On a phone (22vmin: its short
 * side, held either way) smaller, clear of the game's "X Menu" in the field:
 * the HUD hides a part over one of the game's windows (hud-frame.ts).
 */
export const HUD_TR =
  "absolute top-2 right-2 flex w-[min(clamp(112px,11vw,210px),22vmin,var(--hud-side,210px))] flex-col gap-1.5 text-[clamp(12px,0.72vw,15px)]";
export const MINIMAP = "block aspect-square w-full rounded-full bg-black/35";
export const WHO = `font-extrabold ${OVER_GAME}`;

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
    <div className="asks flex flex-col gap-2">
      {asks.map((a) => {
        const who = a.hero?.name ?? "Someone";
        return (
          <div key={a.from} data-urgent className="win px-4 py-2 font-serif font-medium">
            <div>
              {a.kind === "visit" ? `Allow ${who} into your world?` : `Visit ${who}'s world?`}
              {a.hero && (
                <span className="font-sans text-[0.85em] font-bold text-grey"> Lv {a.hero.level}</span>
              )}
            </div>
            {a.kind === "visit" && note && <div className="text-[0.85em] text-grey">{note}</div>}
            <Menu
              row
              className="mt-1"
              items={[
                { label: a.kind === "visit" ? "Allow" : "Visit", onClick: () => answer(a, true) },
                { label: "No", onClick: () => answer(a, false) },
              ]}
            />
          </div>
        );
      })}
    </div>
  );
}

/**
 * The game's party as one Status window, like the church's: name and level,
 * HP and MP as numbers and bars (orange when low, red when down); in a battle
 * the cursor on the one choosing commands. `onHero`: the Hero's name (`hero`,
 * wherever they are in the party) opens their own Hero card, the way to
 * their Progress.
 */
export function PartyCards({
  party,
  hero,
  onHero,
}: {
  party: GameParty;
  hero?: string | undefined;
  onHero?: ((e: React.MouseEvent) => void) | undefined;
}) {
  if (!party.members.length) return null;
  const battle = party.active >= 0;
  return (
    <div className="win divide-y divide-white/15 px-2.5 py-1">
      {party.members.map((m, i) => (
        <div key={i} className={`pc flex items-center gap-0.5 py-0.5 ${i === party.active ? "on" : ""}`}>
          {battle && <Cursor shown={i === party.active} />}
          <div className="min-w-0 flex-1">
            <div className="flex justify-between gap-2 font-extrabold">
              {m.name === hero && onHero ? (
                <button type="button" className="hero-name truncate hover:text-gold" onClick={onHero}>
                  {m.name}
                </button>
              ) : (
                <span className="truncate">{m.name}</span>
              )}
              <span className="text-grey">Lv {m.level}</span>
            </div>
            <div className="grid grid-cols-2 gap-x-2.5 text-[0.93em] font-bold">
              <div>
                <Gauge now={m.hp} max={m.hpMax} />
                <span className={m.hp === 0 ? "text-ko" : m.hp < m.hpMax / 4 ? "text-low" : ""}>
                  HP {m.hp}
                </span>
              </div>
              <div>
                <Gauge now={m.mp} max={m.mpMax} tone="bg-mp" />
                <span>MP {m.mp}</span>
              </div>
            </div>
          </div>
        </div>
      ))}
    </div>
  );
}

/**
 * A player's Hero card: name, title, level and vocation; for someone else,
 * Visit (ask to visit their world), Invite (to ours) and Whisper; their
 * Progress (their Collection). Closes on a click elsewhere or Escape.
 */
function Card(props: {
  at: { x: number; y: number };
  hero: HeroCard | null;
  other: boolean;
  onAsk: (kind: AskKind) => void;
  onWhisper: () => void;
  onCollection: (hero: string) => void;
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
  // Where it was clicked, kept inside the game's page by its own size (in the page's pixels: it may be turned, turn.ts).
  const [at, setAt] = useState({ left: props.at.x, top: props.at.y + 8 });
  useLayoutEffect(() => {
    const card = el.current;
    const page = card?.closest(".game");
    if (!card || !page) return;
    setAt({
      left: Math.max(0, Math.min(props.at.x, page.clientWidth - card.offsetWidth - 8)),
      top: Math.max(0, Math.min(props.at.y + 8, page.clientHeight - card.offsetHeight - 8)),
    });
  }, [props.at.x, props.at.y, props.hero]);
  const items: MenuItem[] = [];
  if (props.other)
    items.push(
      { label: "Visit", title: "Ask to visit their world", onClick: () => props.onAsk("visit") },
      { label: "Invite", title: "Invite them to your world", onClick: () => props.onAsk("invite") },
      { label: "Whisper", onClick: props.onWhisper },
    );
  const heroId = props.hero?.hero;
  if (heroId) items.push({ label: "Progress", onClick: () => props.onCollection(heroId) });
  return (
    <div ref={el} className="card fixed z-30 flex items-start gap-1.5" style={at}>
      <div className="win relative mt-[19px] min-w-[150px] px-3.5 pt-3 pb-2">
        <NameTab>{props.hero?.name ?? "..."}</NameTab>
        {props.hero?.title && (
          <div className="title font-extrabold text-title">{titleName(props.hero.title)}</div>
        )}
        {props.hero && (
          <div className="font-bold">
            {vocationName(props.hero.vocation)} Lv {props.hero.level}
          </div>
        )}
      </div>
      {items.length > 0 && (
        <Menu className="win mt-[19px] py-1.5 pr-3.5 pl-2 font-bold leading-7" items={items} />
      )}
    </div>
  );
}
