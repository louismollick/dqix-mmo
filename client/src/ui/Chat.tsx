import { titleName } from "@dqix/wire/collection";
import type { Player, SocialAction } from "@dqix/wire/social";
import { useEffect, useEffectEvent, useRef, useState, useSyncExternalStore } from "react";
import { createPortal, flushSync } from "react-dom";
import { touchMode } from "../game/touch.ts";
import type { ChatEvent, ToPage } from "../game/worker.ts";
import { CHAT_LIMIT, chatLength, parseChat } from "./chat-input.ts";
import { FriendCode, Privacy, Safety } from "./Friends.tsx";
import { type Card, HeroCard } from "./HeroCard";
import { hudButton, type MenuItem } from "./kit";
import { Sword } from "./Sword.tsx";
import { gamePoint } from "./turn";
import { Vitals } from "./Vitals";

type Props = {
  hero: string;
  compact: boolean;
  hidden: boolean;
  hud: Extract<ToPage, { type: "layout" }> | undefined;
  overlayRef: React.RefObject<HTMLDivElement | null>;
  asking: boolean;
  send: (action: SocialAction) => void;
  subscribe: (fn: (message: ChatEvent) => void) => () => void;
};
type Roster = Extract<ChatEvent, { type: "roster" }>;
type Ask = Extract<ChatEvent, { type: "ask" }>;
type Line = Extract<ChatEvent, { type: "line" | "notice" | "treasure" }>;
const OVER_GAME = "[text-shadow:0_1px_2px_#000,0_0_4px_#000,0_0_1px_#000]";
const DESKTOP =
  "pointer-events-none absolute bottom-0 left-0 w-[min(400px,calc(100%-16px),var(--hud-side,400px))] rounded-tr-xl bg-linear-to-t from-black/70 via-black/45 to-transparent px-2.5 pt-5 pb-1.5 text-[clamp(12px,0.72vw,15px)] [&_button,&_input,&_ol]:pointer-events-auto";
const NEARBY =
  "win absolute bottom-2 left-2 z-10 max-h-[85dvh] w-[min(400px,95vw)] overflow-y-auto bg-fill-solid px-3 py-2 text-sm [&_button]:min-h-7";
const PHONE =
  "win sword-space absolute inset-x-2 top-2 max-h-[calc(100%-16px)] overflow-y-auto bg-fill-solid pr-3 pt-1.5 pb-1 text-[13px] [&_button]:min-h-8 [&_ol_button]:min-h-0";

function requestText(ask: Ask) {
  return ask.kind === "invite"
    ? `${ask.from.name} invites you to visit.`
    : `${ask.from.name} wants to visit you.`;
}

function ChatLine({
  line,
  you,
  whisper,
  safety,
}: {
  line: Line;
  you: string;
  whisper?: (p: Player) => void;
  safety?: (p: Player) => void;
}) {
  if (line.type !== "line") return <li className="notice text-grey">{line.text}</li>;
  const mine = line.from.id === you;
  const target = mine ? line.to : line.from;
  const label =
    line.scope === "whisper"
      ? mine
        ? `to ${line.to?.name ?? "?"}`
        : `from ${line.from.name}`
      : line.from.name;
  const tone = line.scope === "map" ? "text-title" : line.scope === "visit" ? "text-mate" : "";
  return (
    <li className={line.scope === "whisper" ? "whisper text-whisper" : line.scope}>
      <span className={`mr-1.5 font-sans font-extrabold ${tone}`}>
        {target && whisper ? (
          <button
            type="button"
            className="hover:underline"
            title={`Whisper to ${target.name}`}
            onClick={() => whisper(target)}
          >
            {label}
          </button>
        ) : (
          label
        )}
      </span>
      {line.text}
      {target && safety && (
        <button
          type="button"
          className="px-1 text-grey hover:text-white"
          aria-label={`Safety for ${target.name}`}
          title="Mute, block or report"
          onClick={() => safety(target)}
        >
          •••
        </button>
      )}
    </li>
  );
}

export function Chat({ hero, send, subscribe, compact, hidden, asking, hud, overlayRef }: Props) {
  const [plates, setPlates] = useState<Extract<ChatEvent, { type: "plates" }>["plates"]>([]);
  const [card, setCard] = useState<Card>();
  const pendingCard = useRef<Pick<Card, "id" | "at"> | null>(null);
  function inspect(id: string, e: React.MouseEvent) {
    pendingCard.current = { id, at: gamePoint(e.clientX, e.clientY) };
    send({ type: "inspect", id });
  }
  useEffect(() => {
    if (asking) {
      pendingCard.current = null;
      setCard(undefined);
    }
  }, [asking]);
  const [roster, setRoster] = useState<Roster>();
  const [lines, setLines] = useState<(Line & { sequence: number })[]>([]);
  const [asks, setAsks] = useState<Ask[]>([]);
  const [page, setPage] = useState<"Nearby" | "Friends" | "Privacy">();
  const [safety, setSafety] = useState<Player>();
  const [feedback, setFeedback] = useState("");
  const expanded = !!page || !!safety;
  const [selected, select] = useState<string>();
  const [text, setText] = useState("");
  const [whisper, setWhisper] = useState(false);
  const [picked, setPicked] = useState<Player | null>();
  const [lastSent, setLastSent] = useState<Player>();
  const input = useRef<HTMLInputElement>(null);
  const list = useRef<HTMLOListElement>(null);
  const touch = useSyncExternalStore(touchMode.subscribe, touchMode.get);
  const [open, setOpen] = useState(false);
  const [unread, setUnread] = useState(0);
  const [fresh, setFresh] = useState<Line[]>([]);
  const you = roster?.you ?? hero;
  const visiting = !!roster?.visit.length;
  const hosting = roster?.host === you;
  const incoming = roster?.friends.filter((f) => f.state === "incoming").length ?? 0;
  const ask = asks[0];

  function dismiss(id: string) {
    setAsks((all) => all.filter((a) => a.id !== id));
  }

  const receive = useEffectEvent((event: ChatEvent) => {
    switch (event.type) {
      case "plates":
        setPlates(event.plates);
        break;
      case "card":
        if (!asking && pendingCard.current?.id === event.id) {
          setCard({ ...event, at: pendingCard.current.at });
          pendingCard.current = null;
        }
        break;
      case "roster": {
        const pending = pendingCard.current;
        if (pending && pending.id !== hero && !event.nearby.some((p) => p.id === pending.id))
          pendingCard.current = null;
        setCard((current) =>
          current && current.id !== hero && !event.nearby.some((p) => p.id === current.id)
            ? undefined
            : current,
        );
        // Never retarget a draft when a Visit ends, gains a guest or changes map.
        if (roster?.room !== event.room && !whisper) setText("");
        setRoster(event);
        break;
      }
      case "ask":
        setAsks((all) => (all.some((a) => a.id === event.id) ? all : [...all, event]));
        break;
      case "dismiss":
        dismiss(event.id);
        break;
      default:
        if (event.type === "notice" && event.inspection === pendingCard.current?.id)
          pendingCard.current = null;
        if (event.type === "notice" && expanded) setFeedback(event.text);
        if (event.type === "line" && event.scope === "whisper") setLastSent(undefined);
        // Keep a pressed name or Safety button tied to its line as the log rolls over.
        setLines((all) => [...all.slice(-99), { ...event, sequence: (all.at(-1)?.sequence ?? 0) + 1 }]);
        if ((touch || compact) && !open && (event.type !== "line" || event.from.id !== you)) {
          setUnread((n) => n + 1);
          setFresh((all) => [...all.slice(-1), event]);
        }
    }
  });
  useEffect(() => subscribe(receive), [subscribe]);
  useEffect(() => {
    if (list.current) list.current.scrollTop = list.current.scrollHeight;
  }, [lines, expanded, open, touch, compact, hidden]);
  // Returning to the field reveals the desktop log without a tap on Chat.
  useEffect(() => {
    if (unread && !touch && !compact && !hidden && !expanded) {
      setUnread(0);
      setFresh([]);
    }
  }, [unread, touch, compact, hidden, expanded]);
  useEffect(() => {
    if (!fresh.length) return;
    const timer = setTimeout(() => setFresh([]), 6000);
    return () => clearTimeout(timer);
  }, [fresh]);

  function show(next?: typeof page) {
    pendingCard.current = null;
    setPage(next);
    setSafety(undefined);
    setFeedback("");
    select(undefined);
  }
  // Focus during the tap to bring up the iOS keyboard, unless it would cover a pending Visit request.
  function openChat(focus = true) {
    flushSync(() => {
      show();
      setOpen(true);
      setUnread(0);
      setFresh([]);
    });
    if (focus) input.current?.focus();
  }
  function close() {
    input.current?.blur();
    show();
    setOpen(false);
  }
  const shortcut = useEffectEvent((e: KeyboardEvent) => {
    if (pendingCard.current && e.repeat && (e.key === "Enter" || e.key === " ")) e.preventDefault();
    if (
      card ||
      asking ||
      e.defaultPrevented ||
      e.ctrlKey ||
      e.metaKey ||
      e.altKey ||
      e.repeat ||
      e.isComposing
    )
      return;
    if (pendingCard.current) {
      pendingCard.current = null;
      if (e.key === "Escape") {
        e.preventDefault();
        e.stopImmediatePropagation();
        return;
      }
    }
    if (e.code === "KeyT" && (e.target === document.body || e.target instanceof HTMLButtonElement)) {
      e.preventDefault();
      openChat();
    }
    if (e.key === "Escape" && (expanded || open)) {
      e.preventDefault();
      e.stopPropagation();
      if (e.target instanceof HTMLButtonElement) e.target.blur();
      close();
    }
  });
  useEffect(() => {
    const cancelInspection = () => {
      pendingCard.current = null;
    };
    addEventListener("pointerdown", cancelInspection, true);
    addEventListener("keydown", shortcut, true);
    return () => {
      removeEventListener("pointerdown", cancelInspection, true);
      removeEventListener("keydown", shortcut, true);
    };
  }, []);

  const last = lines.findLast((l) => l.type === "line" && l.scope === "whisper");
  const recent = last?.type === "line" ? (last.from.id === you ? last.to : last.from) : null;
  // Freeze the recipient on the first keystroke. A new incoming whisper must never redirect a draft.
  const partner = picked === undefined ? (lastSent ?? recent ?? null) : picked;
  function startWhisper(person: Player) {
    setPicked(person);
    setWhisper(true);
    setText(`/w ${person.name} `);
    openChat();
  }
  const action = parseChat(text, whisper ? partner : null, whisper, roster?.room);
  const length = action?.type === "chat" ? chatLength(action.text) : 0;
  const tooLong = length > CHAT_LIMIT;

  const turn = roster?.continueTurn;
  const proceed = turn && (
    <button
      type="button"
      className="win pointer-events-auto px-3 py-1 text-sm font-bold text-gold"
      onClick={(e) => {
        e.currentTarget.blur();
        send({ type: "continue", turn });
      }}
    >
      Continue without offline Heroes
    </button>
  );

  const count = unread + asks.length + incoming;
  function showCard(card: Card) {
    const {
      id,
      hero: { name },
    } = card;
    const person = { id, name };
    const items: MenuItem[] = [];
    const closeCard = () => setCard(undefined);
    const add = (label: string, act: () => void) =>
      items.push({
        label,
        onClick: () => {
          // Release the native dialog before focusing chat on the same tap.
          flushSync(closeCard);
          act();
        },
      });
    if (id !== you) {
      const member = roster?.visit.some((p) => p.id === id);
      if (roster?.friends.some((p) => p.id === id))
        add("Friends", () => {
          show("Friends");
          setOpen(true);
        });
      else
        add("Add friend", () => {
          send({ type: "request", id });
          show("Friends");
          setOpen(true);
        });
      if (!member && !visiting) add("Visit", () => askHero(person, "visit"));
      if (!member && (!visiting || hosting)) add("Invite", () => askHero(person, "invite"));
      add("Whisper", () => startWhisper(person));
      add("Safety", () => {
        show("Nearby");
        setSafety(person);
        setOpen(true);
      });
    }
    return (
      <div ref={overlayRef}>
        <HeroCard card={card} items={items} close={closeCard} />
      </div>
    );
  }
  // Keep HP and MP visible for targeting, without opening a Hero card over the menu.
  if (hidden && !open && !expanded)
    return hud && <Vitals party={hud.party} windows={hud.windows} waitingLabel={hud.waitingLabel} />;
  const overlays = (
    <>
      {hud &&
        !hidden &&
        plates.map(({ id, x, y }) => {
          const player = roster?.nearby.find((p) => p.id === id);
          if (!player) return null;
          const { title } = player;
          return (
            <button
              type="button"
              className="absolute -translate-x-1/2 -translate-y-full whitespace-nowrap px-1 pb-1 font-extrabold text-[max(11px,3vmin)] leading-tight hover:text-gold [paint-order:stroke_fill] [-webkit-text-stroke:max(2px,0.5vmin)_black]"
              style={{ left: `${x * 100}%`, top: `max(${title ? 2.6 : 1.5}em, ${y * 100}%)` }}
              key={id}
              onClick={(e) => inspect(id, e)}
              aria-label={`Hero card for ${player.name}`}
            >
              {title && <span className="block text-[max(10px,0.8em)] text-title">{titleName(title)}</span>}
              {player.name}
            </button>
          );
        })}
      {hud && (
        <Vitals
          waitingLabel={hud.waitingLabel}
          party={hud.party}
          windows={hud.windows}
          onHero={(e) => inspect(you, e)}
        />
      )}
      {!compact && hud?.map && (
        <div
          className={`absolute top-[calc(var(--map-size)+36px)] right-2 flex max-h-[28%] flex-col items-end overflow-auto font-bold text-sm ${OVER_GAME}`}
        >
          {roster?.nearby.map((p) => (
            <button
              type="button"
              className="flex items-center gap-2 py-0.5 hover:text-gold"
              key={p.id}
              onClick={(e) => inspect(p.id, e)}
            >
              {p.name}
              <span className="text-grey">Lv {p.level}</span>
            </button>
          ))}
        </div>
      )}
      {card && !asking && showCard(card)}
    </>
  );
  if (!touch && compact && !open && !expanded) {
    return (
      <>
        {overlays}
        <div className="chat absolute bottom-2 left-2 z-10 flex max-w-[38vw] flex-col items-start gap-1">
          {proceed}
          {hud?.creating && fresh.length > 0 && (
            <ol className={`text-sm ${OVER_GAME}`} aria-live="polite">
              {fresh.map((line, i) => line.type === "notice" && <ChatLine key={i} line={line} you={you} />)}
            </ol>
          )}
          <button
            type="button"
            className={`text-sm font-bold ${OVER_GAME} ${count ? "text-gold" : "text-white"}`}
            onClick={() => openChat()}
          >
            Chat{count ? ` (${count})` : ""}
          </button>
        </div>
      </>
    );
  }
  if (touch && !open) {
    return (
      <>
        {overlays}
        <div className="chat pointer-events-none absolute top-2 left-[calc(min(clamp(176px,13vw,260px),var(--hud-side,260px))+16px)] z-[16] flex flex-col gap-1">
          <div className="flex">
            <button
              type="button"
              title="Chat"
              aria-label="Chat"
              className={hudButton}
              onClick={() => openChat(!ask)}
            >
              <svg aria-hidden width="20" height="18" viewBox="0 0 20 18">
                <path
                  d="M3 2h14a2 2 0 0 1 2 2v7a2 2 0 0 1-2 2H9l-5 4v-4H3a2 2 0 0 1-2-2V4a2 2 0 0 1 2-2z"
                  fill="none"
                  stroke="#fff"
                  strokeWidth="2"
                />
              </svg>
              {count > 0 && (
                <span
                  className={`unread absolute -top-1 left-[41px] text-[13px] font-extrabold text-whisper ${OVER_GAME}`}
                >
                  {count}
                </span>
              )}
            </button>
          </div>
          {proceed}
          <ol
            className={`w-[min(300px,40vw)] wrap-anywhere font-serif text-[12px] leading-[1.35] font-medium [&_li]:line-clamp-2 ${OVER_GAME}`}
          >
            {ask ? (
              <li className="text-gold">{requestText(ask)}</li>
            ) : (
              fresh.map((line, i) => <ChatLine key={i} line={line} you={you} />)
            )}
          </ol>
        </div>
      </>
    );
  }

  const tabs = (
    <div
      className={`tabs choices gap-x-3 font-extrabold [&>:first-child]:mr-3 ${touch ? "max-[380px]:text-xs max-[380px]:gap-x-2" : `sword-space ${OVER_GAME}`}`}
    >
      {[false, true].map((privateChat) => {
        const active = !expanded && privateChat === whisper;
        return (
          <button
            key={String(privateChat)}
            type="button"
            className={`choice ${active ? "on" : "text-grey hover:text-white"}`}
            aria-pressed={active}
            onPointerDown={(e) => e.preventDefault()}
            onClick={() => {
              if (whisper !== privateChat) {
                setText("");
                setPicked(undefined);
                setLastSent(undefined);
                setWhisper(privateChat);
              }
              openChat();
            }}
          >
            {active && <Sword menu />}
            {privateChat ? "Whisper" : visiting ? "Visit" : "Map"}
          </button>
        );
      })}
      {(["Nearby", "Friends", "Privacy"] as const).map((tab) => (
        <button
          type="button"
          key={tab}
          aria-expanded={page === tab && !safety}
          className={page === tab ? "text-white" : "text-grey hover:text-white"}
          onClick={(e) => {
            e.currentTarget.blur();
            show(page === tab && !safety ? undefined : tab);
          }}
        >
          {tab}
          {tab === "Friends" && incoming > 0 && <span className="text-gold"> ({incoming})</span>}
        </button>
      ))}
      {visiting && (
        <button
          type="button"
          className="text-gold"
          onClick={(e) => {
            e.currentTarget.blur();
            send(
              roster?.visitRevision
                ? { type: "leave", id: crypto.randomUUID(), revision: roster.visitRevision }
                : { type: "leave" },
            );
          }}
        >
          {hosting ? "End visit" : "Leave visit"}
        </button>
      )}
      {(touch || compact) && (
        <button type="button" className="text-grey hover:text-white" onClick={close}>
          Close
        </button>
      )}
    </div>
  );

  const request = ask && (
    <div
      key={ask.id}
      className={`my-1 flex flex-wrap items-center gap-x-3 font-bold [&_button]:shrink-0 ${OVER_GAME}`}
    >
      <span className="font-serif font-medium">{requestText(ask)}</span>
      <button type="button" className="text-grey" onClick={() => setSafety(ask.from)}>
        Safety
      </button>
      {[true, false].map((accept) => (
        <button
          key={String(accept)}
          className={accept ? "text-gold" : "text-grey hover:text-white"}
          type="button"
          onClick={(e) => {
            e.currentTarget.blur();
            send({ type: "answer", id: ask.id, accept });
            dismiss(ask.id);
          }}
        >
          {accept ? "Accept" : "Decline"}
        </button>
      ))}
    </div>
  );

  function player(person: Player, connected?: boolean) {
    const { id } = person;
    const member = roster?.visit.some((p) => p.id === id);
    const friend = roster?.friends.find((p) => p.id === id);
    const offline = connected === false;
    const chosen = selected === id;
    const pending = friend && friend.state !== "friend";
    return (
      <li key={id} className="flex flex-wrap items-center gap-x-3">
        <button
          type="button"
          className={`flex-1 py-1 text-left font-serif hover:underline disabled:no-underline ${offline ? "text-grey" : member ? "text-mate" : "text-title"}`}
          aria-expanded={chosen || card?.id === id}
          onClick={(e) => {
            if (id === you || roster?.nearby.some((p) => p.id === id)) inspect(id, e);
            else select(chosen ? undefined : id);
          }}
        >
          {person.name}
          {roster?.host === id && " (Host)"}
        </button>
        {pending ? (
          friend.state === "incoming" ? (
            <>
              <button
                type="button"
                className="text-gold"
                onClick={() => send({ type: "friend", action: "accept", id })}
              >
                Accept
              </button>
              <button type="button" onClick={() => send({ type: "friend", action: "decline", id })}>
                Decline
              </button>
            </>
          ) : (
            <button type="button" onClick={() => send({ type: "friend", action: "cancel", id })}>
              Cancel request
            </button>
          )
        ) : offline ? (
          <span className="text-grey">Offline</span>
        ) : (
          page === "Friends" && <span className="text-mate">Online</span>
        )}
        {chosen && (
          <div className="flex w-full flex-wrap gap-x-4">
            {!offline && (
              <>
                {!member && !visiting && (
                  <button type="button" onClick={() => askHero(person, "visit")}>
                    Visit
                  </button>
                )}
                {!member && (!visiting || hosting) && (
                  <button type="button" className="text-gold" onClick={() => askHero(person, "invite")}>
                    Invite
                  </button>
                )}
                <button type="button" className="text-whisper" onClick={() => startWhisper(person)}>
                  Whisper
                </button>
                {!friend && (
                  <button type="button" onClick={() => send({ type: "request", id })}>
                    Add friend
                  </button>
                )}
              </>
            )}
            <button type="button" onClick={() => setSafety(person)}>
              Safety
            </button>
          </div>
        )}
      </li>
    );
  }
  function askHero(person: Player, kind: Ask["kind"]) {
    send({ type: "ask", kind, to: { id: person.id } });
    show();
  }

  const others = roster?.nearby.filter((p) => !roster.visit.some((v) => v.id === p.id)) ?? [];
  function submit() {
    if (!action || tooLong) return;
    send(action);
    setText("");
    // Until the server echoes this whisper, the last line may point at someone else.
    setLastSent(
      action.type === "chat" && "to" in action && "id" in action.to ? (picked ?? undefined) : undefined,
    );
    setPicked(undefined);
    if (!touch) input.current?.blur();
  }
  const content = expanded ? (
    <div className="my-1 max-h-[55dvmin] overflow-y-auto overscroll-contain font-bold">
      {roster &&
        (safety ? (
          <Safety
            key={safety.id}
            roster={roster}
            send={send}
            person={safety}
            back={() => setSafety(undefined)}
          />
        ) : page === "Privacy" ? (
          <Privacy roster={roster} send={send} />
        ) : page === "Friends" ? (
          <>
            <ul>{roster.friends.map((p) => player(p, p.online))}</ul>
            {!roster.friends.length && <p className="font-serif text-grey">No friends or requests.</p>}
            <FriendCode roster={roster} send={send} />
          </>
        ) : (
          <ul>
            {roster.visit.map((p) => player(p, p.connected))}
            {others.map((p) => player(p))}
            {!visiting && !others.length && <li className="font-serif text-grey">No other Heroes nearby.</li>}
          </ul>
        ))}
      {feedback && (
        <p role="status" className="text-gold">
          {feedback}
        </p>
      )}
    </div>
  ) : (
    <>
      <ol
        ref={list}
        aria-live="polite"
        className={`my-1 overflow-y-auto overscroll-none font-serif font-medium ${touch ? "max-h-[4.2em] leading-[1.4]" : `max-h-[min(9.5em,22vh)] ${OVER_GAME}`}`}
      >
        {lines.map((line) => (
          <ChatLine key={line.sequence} line={line} you={you} whisper={startWhisper} safety={setSafety} />
        ))}
      </ol>
      <div className="typing flex items-center border-t-2 border-white/25 pt-1 focus-within:border-white/60">
        <input
          ref={input}
          aria-label={whisper ? "Whisper" : visiting ? "Visit chat" : "Map chat"}
          aria-invalid={tooLong}
          disabled={!roster}
          enterKeyHint="send"
          value={text}
          placeholder={
            !roster
              ? "offline"
              : whisper && !partner
                ? "/w Name text"
                : `${touch ? (whisper ? "Whisper" : visiting ? "Visit chat" : "Map chat") : "T to chat"}${whisper && partner ? ` to ${partner.name}` : ""}`.trim()
          }
          className="min-w-0 flex-1 bg-transparent font-serif font-medium text-white placeholder:text-grey focus:outline-none"
          onChange={(e) => {
            if (whisper && !text) setPicked(partner);
            setText(e.target.value);
          }}
          onKeyDown={(e) => {
            if (e.nativeEvent.isComposing) return;
            if (e.key === "Escape") e.currentTarget.blur();
            if (e.key !== "Enter" || e.repeat || !action || tooLong) return;
            e.preventDefault();
            submit();
          }}
        />
        {touch && (
          <button
            type="button"
            className="text-gold disabled:text-grey"
            disabled={!action || tooLong}
            onPointerDown={(e) => e.preventDefault()}
            onClick={submit}
          >
            Send
          </button>
        )}
        {length >= CHAT_LIMIT && (
          <span className={tooLong ? "text-ko" : "text-grey"}>
            {length}/{CHAT_LIMIT}
          </span>
        )}
      </div>
    </>
  );
  const panel = (
    <section
      aria-label="Chat"
      onFocus={() => setOpen(true)}
      onMouseDown={(e) => {
        // Safari blurs the input without focusing buttons, collapsing chat before the click.
        if (!touch && (compact || hidden) && e.target instanceof Element && e.target.closest("button"))
          e.preventDefault();
      }}
      onBlur={(e) => {
        if (!touch && !e.currentTarget.contains(e.relatedTarget)) setOpen(false);
      }}
      className={`chat wrap-anywhere ${touch ? PHONE : expanded ? NEARBY : DESKTOP}`}
      onKeyDown={(e) => e.stopPropagation()}
    >
      {proceed}
      {tabs}
      {request}
      {content}
    </section>
  );
  if (!touch)
    return (
      <>
        {overlays}
        {panel}
      </>
    );
  // Outside .game so the chat can scroll.
  return (
    <>
      {overlays}
      {createPortal(
        <div ref={overlayRef} className="turns chat-open fixed inset-0 z-50 overscroll-none bg-black/35">
          <button type="button" aria-label="Dismiss chat" className="absolute inset-0" onClick={close} />
          {panel}
        </div>,
        document.body,
      )}
    </>
  );
}
