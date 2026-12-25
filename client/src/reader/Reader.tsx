import { useEffect, useRef, useState, useSyncExternalStore } from "react";
import { createPortal } from "react-dom";
import type { ReaderLine } from "../game/reader-text";
import { touchPad } from "../game/touch";
import type { Result } from "./dictionary";
import { groups, type Page, type ReaderState, remember } from "./history";
import { useDictionary, withSettings } from "./Settings";
import "./reader.css";

const paths = {
  book: "M12 6Q8 3 2 5V20Q8 18 12 21Q16 18 22 20V5Q16 3 12 6V21",
  now: "M3 9V4H9M15 4H21V9M21 15V20H15M9 20H3V15M7 12H17",
  history: "M3 11A9 9 0 1 1 5 18M3 5V11H9M12 7V12L16 14",
  close: "M5 5L19 19M19 5L5 19",
  add: "M12 5V19M5 12H19",
  done: "M4 13L9 18L20 6",
  error: "M12 5V13M12 18v.5",
  busy: "M21 12a9 9 0 1 1-9-9",
};
function Icon({ name }: { name: keyof typeof paths }) {
  return (
    <svg
      aria-hidden="true"
      viewBox="0 0 24 24"
      fill="none"
      stroke="currentColor"
      strokeWidth="2"
      strokeLinecap="round"
      strokeLinejoin="round"
      className={name === "busy" ? "animate-spin" : ""}
    >
      <path d={paths[name]} />
    </svg>
  );
}

// The browser extension needs real text at each glyph. Keep the canvas in
// charge of drawing, including the game's reveal and the scaled-down labels.
function ScanLine({ line }: { line: ReaderLine }) {
  const { x, y, width, height, text } = line;
  return (
    <span
      lang="ja"
      className="scan-line"
      style={{
        left: `${100 * x}%`,
        top: `${100 * y}%`,
        width: `${width * 100}%`,
        height: `${height * 100}%`,
      }}
      onPointerDown={(e) => {
        const canvas = e.currentTarget.parentElement?.querySelector("canvas");
        if (canvas) canvas.dispatchEvent(new PointerEvent("pointerdown", e.nativeEvent));
      }}
    >
      <span
        ref={(el) => {
          if (!el) return;
          const box = el.parentElement;
          if (box && el.offsetWidth)
            el.style.transform = `scale(${box.clientWidth / el.offsetWidth},${box.clientHeight / el.offsetHeight})`;
        }}
      >
        {text}
      </span>
    </span>
  );
}

type Pick = { line: string; offset: number; page: number };
function Sentence({
  line,
  page,
  pick,
  select,
}: {
  line: string;
  page: number;
  pick: Pick;
  select: (p: Pick) => void;
}) {
  const [words, setWords] = useState<string[]>([]);
  useEffect(() => {
    let current = true;
    import("./dictionary")
      .then((d) => d.segment(line))
      .then((parts) => {
        if (current) setWords(parts);
      })
      .catch(() => {
        if (current) setWords([...line]);
      });
    return () => {
      current = false;
    };
  }, [line]);
  if (!words.length) return <span>{line}</span>;
  let at = 0;
  return (
    <span>
      {words.map((word) => {
        const offset = at;
        at += word.length;
        if (!/[\p{L}\p{N}]/u.test(word)) return word;
        const active = pick.page === page && pick.line === line && pick.offset >= offset && pick.offset < at;
        return (
          <button
            key={offset}
            type="button"
            aria-pressed={active}
            onClick={() => select({ line, page, offset })}
          >
            {word}
          </button>
        );
      })}
    </span>
  );
}

type Status = "add" | "busy" | "done" | "error";
function Definition({
  pick,
  status,
  setStatus,
  shot,
  settings,
}: {
  pick: Pick;
  status: Status | null;
  setStatus: (s: Status) => void;
  shot: Promise<Blob | null>;
  settings: string;
}) {
  const [result, setResult] = useState<Result | null>();
  const [error, setError] = useState(false);
  useEffect(() => {
    let current = true;
    import("./dictionary")
      .then((d) => d.lookup(pick.line, pick.offset))
      .then((r) => {
        if (current) setResult(r);
      })
      .catch(() => {
        if (current) setError(true);
      });
    return () => {
      current = false;
    };
  }, [pick]);
  const add = async () => {
    if (!result) return;
    setStatus("busy");
    try {
      await withSettings(settings, async () => {
        const revision = settings.split("|")[0] ?? "";
        await (await import("./dictionary")).add(result, pick.page === 0 ? await shot : null, revision);
      });
      setStatus("done");
    } catch {
      setStatus("error");
    }
  };
  const label = {
    add: "Add to Anki",
    busy: "Adding to Anki",
    error: "Add to Anki failed. Retry",
    done: "In Anki",
  }[status ?? "add"];
  return (
    <>
      <header>
        <strong lang="ja">{result?.word ?? pick.line.slice(pick.offset, pick.offset + 1)}</strong>
        {result && result.word !== result.reading && <span lang="ja">{result.reading}</span>}
        {result && status && (
          <button
            type="button"
            className={`mine ${status}`}
            title={label}
            aria-label={label}
            onClick={add}
            disabled={status === "busy" || status === "done"}
          >
            <Icon name={status} />
          </button>
        )}
      </header>
      <div className="definitions">
        {result ? (
          <>
            <div className="text-grey">
              Jitendex {result.frequency && <span className="ml-3 text-title">JPDB {result.frequency}</span>}
            </div>
            <ol>
              {result.meanings.map((meaning) => {
                const [gloss, ...examples] = meaning.split("\n");
                return (
                  <li key={meaning}>
                    {gloss}
                    {examples.map((example, i) => (
                      <span key={`${i}-${example}`}>{example}</span>
                    ))}
                  </li>
                );
              })}
            </ol>
            {result.kanji?.map((k) => (
              <div key={k} className="mt-3 border-t border-rim-edge pt-2 text-title">
                {k}
              </div>
            ))}
          </>
        ) : error ? (
          "Lookup failed"
        ) : result === null ? (
          "No match"
        ) : (
          "…"
        )}
      </div>
    </>
  );
}

type Snapshot = { settings: string; current: Page; history: readonly Page[]; shot: Promise<Blob | null> };
function Panel({ snapshot, close, anki }: { snapshot: Snapshot; close: () => void; anki: boolean }) {
  const { current, history, shot } = snapshot;
  const first = current[0] ?? history[0]?.[0] ?? "";
  const [pick, setPick] = useState<Pick>({
    line: first,
    page: current.length ? 0 : 1,
    offset: Math.max(0, first.search(/\p{L}/u)),
  });
  // An add may finish after another word has been selected.
  const [cards, setCards] = useState<Record<string, Status>>({});
  const key = JSON.stringify(pick);
  const dialog = useRef<HTMLDialogElement>(null);
  useEffect(() => {
    const el = dialog.current;
    el?.showModal();
    const stop = (e: KeyboardEvent) => e.stopImmediatePropagation();
    window.addEventListener("keydown", stop, true);
    return () => {
      window.removeEventListener("keydown", stop, true);
      el?.close();
    };
  }, []);
  const lines = (page: Page, n: number) => (
    <div className="passage" lang="ja" key={n}>
      {page.map((line, i) => (
        <Sentence key={`${i}-${line}`} line={line} page={n} pick={pick} select={setPick} />
      ))}
    </div>
  );
  return createPortal(
    <dialog className="reader turns" ref={dialog} onCancel={close} aria-label="Japanese dictionary">
      <div className="transcript">
        {current.length > 0 && (
          <>
            <h2>
              <Icon name="now" />
              Now
            </h2>
            {lines(current, 0)}
          </>
        )}
        {history.length > 0 && (
          <>
            <h2>
              <Icon name="history" />
              History
            </h2>
            {history.map((p, i) => lines(p, i + 1))}
          </>
        )}
      </div>
      <div className="entry">
        <button className="close" type="button" aria-label="Close reader" onClick={close}>
          <Icon name="close" />
        </button>
        <Definition
          key={key}
          pick={pick}
          status={anki ? (cards[key] ?? "add") : null}
          setStatus={(s) => setCards((past) => ({ ...past, [key]: s }))}
          shot={shot}
          settings={snapshot.settings}
        />
      </div>
    </dialog>,
    document.body,
  );
}

export function Reader({
  reader,
  onChange,
  capture,
}: {
  reader: ReaderState;
  onChange: (open: boolean) => void;
  capture: () => Promise<Blob | null>;
}) {
  const lines = useSyncExternalStore(reader.subscribe, reader.snapshot);
  const { installed, value } = useDictionary();
  const [snapshot, setSnapshot] = useState<Snapshot | null>(null);
  const open = () => {
    const current = groups(reader.lines);
    const history = remember(reader.pages, current).slice(current.length ? 1 : 0);
    if (!current.length && !history.length) return;
    reader.open = true;
    onChange(true);
    touchPad.clear();
    touchPad.read();
    setSnapshot({
      settings: value,
      current,
      history,
      shot: installed !== "ready" ? capture() : Promise.resolve(null),
    });
  };
  const close = () => {
    reader.open = false;
    onChange(false);
    setSnapshot(null);
  };
  useEffect(() => {
    if (snapshot && snapshot.settings !== value) {
      reader.open = false;
      onChange(false);
      setSnapshot(null);
    }
  }, [snapshot, value, reader, onChange]);
  useEffect(
    () => () => {
      reader.open = false;
      onChange(false);
    },
    [reader, onChange],
  );
  return (
    <>
      {lines.map((line, i) => (
        <ScanLine key={i} line={line} />
      ))}
      {installed && (lines.length > 0 || reader.pages.length > 0) && (
        <button type="button" className="reader-book" aria-label="Japanese dictionary" onClick={open}>
          <Icon name="book" />
        </button>
      )}
      {snapshot && snapshot.settings === value && (
        <Panel snapshot={snapshot} close={close} anki={installed !== "ready"} />
      )}
    </>
  );
}
