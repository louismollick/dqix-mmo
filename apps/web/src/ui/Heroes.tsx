import { titleName } from "@dqix-mmo/protocol/collection";
import { dqvcRestock, dqvcWeek } from "@dqix-mmo/protocol/dqvc";
import { type HeroRow, MAX_HEROES } from "@dqix-mmo/protocol/heroes";
import { useEffect, useState } from "react";
import { vocationName } from "../game/vocations";
import { createHero, deleteHero, downloadSave, listHeroes, type Token } from "../net/heroes";
import { readFile } from "../storage";
import { CollectionPage } from "./Collection";
import { Command, Cursor, Menu, type MenuItem, NameTab, PAGE } from "./kit";

/** Set once this browser's old dqix.sav was imported. */
const IMPORTED = "dqix.imported";

/** "3 min ago", "2 h ago", "5 d ago". */
function ago(ms: number): string {
  const s = (Date.now() - ms) / 1000;
  if (s < 60) return "just now";
  if (s < 3600) return `${Math.floor(s / 60)} min ago`;
  if (s < 86400) return `${Math.floor(s / 3600)} h ago`;
  return `${Math.floor(s / 86400)} d ago`;
}

/**
 * The account's Heroes (up to MAX_HEROES), like the game's adventure logs:
 * a list to pick one from (a double click plays it), and the picked one's log
 * (its title, vocation, when it last saved) with its commands: play, load the
 * church save, its collection, download or delete. The game's
 * title resumes a Hero's quick save (the auto-save) when it has one, as the
 * original does; "Load church save" plays from the church's save instead. A save this
 * browser kept before Heroes lived on the server (dqix.sav in its storage)
 * is offered until it's imported once. The file stays: without accounts a
 * Hero lasts only as long as the tab.
 */
export function Heroes({
  token,
  onPlay,
}: {
  token: Token;
  /** `church`: from the church's save, the quick save on top of it dropped. */
  onPlay: (id: string, church: boolean) => void;
}) {
  const [heroes, setHeroes] = useState<HeroRow[] | null>(null);
  const [old, setOld] = useState<Uint8Array<ArrayBuffer> | null>(null);
  const [error, setError] = useState<string | null>(null);
  const [busy, setBusy] = useState(false);
  /** The Hero whose collection is open, or null for the list. */
  const [viewing, setViewing] = useState<string | null>(null);
  /** The Hero the cursor is on (the first until one is picked). */
  const [selected, setSelected] = useState<string | null>(null);

  const act = async (f: () => Promise<unknown>) => {
    setBusy(true);
    setError(null);
    try {
      await f();
      setHeroes(await listHeroes(token));
    } catch (e) {
      setError(e instanceof Error ? e.message : String(e));
    } finally {
      setBusy(false);
    }
  };

  useEffect(() => {
    void act(async () => setOld(localStorage.getItem(IMPORTED) ? null : await readFile("dqix.sav")));
  }, []);

  const importSave = (save: Uint8Array<ArrayBuffer>) => act(() => createHero(token, save));
  const download = (h: HeroRow) =>
    act(async () => {
      const save = await downloadSave(token, h.id);
      if (!save) throw new Error(`${h.summary?.name ?? "This Hero"} has no save yet`);
      const a = document.createElement("a");
      a.href = URL.createObjectURL(new Blob([save]));
      a.download = `${h.summary?.name ?? "hero"}.sav`;
      a.click();
      setTimeout(() => URL.revokeObjectURL(a.href), 60_000);
    });
  const full = (heroes?.length ?? 0) >= MAX_HEROES;

  if (viewing)
    return (
      <div className={PAGE}>
        <CollectionPage token={token} player="me" hero={viewing} onClose={() => setViewing(null)} />
      </div>
    );
  const sel = heroes?.find((h) => h.id === selected) ?? heroes?.[0];
  return (
    <div className={`${PAGE} grid place-items-start justify-center px-3 py-8 sm:place-items-center`}>
      <div className="heroes w-full max-w-[820px]">
        <h1 className="mb-6 text-center font-serif text-[clamp(26px,4vw,36px)] font-bold">DQIX MMO</h1>
        <div className="grid items-start gap-x-3 gap-y-8 md:grid-cols-[280px_1fr]">
          <div className="win px-2 py-2 pr-4">
            {heroes?.map((h) => (
              <button
                key={h.id}
                type="button"
                className="hero-row flex w-full items-center gap-1 py-0.5 text-left font-serif text-[19px] font-medium"
                onClick={() => setSelected(h.id)}
                onDoubleClick={() => !busy && onPlay(h.id, false)}
              >
                <Cursor shown={h.id === sel?.id} />
                <span className={h.summary ? "" : "text-grey"}>
                  {h.summary ? h.summary.name : "Unnamed Hero"}
                </span>
              </button>
            ))}
            {heroes && heroes.length > 0 && !full && <div className="my-1.5 border-t-2 border-white/15" />}
            {heroes && !full && (
              <div className="flex flex-col">
                <Command disabled={busy} onClick={() => act(() => createHero(token))}>
                  New Hero
                </Command>
                <label className="group flex cursor-pointer items-center gap-1">
                  <Cursor shown={false} className="group-hover:visible" />
                  Import .sav
                  <input
                    type="file"
                    accept=".sav"
                    hidden
                    disabled={busy}
                    onChange={async (e) => {
                      const f = e.target.files?.[0];
                      e.target.value = "";
                      if (f) await importSave(new Uint8Array(await f.arrayBuffer()));
                    }}
                  />
                </label>
                {old && (
                  <Command
                    disabled={busy}
                    onClick={() =>
                      act(async () => {
                        await createHero(token, old);
                        localStorage.setItem(IMPORTED, "1");
                        setOld(null);
                      })
                    }
                  >
                    Import this browser's save
                  </Command>
                )}
              </div>
            )}
          </div>
          {sel && (
            <AdventureLog
              h={sel}
              busy={busy}
              onPlay={(church) => onPlay(sel.id, church)}
              onCollection={() => setViewing(sel.id)}
              onDownload={() => download(sel)}
              onDelete={() => {
                if (confirm(`Delete ${sel.summary?.name ?? "this Hero"} and its save for good?`))
                  void act(() => deleteHero(token, sel.id));
              }}
            />
          )}
        </div>
        {error && <p className="error mt-4 text-center text-ko">{error}</p>}
        <p className="mt-6 text-center text-grey">This week's DQVC runs until {restock()}</p>
      </div>
    </div>
  );
}

/** The picked Hero's adventure log: who, what they've earned, when last saved, and what to do with them. */
function AdventureLog(props: {
  h: HeroRow;
  busy: boolean;
  onPlay: (church: boolean) => void;
  onCollection: () => void;
  onDownload: () => void;
  onDelete: () => void;
}) {
  const { h, busy } = props;
  const s = h.summary;
  const items: MenuItem[] = [{ label: "Play", onClick: () => props.onPlay(false), disabled: busy }];
  if (s?.quick) items.push({ label: "Load church save", onClick: () => props.onPlay(true), disabled: busy });
  if (h.collection) items.push({ label: "Collection", onClick: props.onCollection, disabled: busy });
  items.push(
    { label: "Download", onClick: props.onDownload, disabled: busy || !h.updated },
    { label: "Delete", onClick: props.onDelete, disabled: busy },
  );
  const title = h.collection?.titles[0];
  return (
    <div key={h.id} className="hero-log win relative px-4 pt-4 pb-3">
      <NameTab>Adventure log</NameTab>
      {s ? (
        <dl className="grid grid-cols-[auto_1fr] gap-x-4 gap-y-0.5">
          <dt className="text-grey">Hero</dt>
          <dd className="font-serif font-bold">{s.name}</dd>
          {title && (
            <>
              <dt className="text-grey">Title</dt>
              <dd className="title text-title">{titleName(title)}</dd>
            </>
          )}
          <dt className="text-grey">Vocation</dt>
          <dd>
            {vocationName(s.vocation)} Lv {s.level}
          </dd>
          <dt className="text-grey">Saved</dt>
          <dd>{h.updated ? ago(h.updated) : "never"}</dd>
          <dt className="text-grey">Resumes</dt>
          <dd>{s.quick ? "Quick save" : "Church save"}</dd>
        </dl>
      ) : (
        <p className="text-grey">Not saved yet: Play starts a new adventure.</p>
      )}
      <Menu row className="mt-3 gap-y-1" items={items} />
    </div>
  );
}

/** When DQVC's stock changes next (protocol dqvc.ts: the same moment for everyone), e.g. "Fri 3:00 AM". */
const restock = () =>
  new Date(dqvcRestock(dqvcWeek())).toLocaleString(undefined, {
    weekday: "short",
    hour: "numeric",
    minute: "2-digit",
  });
