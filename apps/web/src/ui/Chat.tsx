import { useEffect, useRef, useState } from "react";
import type { ChatLine } from "../net/map-room";

/** Map chat. Enter focuses the box when the game has focus; Escape gives it back. */
export function Chat({
  lines,
  canSend,
  onSend,
}: {
  lines: readonly ChatLine[];
  canSend: boolean;
  onSend: (text: string) => void;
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

  return (
    <div className="chat">
      <ol ref={list}>
        {lines.map((l) => (
          <li key={`${l.at}-${l.id}`}>
            <span className="name">{l.name}</span>
            {l.text}
          </li>
        ))}
      </ol>
      <input
        ref={input}
        value={text}
        maxLength={200}
        placeholder={canSend ? "T to chat" : "offline"}
        disabled={!canSend}
        onChange={(e) => setText(e.target.value)}
        onKeyDown={(e) => {
          if (e.key === "Escape") input.current?.blur();
          if (e.key !== "Enter") return;
          const t = text.trim();
          if (t) onSend(t);
          setText("");
          input.current?.blur();
        }}
      />
    </div>
  );
}
