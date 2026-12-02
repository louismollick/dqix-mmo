import { useState } from "react";
import { canSendFeedback, sendFeedback } from "../report";
import { Command, Menu } from "./kit";

/**
 * Send feedback: a command that opens a box to write in, sent to PostHog
 * with the same context as the error reports (report.ts). In the Controls
 * panel (over the game and on a Visit), on the Hero list and on a page that
 * says what went wrong (App.tsx Notice). Hidden when the site has nowhere to
 * send it.
 */
export function Feedback({ className = "" }: { className?: string }) {
  const [step, setStep] = useState<"closed" | "writing" | "sent">("closed");
  const [text, setText] = useState("");
  if (!canSendFeedback) return null;
  if (step === "closed")
    return (
      <Command className={className} onClick={() => setStep("writing")}>
        Send feedback
      </Command>
    );
  if (step === "sent") return <p className={`feedback-sent text-grey ${className}`}>Sent. Thank you!</p>;
  const send = () => {
    sendFeedback(text.trim());
    setText("");
    setStep("sent");
  };
  return (
    <div className={`feedback w-full ${className}`}>
      <textarea
        // biome-ignore lint/a11y/noAutofocus: opened by its own command, to type in at once
        autoFocus
        rows={4}
        maxLength={2000}
        value={text}
        onChange={(e) => setText(e.target.value)}
        placeholder="What went wrong, or what would make it better?"
        className="block w-full resize-y rounded-md border-2 border-white/25 bg-black/40 px-2 py-1 font-serif font-medium text-white placeholder:text-grey focus:border-white/60 focus:outline-none"
      />
      <Menu
        row
        className="mt-1.5"
        items={[
          { label: "Send", onClick: send, disabled: !text.trim() },
          { label: "Cancel", onClick: () => setStep("closed") },
        ]}
      />
    </div>
  );
}
