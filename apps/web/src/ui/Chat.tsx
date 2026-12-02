import type { PlayerId } from "@dqix-mmo/protocol";
import { type Ref, useEffect, useMemo, useRef, useState } from "react";
import type { ChatLine } from "../net/map-room";
import { toggleControls } from "./Controls";
import { type ChatSend, parseChat } from "./chat-input";
import { Cursor, HUD_PART, OVER_GAME } from "./kit";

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
 * T focuses the box when the game has focus; Escape gives it back.
 */
export function Chat({
  ref,
  lines,
  you,
  canSend,
  onSend,
  whisperTo,
  here = "Map",
}: {
  ref?: Ref<HTMLDivElement>;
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

  useEffect(() => {
    list.current?.scrollTo({ top: list.current.scrollHeight });
  }, [lines]);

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
    input.current?.focus();
  }, [whisperTo]);

  const placeholder = !canSend
    ? "offline"
    : tab === "whisper" && !partner
      ? "/w Name text"
      : `T to chat${tab === "whisper" && partner ? ` to ${partner.name}` : ""}, ? controls`;
  return (
    <div
      className={`chat absolute bottom-0 left-0 w-[min(400px,calc(100%-16px),var(--hud-side,400px))] rounded-tr-xl bg-linear-to-t from-black/70 via-black/45 to-transparent px-2.5 pt-5 pb-1.5 text-[clamp(12px,0.72vw,15px)] ${HUD_PART}`}
      ref={ref}
    >
      <div className={`tabs flex flex-wrap items-center gap-x-3 font-extrabold ${OVER_GAME}`}>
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
            onClick={() => {
              setTab(t.tab);
              input.current?.focus();
            }}
          >
            <Cursor shown={t.tab === tab} />
            {t.name}
          </button>
        ))}
        <button
          type="button"
          className="help ml-auto rounded border-2 border-grey px-1.5 text-[0.85em] leading-4 text-grey hover:border-white hover:text-white"
          title="Controls, settings and feedback (?)"
          onClick={toggleControls}
        >
          ?
        </button>
      </div>
      <ol
        ref={list}
        className={`my-1 max-h-[min(9.5em,22vh)] overflow-y-auto font-serif font-medium ${OVER_GAME}`}
      >
        {lines.map((l, i) => (
          <li key={i} className={`${l.scope} ${LINE_TONE[l.scope] ?? ""}`}>
            <Line l={l} you={you} />
          </li>
        ))}
      </ol>
      <input
        ref={input}
        value={text}
        maxLength={220}
        placeholder={placeholder}
        disabled={!canSend}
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
          input.current?.blur();
        }}
      />
    </div>
  );
}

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
