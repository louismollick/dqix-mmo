import type { Player, SocialAction, SocialEvent } from "@dqix/wire/social";
import { useEffect, useEffectEvent, useRef, useState, useSyncExternalStore } from "react";
import { createPortal, flushSync } from "react-dom";
import { touchMode } from "../game/touch.ts";
import { CHAT_LIMIT, chatLength, parseChat } from "./chat-input.ts";
import { Sword } from "./Sword.tsx";

type Props = {
  hero: string;
  send: (action: SocialAction) => void;
  subscribe: (fn: (message: SocialEvent) => void) => () => void;
};
type Roster = Extract<SocialEvent, { type: "roster" }>;
type Ask = Extract<SocialEvent, { type: "ask" }>;
type Line = Extract<SocialEvent, { type: "line" | "notice" }>;
const OVER_GAME = "[text-shadow:0_1px_2px_#000,0_0_4px_#000,0_0_1px_#000]";
const DESKTOP =
  "pointer-events-none absolute bottom-0 left-0 w-[min(400px,calc(100%-16px),var(--hud-side,400px))] rounded-tr-xl bg-linear-to-t from-black/70 via-black/45 to-transparent px-2.5 pt-5 pb-1.5 text-[clamp(12px,0.72vw,15px)] [&_button,&_input,&_ol]:pointer-events-auto";
const NEARBY = "win absolute bottom-2 left-2 z-10 w-[min(400px,95vw)] bg-fill-solid px-3 py-2";
const PHONE =
  "win sword-space absolute inset-x-2 top-2 max-h-[calc(100dvh-16px)] overflow-y-auto bg-fill-solid pr-3 pt-1.5 pb-1 text-[13px] [&_button]:min-h-8 [&_ol_button]:min-h-0";

function requestText(ask: Ask) {
  return ask.kind === "invite"
    ? `${ask.from.name} invites you to visit.`
    : `${ask.from.name} wants to visit you.`;
}

function ChatLine({ line, you, whisper }: { line: Line; you: string; whisper?: (p: Player) => void }) {
  if (line.type === "notice") return <li className="notice text-grey">{line.text}</li>;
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
    </li>
  );
}

export function Chat({ hero, send, subscribe }: Props) {
  const [roster, setRoster] = useState<Roster>();
  const [lines, setLines] = useState<Line[]>([]);
  const [asks, setAsks] = useState<Ask[]>([]);
  const [nearby, setNearby] = useState(false);
  const [selected, select] = useState<string>();
  const [text, setText] = useState("");
  const [whisper, setWhisper] = useState(false);
  const [picked, setPicked] = useState<Player | null>();
  const input = useRef<HTMLInputElement>(null);
  const list = useRef<HTMLOListElement>(null);
  const touch = useSyncExternalStore(touchMode.subscribe, touchMode.get);
  const [open, setOpen] = useState(false);
  const [unread, setUnread] = useState(0);
  const [fresh, setFresh] = useState<Line[]>([]);
  const you = roster?.you ?? hero;
  const host = roster?.visit[0];
  const ask = asks[0];

  function dismiss(id: string) {
    setAsks((all) => all.filter((a) => a.id !== id));
  }

  const receive = useEffectEvent((event: SocialEvent) => {
    switch (event.type) {
      case "roster":
        // Never retarget a draft when a Visit ends, gains a guest or changes map.
        if (roster?.room !== event.room && !whisper) setText("");
        setRoster(event);
        break;
      case "ask":
        setAsks((all) => (all.some((a) => a.id === event.id) ? all : [...all, event]));
        break;
      case "dismiss":
        dismiss(event.id);
        break;
      default:
        setLines((all) => [...all.slice(-99), event]);
        if (touch && !open && (event.type === "notice" || event.from.id !== you)) {
          setUnread((n) => n + 1);
          setFresh((all) => [...all.slice(-1), event]);
        }
    }
  });
  useEffect(() => subscribe(receive), [subscribe]);
  useEffect(() => {
    if (list.current) list.current.scrollTop = list.current.scrollHeight;
  }, [lines, nearby, open, touch]);
  useEffect(() => {
    if (!fresh.length) return;
    const timer = setTimeout(() => setFresh([]), 6000);
    return () => clearTimeout(timer);
  }, [fresh]);

  // Focus in the tap itself so iOS brings up its keyboard.
  function focusChat() {
    flushSync(() => {
      setNearby(false);
      if (touch) setOpen(true);
      setUnread(0);
      setFresh([]);
    });
    input.current?.focus();
  }
  function close() {
    input.current?.blur();
    setNearby(false);
    setOpen(false);
  }
  const shortcut = useEffectEvent((e: KeyboardEvent) => {
    if (e.defaultPrevented || e.ctrlKey || e.metaKey || e.altKey || e.repeat || e.isComposing) return;
    if (e.code === "KeyT" && (e.target === document.body || e.target instanceof HTMLButtonElement)) {
      e.preventDefault();
      focusChat();
    }
    if (e.key === "Escape" && (nearby || (touch && open))) {
      e.preventDefault();
      e.stopPropagation();
      if (e.target instanceof HTMLButtonElement) e.target.blur();
      close();
    }
  });
  useEffect(() => {
    addEventListener("keydown", shortcut, true);
    return () => removeEventListener("keydown", shortcut, true);
  }, []);

  const last = lines.findLast((l) => l.type === "line" && l.scope === "whisper");
  const recent = last?.type === "line" ? (last.from.id === you ? last.to : last.from) : null;
  // Freeze the recipient on the first keystroke. A new incoming whisper must never redirect a draft.
  const partner = picked === undefined ? (recent ?? null) : picked;
  function startWhisper(person: Player) {
    setPicked(person);
    setWhisper(true);
    setText(`/w ${person.name} `);
    focusChat();
  }
  const action = parseChat(text, whisper ? partner : null, whisper, roster?.room);
  const length = action?.type === "chat" ? chatLength(action.text) : 0;
  const tooLong = length > CHAT_LIMIT;

  if (touch && !open) {
    const count = unread + asks.length;
    return (
      <div className="chat touch-chat pointer-events-none absolute top-2 left-[calc(min(clamp(176px,13vw,260px),var(--hud-side,260px))+16px)] z-[16] flex flex-col gap-1 [[data-touch-layout=menu]_&]:mr-20">
        <div className="flex">
          <button
            type="button"
            title="Chat"
            aria-label="Chat"
            className="pointer-events-auto relative grid size-[38px] place-items-center rounded-[10px] border-2 border-rim/70 bg-[rgb(8_9_18/.55)]"
            onClick={focusChat}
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
    );
  }

  const tabs = (
    <div
      className={`tabs choices font-extrabold ${touch ? "gap-x-5 max-[380px]:text-xs max-[380px]:gap-x-2 max-[380px]:[&>:first-child]:mr-3" : `sword-space ${OVER_GAME}`}`}
    >
      {[false, true].map((privateChat) => {
        const active = !nearby && privateChat === whisper;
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
                setWhisper(privateChat);
              }
              focusChat();
            }}
          >
            {active && <Sword menu />}
            {privateChat ? "Whisper" : host ? "Visit" : "Map"}
          </button>
        );
      })}
      <button
        type="button"
        aria-expanded={nearby}
        className={nearby ? "text-white" : "text-grey hover:text-white"}
        onClick={(e) => {
          if (nearby) e.currentTarget.blur();
          select(undefined);
          setNearby(!nearby);
        }}
      >
        Nearby
      </button>
      {host && (
        <button
          type="button"
          className="text-gold"
          onClick={(e) => {
            e.currentTarget.blur();
            send({ type: "leave" });
          }}
        >
          {host.id === you ? "End visit" : "Leave visit"}
        </button>
      )}
      {touch && (
        <button type="button" className="ml-auto text-grey hover:text-white" onClick={close}>
          Close
        </button>
      )}
    </div>
  );

  const request = ask && (
    <div className={`my-1 flex items-center gap-x-3 font-bold [&_button]:shrink-0 ${OVER_GAME}`}>
      <span className="font-serif font-medium">{requestText(ask)}</span>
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
    const visiting = connected !== undefined;
    const offline = connected === false;
    const chosen = selected === person.id;
    return (
      <li key={person.id} className="flex flex-wrap items-center gap-x-4">
        <button
          type="button"
          className={`flex-1 py-1 text-left font-serif hover:underline disabled:no-underline ${offline ? "text-grey" : visiting ? "text-mate" : "text-title"}`}
          disabled={offline || person.id === you}
          aria-expanded={chosen}
          onClick={() => select(chosen ? undefined : person.id)}
        >
          {person.name}
          {host?.id === person.id && " (Host)"}
          {offline && " (Offline)"}
        </button>
        {chosen && !offline && (
          <>
            {!visiting && !host && (
              <button type="button" onClick={() => askHero(person, "visit")}>
                Visit
              </button>
            )}
            {!visiting && (!host || host.id === you) && (
              <button type="button" className="text-gold" onClick={() => askHero(person, "invite")}>
                Invite
              </button>
            )}
            <button type="button" className="text-whisper" onClick={() => startWhisper(person)}>
              Whisper
            </button>
          </>
        )}
      </li>
    );
  }
  function askHero(person: Player, kind: Ask["kind"]) {
    send({ type: "ask", kind, to: { id: person.id } });
    setNearby(false);
  }

  const others = roster?.nearby.filter((p) => !roster.visit.some((v) => v.id === p.id)) ?? [];
  const content = nearby ? (
    <ul className="my-1 max-h-[50dvh] overflow-y-auto overscroll-contain font-bold">
      {roster?.visit.map((p) => player(p, p.connected))}
      {others.map((p) => player(p))}
      {!host && !others.length && <li className="font-serif text-grey">No other Heroes nearby.</li>}
    </ul>
  ) : (
    <>
      <ol
        ref={list}
        aria-live="polite"
        className={`my-1 overflow-y-auto overscroll-none font-serif font-medium ${touch ? "max-h-[4.2em] leading-[1.4]" : `max-h-[min(9.5em,22vh)] ${OVER_GAME}`}`}
      >
        {lines.map((line, i) => (
          <ChatLine key={i} line={line} you={you} whisper={startWhisper} />
        ))}
      </ol>
      <div className="flex items-center border-t-2 border-white/25 pt-1 focus-within:border-white/60">
        <input
          ref={input}
          aria-label={whisper ? "Whisper" : host ? "Visit chat" : "Map chat"}
          aria-invalid={tooLong}
          disabled={!roster}
          enterKeyHint="send"
          value={text}
          placeholder={
            !roster
              ? "offline"
              : whisper && !partner
                ? "/w Name text"
                : `${touch ? "" : "T to chat"}${whisper && partner ? ` to ${partner.name}` : ""}`.trim()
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
            send(action);
            setText("");
            setPicked(undefined);
            if (!touch) e.currentTarget.blur();
          }}
        />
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
      className={`chat wrap-anywhere ${touch ? PHONE : nearby ? NEARBY : DESKTOP}`}
      onKeyDown={(e) => e.stopPropagation()}
    >
      {tabs}
      {request}
      {content}
    </section>
  );
  if (!touch) return panel;
  // Outside the rotated game page, upright like the phone's keyboard.
  return createPortal(
    <div className="chat-open fixed inset-0 z-50 touch-pan-y overscroll-none bg-black/35">
      <button type="button" aria-label="Dismiss chat" className="absolute inset-0" onClick={close} />
      {panel}
    </div>,
    document.body,
  );
}
