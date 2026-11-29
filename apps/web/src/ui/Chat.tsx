import type { PlayerId } from "@dqix-mmo/protocol";
import { type Ref, useEffect, useMemo, useRef, useState } from "react";
import type { ChatLine } from "../net/map-room";
import { toggleControls } from "./Controls";
import { type ChatSend, parseChat } from "./chat-input";

/** A player picked to whisper to (a Hero card's Whisper); `n` changes on every pick. */
export interface WhisperTo {
  id: PlayerId;
  name: string;
  n: number;
}

type Tab = "map" | "party" | "whisper";
const TABS: { tab: Tab; name: string }[] = [
  { tab: "map", name: "Map" },
  { tab: "party", name: "Party" },
  { tab: "whisper", name: "Whisper" },
];

/**
 * The chat box: Map chat, Party chat and whispers, in one list. The tab
 * picks where a plain line goes (Whisper: to whoever you last whispered
 * with); `/p text` and `/w Name text` work from any tab. T focuses the box
 * when the game has focus; Escape gives it back.
 */
export function Chat({
  ref,
  lines,
  you,
  canSend,
  onSend,
  whisperTo,
}: {
  ref?: Ref<HTMLDivElement>;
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
    <div className="chat" ref={ref}>
      <div className="tabs">
        {TABS.map((t) => (
          <button
            key={t.tab}
            type="button"
            className={t.tab === tab ? "on" : ""}
            onClick={() => {
              setTab(t.tab);
              input.current?.focus();
            }}
          >
            {t.name}
          </button>
        ))}
        <button type="button" className="help" title="Controls and settings (?)" onClick={toggleControls}>
          ?
        </button>
      </div>
      <ol ref={list}>
        {lines.map((l, i) => (
          <li key={i} className={l.scope}>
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
                : tab === "party"
                  ? { scope: "party", text: t }
                  : partner && { scope: "whisper", to: { id: partner.id }, text: t };
          if (send) onSend(send);
          setText("");
          input.current?.blur();
        }}
      />
    </div>
  );
}

function Line({ l, you }: { l: ChatLine; you: PlayerId | null }) {
  switch (l.scope) {
    case "notice":
      return <>{l.text}</>;
    case "whisper":
      return (
        <>
          <span className="name">{l.id === you ? `to ${l.to?.name ?? "?"}` : `from ${l.name}`}</span>
          {l.text}
        </>
      );
    default:
      return (
        <>
          <span className="name">{l.name}</span>
          {l.text}
        </>
      );
  }
}
