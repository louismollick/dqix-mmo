import type { PlayerId } from "@dqix-mmo/protocol";
import { useEffect, useMemo, useRef, useState, useSyncExternalStore } from "react";
import { createPortal, flushSync } from "react-dom";
import { touchMode } from "../game/touch";
import type { ChatLine } from "../net/map-room";
import { toggleControls } from "./Controls";
import { type ChatSend, parseChat } from "./chat-input";
import { Cursor, OVER_GAME } from "./kit";

/** A player picked to whisper to (a Hero card's Whisper); `n` changes on every pick. */
export interface WhisperTo {
  id: PlayerId;
  name: string;
  n: number;
}

type Tab = "map" | "whisper";

/**
 * The chat box: Map chat (or on a Visit, Visit chat: `here` names that tab)
 * and whispers, in one list. The tab picks where a plain line goes (Whisper:
 * to whoever you last whispered with); `/w Name text` works from either tab.
 * T focuses the box when the game has focus; Escape gives it back. Always
 * shown, over cutscenes, dialogue and menus too (the rest of the HUD makes way).
 *
 * On a touch screen (game/touch.ts) the bottom left is the stick's, so the
 * chat is a button in the top row beside the party (new lines show under it
 * for a moment, and how many came since you last looked), always there
 * like the touch controls, and opens at the top of the screen, above the
 * phone's keyboard: outside the game's page, so on a phone held upright
 * (turn.ts) it is upright, to type with the phone that way.
 */
export function Chat({
  lines,
  you,
  canSend,
  onSend,
  whisperTo,
  here = "Map",
}: {
  here?: string;
  lines: readonly ChatLine[];
  you: PlayerId | null;
  canSend: boolean;
  onSend: (send: ChatSend) => void;
  whisperTo: WhisperTo | null;
}) {
  const [text, setText] = useState("");
  const [tab, setTab] = useState<Tab>("map");
  /** Who a plain line on the Whisper tab goes to: the last one whispered with, or picked. */
  const partner = useMemo(() => {
    const last = lines.findLast((l) => l.scope === "whisper");
    const fromLines = last && (last.id === you ? last.to : last.id ? { id: last.id, name: last.name } : null);
    return fromLines ?? whisperTo;
  }, [lines, you, whisperTo]);
  const input = useRef<HTMLInputElement>(null);
  const list = useRef<HTMLOListElement>(null);
  const touch = useSyncExternalStore(touchMode.subscribe, touchMode.get);
  /** Touch: the chat is open (else only its button shows). */
  const [open, setOpen] = useState(false);
  /** Touch: lines from others since the chat was last open, and the newest of them for a moment. */
  const [unread, setUnread] = useState(0);
  const [fresh, setFresh] = useState<readonly ChatLine[]>([]);
  /** The lines already counted (each line keeps its object; a full list drops its oldest, so not by count). */
  const [seen] = useState(() => new WeakSet(lines));

  useEffect(() => {
    list.current?.scrollTo({ top: list.current.scrollHeight });
    const added = lines.filter((l) => !seen.has(l));
    for (const l of added) seen.add(l);
    if (open || !added.some((l) => l.id !== you)) return;
    const others = added.filter((l) => l.id !== you);
    setUnread((n) => n + others.length);
    setFresh(others.slice(-2));
  }, [lines, open, you]);
  useEffect(() => {
    if (!fresh.length) return;
    const t = setTimeout(() => setFresh([]), 6000);
    return () => clearTimeout(t);
  }, [fresh]);
  useEffect(() => {
    if (!open) return;
    setUnread(0);
    setFresh([]);
    input.current?.focus();
  }, [open]);

  useEffect(() => {
    const onKey = (e: KeyboardEvent) => {
      if (e.code === "KeyT" && document.activeElement === document.body) {
        e.preventDefault();
        input.current?.focus();
      }
    };
    addEventListener("keydown", onKey);
    return () => removeEventListener("keydown", onKey);
  }, []);

  useEffect(() => {
    if (!whisperTo) return;
    setTab("whisper");
    setText(`/w ${whisperTo.name} `);
    setOpen(true);
    input.current?.focus();
  }, [whisperTo]);

  const placeholder = !canSend
    ? "offline"
    : tab === "whisper" && !partner
      ? "/w Name text"
      : touch
        ? tab === "whisper" && partner
          ? `to ${partner.name}`
          : ""
        : `T to chat${tab === "whisper" && partner ? ` to ${partner.name}` : ""}, ? controls`;
  const tabs = (
    <>
      {(
        [
          { tab: "map", name: here },
          { tab: "whisper", name: "Whisper" },
        ] as const
      ).map((t) => (
        <button
          key={t.tab}
          type="button"
          className={`flex items-center gap-0.5 ${t.tab === tab ? "on" : "text-grey hover:text-white"}`}
          onPointerDown={(e) => e.preventDefault()} // (the keyboard stays up)
          onClick={() => {
            setTab(t.tab);
            input.current?.focus();
          }}
        >
          <Cursor shown={t.tab === tab} />
          {t.name}
        </button>
      ))}
    </>
  );
  const log = (className: string) => (
    <ol ref={list} className={`overflow-y-auto overscroll-none font-serif font-medium ${className}`}>
      {lines.map((l, i) => (
        <li key={i} className={`${l.scope} ${LINE_TONE[l.scope] ?? ""}`}>
          <Line l={l} you={you} />
        </li>
      ))}
    </ol>
  );
  const field = (
    <input
      ref={input}
      value={text}
      maxLength={220}
      placeholder={placeholder}
      disabled={!canSend}
      enterKeyHint="send"
      className="w-full border-t-2 border-white/25 bg-transparent pt-1 font-serif font-medium text-white placeholder:text-grey focus:border-white/60 focus:outline-none"
      onChange={(e) => setText(e.target.value)}
      onKeyDown={(e) => {
        if (e.key === "Escape") input.current?.blur();
        if (e.key !== "Enter") return;
        const t = text.trim();
        if (t && !t.startsWith("/") && tab === "whisper" && !partner) return; // no one to whisper to yet: the line stays
        const send: ChatSend | null = t.startsWith("/")
          ? parseChat(text, whisperTo)
          : !t
            ? null
            : tab === "map"
              ? { scope: "map", text: t }
              : partner && { scope: "whisper", to: { id: partner.id }, text: t };
        if (send) onSend(send);
        setText("");
        if (!touch) input.current?.blur(); // (touch: the keyboard stays up for the next line, till Close)
      }}
    />
  );
  const help = (className: string) => (
    <button
      type="button"
      className={className}
      title="Controls, settings and feedback (?)"
      onClick={toggleControls}
    >
      ?
    </button>
  );

  if (touch && open) {
    const close = () => {
      input.current?.blur();
      setOpen(false);
    };
    const panel = (
      // biome-ignore lint/a11y/noStaticElementInteractions: a tap beside the chat closes it; so does Close
      // biome-ignore lint/a11y/useKeyWithClickEvents: (Close)
      <div
        className="chat-open fixed inset-0 z-50 touch-pan-y overscroll-none bg-black/35"
        onClick={(e) => e.target === e.currentTarget && close()}
      >
        <div className="chat win absolute inset-x-2 top-2 bg-fill-solid px-3 pt-1.5 pb-1 text-[13px]">
          <div className="tabs flex items-center gap-x-3.5 font-extrabold">
            {tabs}
            <button
              type="button"
              className="ml-auto flex items-center gap-0.5 text-grey hover:text-white"
              onClick={close}
            >
              <Cursor shown={false} />
              Close
            </button>
          </div>
          {log("my-1 max-h-[4.2em] leading-[1.4]")}
          {field}
        </div>
      </div>
    );
    return createPortal(panel, document.body);
  }
  if (touch)
    return (
      <div className={`chat absolute top-2 ${TOUCH_ROW} flex flex-col gap-1`}>
        <div className="flex gap-2">
          <button
            type="button"
            className={`relative ${ICON}`}
            title="Chat"
            onClick={() => {
              // Focused in the tap itself: iOS opens the keyboard only for that.
              flushSync(() => setOpen(true));
              input.current?.focus();
            }}
          >
            <svg aria-hidden width="20" height="18" viewBox="0 0 20 18">
              <path
                d="M3 2h14a2 2 0 0 1 2 2v7a2 2 0 0 1-2 2H9l-5 4v-4H3a2 2 0 0 1-2-2V4a2 2 0 0 1 2-2z"
                fill="none"
                stroke="#fff"
                strokeWidth="2"
              />
            </svg>
            {unread > 0 && (
              <span
                className={`unread absolute -top-1 left-[41px] text-[13px] font-extrabold text-whisper ${OVER_GAME}`}
              >
                {unread}
              </span>
            )}
          </button>
          {help(`help text-[17px] font-extrabold ${ICON}`)}
        </div>
        <ol className={`w-[min(300px,40vw)] font-serif text-[12px] leading-[1.35] font-medium ${OVER_GAME}`}>
          {fresh.map((l, i) => (
            <li key={i} className={`${l.scope} ${LINE_TONE[l.scope] ?? ""}`}>
              <Line l={l} you={you} />
            </li>
          ))}
        </ol>
      </div>
    );
  return (
    // (clicks go through its shading to the game's windows under it: only the tabs, lines and field take them)
    <div className="chat pointer-events-none absolute bottom-0 left-0 w-[min(400px,calc(100%-16px),var(--hud-side,400px))] rounded-tr-xl bg-linear-to-t from-black/70 via-black/45 to-transparent px-2.5 pt-5 pb-1.5 text-[clamp(12px,0.72vw,15px)] [&_button,&_input,&_ol]:pointer-events-auto">
      <div className={`tabs flex flex-wrap items-center gap-x-3 font-extrabold ${OVER_GAME}`}>
        {tabs}
        {help(
          "help ml-auto rounded border-2 border-grey px-1.5 text-[0.85em] leading-4 text-grey hover:border-white hover:text-white",
        )}
      </div>
      {log(`my-1 max-h-[min(9.5em,22vh)] ${OVER_GAME}`)}
      {field}
    </div>
  );
}

/** Touch: the chat's row, right of the party's window (as wide as Social.tsx PARTY_W). */
const TOUCH_ROW = `left-[calc(min(clamp(176px,13vw,260px),var(--hud-side,260px))+16px)]`;
/** Touch: a square button in the chat's row. */
const ICON =
  "grid size-[38px] place-items-center rounded-[10px] border-2 border-rim/70 bg-[rgb(8_9_18/.55)] text-white";

/** Each kind of line's colour (its scope is also its class, for scripts). */
const LINE_TONE: Partial<Record<ChatLine["scope"], string>> = {
  notice: "text-grey",
  whisper: "text-whisper",
};

function Line({ l, you }: { l: ChatLine; you: PlayerId | null }) {
  switch (l.scope) {
    case "notice":
      return <>{l.text}</>;
    case "whisper":
      return (
        <>
          <span className={NAME}>{l.id === you ? `to ${l.to?.name ?? "?"}` : `from ${l.name}`}</span>
          {l.text}
        </>
      );
    default:
      return (
        <>
          <span className={`${NAME} ${l.scope === "visit" ? "text-mate" : "text-title"}`}>{l.name}</span>
          {l.text}
        </>
      );
  }
}

/** A speaker's name in a line: the menus' font. */
const NAME = "mr-1.5 font-sans font-extrabold";
