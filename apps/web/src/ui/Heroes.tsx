import { titleName } from "@dqix-mmo/protocol/collection";
import { dqvcRestock, dqvcWeek } from "@dqix-mmo/protocol/dqvc";
import { type HeroRow, MAX_HEROES } from "@dqix-mmo/protocol/heroes";
import { useEffect, useState } from "react";
import { vocationName } from "../game/vocations";
import { createHero, deleteHero, downloadSave, listHeroes, type Token } from "../net/heroes";
import { readFile } from "../storage";
import { CollectionPage } from "./Collection";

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
 * The account's Heroes (up to MAX_HEROES), like a character select: play
 * one, start a new one, import a .sav, download or delete one, or look at
 * what it has collected (its title shows by its name). The game's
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
    return <CollectionPage token={token} player="me" hero={viewing} onClose={() => setViewing(null)} />;
  return (
    <div className="center">
      <div className="stack heroes">
        <h1>DQIX MMO</h1>
        {heroes?.map((h) => (
          <div className="hero-row" key={h.id}>
            <button type="button" className="link" disabled={busy} onClick={() => onPlay(h.id, false)}>
              {h.summary ? h.summary.name : "New Hero"}
            </button>
            {h.collection?.titles[0] && <span className="title">{titleName(h.collection.titles[0])}</span>}
            <span className="dim">
              {h.summary ? `${vocationName(h.summary.vocation)} Lv ${h.summary.level}` : "not saved yet"}
            </span>
            <span className="dim">{h.updated ? ago(h.updated) : ""}</span>
            {h.summary?.quick && (
              <button type="button" disabled={busy} onClick={() => onPlay(h.id, true)}>
                Load church save
              </button>
            )}
            {h.collection && (
              <button type="button" disabled={busy} onClick={() => setViewing(h.id)}>
                Collection
              </button>
            )}
            <button type="button" disabled={busy || !h.updated} onClick={() => download(h)}>
              Download
            </button>
            <button
              type="button"
              disabled={busy}
              onClick={() => {
                if (confirm(`Delete ${h.summary?.name ?? "this Hero"} and its save for good?`))
                  void act(() => deleteHero(token, h.id));
              }}
            >
              Delete
            </button>
          </div>
        ))}
        {heroes && !full && (
          <div className="row">
            <button type="button" disabled={busy} onClick={() => act(() => createHero(token))}>
              New Hero
            </button>
            <label className="button">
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
              <button
                type="button"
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
              </button>
            )}
          </div>
        )}
        {error && <p className="error">{error}</p>}
        <p className="dim">This week's DQVC runs until {restock()}</p>
      </div>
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
