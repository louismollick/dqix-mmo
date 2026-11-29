import type { PlayerId } from "@dqix-mmo/protocol";
import { useEffect, useRef, useState } from "react";
import type { ChatLine } from "../net/map-room";
import { type ChatSend, parseChat } from "./chat-input";

/** A player picked to whisper to (a Hero card's Whisper); `n` changes on every pick. */
export interface WhisperTo {
  id: PlayerId;
  name: string;
  n: number;
}

/**
 * The chat box: Map chat, Party chat (`/p`) and whispers (`/w Name`), in one
 * list. T focuses the box when the game has focus; Escape gives it back.
 */
export function Chat({
  lines,
  you,
  canSend,
  onSend,
  whisperTo,
}: {
  lines: readonly ChatLine[];
  you: PlayerId | null;
  canSend: boolean;
  onSend: (send: ChatSend) => void;
  whisperTo: WhisperTo | null;
}) {
  const [text, setText] = useState("");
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
    setText(`/w ${whisperTo.name} `);
    input.current?.focus();
  }, [whisperTo]);

  return (
    <div className="chat">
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
        placeholder={canSend ? "T to chat, /p Party, /w Name whisper, ? controls" : "offline"}
        disabled={!canSend}
        onChange={(e) => setText(e.target.value)}
        onKeyDown={(e) => {
          if (e.key === "Escape") input.current?.blur();
          if (e.key !== "Enter") return;
          const send = parseChat(text, whisperTo);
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
