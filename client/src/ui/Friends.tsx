import { audiences, type Player, reasons, type SettingsAction, type SocialEvent } from "@dqix/wire/social";
import { useState } from "react";

type Props = {
  roster: Extract<SocialEvent, { type: "roster" }>;
  send: (action: SettingsAction) => void;
};

export function FriendCode({ roster, send }: Props) {
  const [code, setCode] = useState("");
  const [replace, setReplace] = useState(false);
  const half = roster.code.length / 2;
  if (!roster.code) return <p>Choose a Hero name first.</p>;
  return (
    <div className="mt-1 border-t border-white/25 pt-1">
      <div className="flex flex-wrap items-center gap-x-3">
        Your code
        <span className="select-all font-mono text-gold">
          {roster.code.slice(0, half)}-{roster.code.slice(half)}
        </span>
        {replace ? (
          <>
            <button
              type="button"
              onClick={() => {
                send({ type: "rotate" });
                setReplace(false);
              }}
            >
              Replace code
            </button>
            <button type="button" onClick={() => setReplace(false)}>
              Keep
            </button>
          </>
        ) : (
          <button type="button" className="text-grey" onClick={() => setReplace(true)}>
            New code
          </button>
        )}
      </div>
      <form
        className="typing my-1 flex gap-x-3"
        onSubmit={(e) => {
          e.preventDefault();
          send({ type: "request", code });
          setCode("");
        }}
      >
        <input
          aria-label="Friend code"
          autoComplete="off"
          maxLength={11}
          className="min-w-0 flex-1 border-b border-white/40 bg-black px-1 uppercase"
          placeholder="Friend code"
          value={code}
          onChange={(e) => setCode(e.target.value)}
        />
        <button
          type="submit"
          onMouseDown={(e) => e.preventDefault()}
          className="text-title disabled:text-grey"
          disabled={!code.trim()}
        >
          Send request
        </button>
      </form>
    </div>
  );
}

export function Privacy({ roster, send }: Props) {
  return (
    <>
      <p className="font-serif">Who can see and contact you?</p>
      <div className="my-1 flex flex-wrap gap-x-4">
        {audiences.map((audience) => (
          <button
            type="button"
            key={audience}
            aria-pressed={roster.audience === audience}
            className="capitalize text-grey aria-pressed:text-gold hover:text-white"
            onClick={() => send({ type: "privacy", audience })}
          >
            {audience}
          </button>
        ))}
      </div>
      <p className="font-normal">
        With Friends selected, others need your code to send requests. Choosing Nobody cancels pending
        requests. Current Visits continue. At the Quester’s Rest, nearby players automatically exchange guest
        cards. Changing this setting can’t recall cards already saved.
      </p>
      {roster.protections.map(({ id, name, mode }) => (
        <div key={id} className="mt-1 flex justify-between gap-2 border-t border-white/25 pt-1">
          <span className="font-serif">
            {name} <span className="text-grey">#{id.slice(-4)}</span>
          </span>
          <button type="button" onClick={() => send({ type: "protect", id, mode: "allow" })}>
            {mode === "mute" ? "Unmute" : "Unblock"}
          </button>
        </div>
      ))}
    </>
  );
}

export function Safety({ roster, send, person, back }: Props & { person: Player; back: () => void }) {
  const [step, setStep] = useState<"report" | "block" | "remove">();
  const { id, name } = person;
  const protection = roster.protections.find((p) => p.id === id);
  function finish(action: SettingsAction) {
    send(action);
    back();
  }
  return (
    <>
      <div className="flex justify-between gap-x-3">
        <span className="font-serif text-title">
          {name} <span className="text-grey">#{id.slice(-4)}</span>
        </span>
        <button type="button" onClick={() => (step ? setStep(undefined) : back())}>
          Back
        </button>
      </div>
      <div className="flex flex-wrap gap-x-4">
        {step === "report" ? (
          <>
            <p className="w-full font-normal">
              Save a local report with the two account IDs, reason and time?
            </p>
            {reasons.map((reason) => (
              <button type="button" key={reason} onClick={() => finish({ type: "report", id, reason })}>
                {reason}
              </button>
            ))}
          </>
        ) : step === "block" ? (
          <>
            <p className="font-normal">
              Block all their Heroes and clear friendships and requests? Current Visits continue.
            </p>
            <button
              type="button"
              className="text-gold"
              onClick={() => finish({ type: "protect", id, mode: "block" })}
            >
              Block account
            </button>
          </>
        ) : step === "remove" ? (
          <>
            <p className="w-full font-normal">Remove {name} from friends?</p>
            <button type="button" onClick={() => finish({ type: "friend", id, action: "remove" })}>
              Remove friend
            </button>
          </>
        ) : (
          <>
            {protection ? (
              <button type="button" onClick={() => finish({ type: "protect", id, mode: "allow" })}>
                {protection.mode === "mute" ? "Unmute" : "Unblock"}
              </button>
            ) : (
              <button type="button" onClick={() => finish({ type: "protect", id, mode: "mute" })}>
                Mute chat
              </button>
            )}
            {protection?.mode !== "block" && (
              <button type="button" onClick={() => setStep("block")}>
                Block
              </button>
            )}
            <button type="button" onClick={() => setStep("report")}>
              Report
            </button>
            {roster.friends.some((f) => f.id === id && f.state === "friend") && (
              <button type="button" onClick={() => setStep("remove")}>
                Remove friend
              </button>
            )}
          </>
        )}
      </div>
    </>
  );
}
