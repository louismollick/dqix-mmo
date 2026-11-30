/**
 * Two players go on a Visit, end to end, through the UI as a player would:
 * two browser profiles, the real web app and the local server. B whispers A
 * from the who-list; A opens B's Hero card from B's Ghost nameplate and
 * invites B to A's world; B says Visit: both tabs go to the Visit's page, A
 * presses Start in the lobby (the Visit bot brings B over to A's world),
 * their saves untouched while it lasts. They talk in Visit chat, A presses
 * End the party's Visit, and both are back on their Home World pages with a
 * save written at the end (more play time than before the Visit). Going in,
 * each page first makes and stores a quick save (the Visit boots from it).
 *
 * Needs your ROM and two saves standing in the Quester's Rest lobby with
 * different Hero names, past the point where Pavo opens the Rapportal
 * (never committed). Each profile builds the game from the ROM first
 * (scripts/build-toolchain-bundle.sh once). With `bun run dev`:
 *
 *   bun e2e/invite.ts <rom.nds> <a.sav> <b.sav> [--restart | --crash]
 *
 *   --restart  before ending, a third player (a bare Social socket, no game)
 *              asks to visit A's world and A allows it: both end, store, and
 *              go straight on to the next Visit, A presses Start without
 *              waiting for the third, then the end as usual
 *   --crash    before ending, B's tab closes: A's PC plays B's console home,
 *              the Visit ends by itself, and B's Hero on the server gets the
 *              save B earned (more play time); then the script stops
 *   --crash-host   the same with A's tab (the Host's): B's PC plays it home,
 *              after B's own console is back
 *
 * Screenshots: e2e/invite-a.png and e2e/invite-b.png (asked, before the
 * Visit), e2e/invite-lobby-a.png (the lobby), e2e/invite-visit-a.png and
 * e2e/invite-visit-b.png (in the Visit), e2e/invite-allow-a.png (--restart:
 * the Host asked).
 */

import { hasQuickSave } from "@dqix-mmo/protocol/save";
import type { Page } from "playwright-core";
import type { DqixModule } from "../src/engine/engine";
import { APP, keptSave, openPlayer, playTime, profiles, sleep } from "./player";

const [rom, saveA, saveB] = process.argv.slice(2).filter((a) => !a.startsWith("--"));
const RESTART = process.argv.includes("--restart");
const CRASH_HOST = process.argv.includes("--crash-host");
const CRASH = process.argv.includes("--crash") || CRASH_HOST;
if (!rom || !saveA || !saveB) throw new Error("usage: bun e2e/invite.ts <rom.nds> <a.sav> <b.sav>");

/** The page is back on its Home World page (the Visit's page went home). */
const atHome = (page: Page) => !new URL(page.url()).searchParams.has("visit");
const same = (x: Uint8Array, y: Uint8Array) => x.length === y.length && x.every((v, i) => v === y[i]);

type Probe = {
  /** The other player's Hero name, from the Map room. */
  other: string | null;
  /** Where the first Ghost's nameplate is, in the 256x384 picture of both screens (engine/runtime/ghost.h). */
  plate: [number, number, number] | null;
};
const probe = (page: Page) =>
  page.evaluate((): Probe | null => {
    type Module = { HEAPU8: Uint8Array; _dqix_ghosts(): number };
    const d = (
      window as unknown as {
        __dqix?: {
          module: Module;
          room: { current: { you: string | null; players: Map<string, { look: { name: string } | null }> } };
        };
      }
    ).__dqix;
    if (!d) return null;
    const { you, players } = d.room.current;
    const t = [...new Int32Array(d.module.HEAPU8.buffer, d.module._dqix_ghosts(), 8 * 12)];
    const slot = [0, 1, 2, 3, 4, 5, 6, 7].find((s) => t[s * 12]);
    const plate =
      slot === undefined
        ? null
        : ([t[slot * 12 + 9], t[slot * 12 + 10], t[slot * 12 + 11]] as [number, number, number]);
    const other = [...players.entries()].find(([id, p]) => id !== you && p.look)?.[1].look?.name ?? null;
    return { other, plate };
  });

function check(ok: boolean, what: string) {
  console.log(`${ok ? "ok  " : "FAIL"} ${what}`);
  if (!ok) process.exitCode = 1;
}
/** Waits for a chat line of this kind with this text; true if it came. */
const line = (page: Page, scope: string, text: string) =>
  page
    .locator(`.chat li.${scope}`, { hasText: text })
    .first()
    .waitFor({ timeout: 10_000 })
    .then(() => true)
    .catch(() => false);
/** A screenshot at desktop size and one at a phone's (landscape, as the game plays): e2e/<name>.png and <name>-phone.png. */
async function shots(page: Page, name: string) {
  await page.screenshot({ path: `e2e/${name}.png` });
  const was = page.viewportSize();
  await page.setViewportSize({ width: 844, height: 390 });
  await sleep(800);
  await page.screenshot({ path: `e2e/${name}-phone.png` });
  if (was) await page.setViewportSize(was);
}
/** Says something in the chat box, as typed. */
async function say(page: Page, text: string) {
  const input = page.locator(".chat input");
  await input.click();
  await input.fill(text);
  await input.press("Enter");
}

const browser = profiles();
try {
  const a = await openPlayer(browser, "A", rom, saveA);
  const b = await openPlayer(browser, "B", rom, saveB);

  // Both in the field, each with the other's Ghost (and its nameplate) on.
  const start = Date.now();
  let pa: Probe | null = null;
  let pb: Probe | null = null;
  for (;;) {
    [pa, pb] = [await probe(a), await probe(b)];
    const s = (p: Probe | null) => (p ? `sees ${p.other ?? "-"} plate ${p.plate ?? "-"}` : "loading");
    console.log(`${((Date.now() - start) / 1000).toFixed(0)}s  A ${s(pa)}  B ${s(pb)}`);
    if (pa?.other && pb?.other && pa.plate?.[0] && pb.plate?.[0]) break;
    if (Date.now() - start > 360_000) throw new Error("timed out");
    await sleep(3000);
  }
  const [nameA, nameB] = [pb.other, pa.other];

  // B whispers A from A's Hero card in the who-list.
  await b.locator(".who button", { hasText: nameA }).click();
  await b.locator(".card").getByRole("button", { name: "Whisper" }).click();
  let draft = "";
  for (let i = 0; i < 20 && !draft; i++) {
    draft = await b.locator(".chat input").inputValue();
    if (!draft) await sleep(100);
  }
  if (!draft) await b.screenshot({ path: "e2e/invite-b-whisper.png" });
  check(draft === `/w ${nameA} `, `Whisper starts "/w ${nameA} " (${JSON.stringify(draft)})`);
  await b.locator(".chat input").pressSequentially("just you");
  await b.locator(".chat input").press("Enter");
  check(await line(a, "whisper", `from ${nameB}just you`), "A gets B's whisper");
  check(await line(b, "whisper", `to ${nameA}just you`), "B sees it sent");
  await say(a, "and Map chat for all");
  check(await line(b, "map", "and Map chat for all"), "Map chat still works");
  // A clicks B's nameplate on the field: where the bottom screen's point is on the page, through
  // the engine's layout (Enhanced, web_gl.c dqix_gl_layout), or Screens' own (Classic: 4x at 1024x768)
  const [, px = 0, py = 0] = pa.plate ?? [];
  const at = await a.evaluate(
    ([x = 0, y = 0]) => {
      const m = (window as unknown as { __dqix: { module: DqixModule } }).__dqix.module;
      const c = document.querySelector("canvas.over") as HTMLCanvasElement;
      const box = c.getBoundingClientRect();
      const l = m._dqix_gl_layout();
      if (!l) {
        const k = Math.min(box.width / 256, box.height / 192);
        return {
          x: box.x + (box.width - 256 * k) / 2 + x * k,
          y: box.y + (box.height - 192 * k) / 2 + y * k,
        };
      }
      const [bx = 0, by = 0, bw = 0, bh = 0, off = 0, cols = 256] = new Float32Array(
        m.HEAPU8.buffer,
        l + 24,
        6,
      );
      const side = new Float32Array(m.HEAPU8.buffer, l, 24)[13] ?? 0;
      const d = devicePixelRatio;
      return { x: box.x + (bx + (x + side - off) * (bw / cols)) / d, y: box.y + (by + y * (bh / 192)) / d };
    },
    [px, py - 192],
  );
  await a.mouse.click(at.x, at.y - 8);
  const card = a.locator(".card");
  const opened = await card.waitFor({ timeout: 5000 }).then(
    () => true,
    () => false,
  );
  check(
    opened && ((await card.textContent()) ?? "").includes(nameB),
    `A opened ${nameB}'s Hero card from the nameplate`,
  );
  if (!opened) {
    // Fall back to the who-list, so the rest still runs.
    await a.locator(".who button", { hasText: nameB }).click();
  }
  console.log(`card: ${(await card.locator("> *").allInnerTexts()).join(" | ")}`);
  const before = [await keptSave(a), await keptSave(b)] as const; // (before the quick save each makes going in)
  await card.getByRole("button", { name: "Invite" }).click();
  check(await line(a, "notice", `Invited ${nameB} to your world.`), "A is told the invite went");

  // B is asked, and says Visit: both go to the Visit's page.
  const ask = b.locator(".asks [data-urgent]", { hasText: `Visit ${nameA}'s world?` });
  check(
    await ask.waitFor({ timeout: 10_000 }).then(
      () => true,
      () => false,
    ),
    `B is asked to visit ${nameA}'s world`,
  );
  await a.screenshot({ path: "e2e/invite-a.png" });
  await shots(b, "invite-b");
  await ask.getByRole("button", { name: "Visit" }).click();

  // The lobby: A (the Host) presses Start once B is in.
  const startButton = a.locator(".who").getByRole("button", { name: "Start" });
  check(
    await startButton.waitFor({ timeout: 300_000 }).then(
      () => true,
      () => false,
    ),
    "A's lobby has Start once B is in",
  );
  check((await b.locator(".who").getByRole("button", { name: "Start" }).count()) === 0, "B has no Start");
  await shots(a, "invite-lobby-a");
  await startButton.click();
  await partyVisit(a, b, before, nameA);
} finally {
  await browser.close();
}

type VisitProbe = {
  status: string;
  reason: string | null;
  frame: number;
  ready: boolean;
  ended: boolean;
  phases: string;
  players: number;
  /** The text on the screen over the game (loading, ending, or "Not saved: ..."). */
  screen: string | null;
};
/** What a tab's Visit is doing (window.__visit, set in dev), or null before it has one. */
function visitProbe(page: Page): Promise<VisitProbe | null> {
  if (!new URL(page.url()).searchParams.has("visit")) return Promise.resolve(null);
  return page
    .evaluate((): VisitProbe | null => {
      const v = (
        window as unknown as {
          __visit?: {
            runner: {
              stats: {
                frame: number;
                readyAt: number | null;
                endedAt: number | null;
                bots: { phase: number }[];
              };
            };
            room: { current: { status: string; reason: string | null; players: unknown[] } };
          };
        }
      ).__visit;
      if (!v) return null;
      const s = v.runner.stats;
      return {
        status: v.room.current.status,
        reason: v.room.current.reason,
        frame: s.frame,
        ready: s.readyAt !== null,
        ended: s.endedAt !== null,
        phases: s.bots.map((b) => b.phase).join(""),
        players: v.room.current.players.length,
        screen: document.querySelector(".loading, .center")?.textContent ?? null,
      };
    })
    .catch(() => null); // navigating
}

/** Both tabs into A's Visit, Visit chat, the end (after a restart with --restart), and both saves checked. */
async function partyVisit(a: Page, b: Page, before: readonly [Uint8Array, Uint8Array], nameA: string) {
  const t0 = Date.now();
  const s = () => ((Date.now() - t0) / 1000).toFixed(0);
  const show = (p: VisitProbe | null) => (p ? `f${p.frame} [${p.phases}] "${p.screen ?? ""}"` : "-");
  let pa: VisitProbe | null = null;
  let pb: VisitProbe | null = null;
  for (;;) {
    await sleep(2000);
    [pa, pb] = [await visitProbe(a), await visitProbe(b)];
    console.log(`visit ${s()}s  A ${show(pa)}  B ${show(pb)}`);
    if (pa?.status === "ended" || pb?.status === "ended")
      throw new Error(`the Visit ended: ${pa?.reason ?? pb?.reason}`);
    if (pa?.ready && pb?.ready) break;
    if (Date.now() - t0 > 600_000) throw new Error("the Visit never started");
  }
  check(pa.players === 2 && pb.players === 2, "both tabs are in A's Visit");
  const ready = (Date.now() - t0) / 1000;
  await say(a, "made it");
  check(await line(b, "visit", "made it"), "B gets A's Visit chat");
  await a.screenshot({ path: "e2e/invite-visit-a.png" });
  await b.screenshot({ path: "e2e/invite-visit-b.png" });
  // Each page made and stored a quick save before going (GameView's go()); the
  // game saved at Pavo going in, but the save the player keeps stays that one.
  const started = [await keptSave(a), await keptSave(b)] as const;
  check(hasQuickSave(started[0]) && hasQuickSave(started[1]), "both stored a quick save before the Visit");
  await sleep(5000);
  check(
    same(await keptSave(a), started[0]) && same(await keptSave(b), started[1]),
    "the saves are untouched during the Visit",
  );

  // Play ten seconds at least, then end it from A's tab.
  const from = Math.max(pa.frame, pb.frame);
  while (Math.min((await visitProbe(a))?.frame ?? 0, (await visitProbe(b))?.frame ?? 0) < from + 600)
    await sleep(1000);
  if (RESTART) {
    const was = new URL(a.url()).searchParams.get("visit");
    // Cid, online with no game: asks to visit A's world (by name, as /visit Ann does); A allows it.
    const cid = await bareSocial("Cid");
    cid.send({ t: "ask", to: { name: nameA }, kind: "visit" });
    const allow = a.locator(".asks [data-urgent]", { hasText: "Allow Cid into your world?" });
    check(
      await allow.waitFor({ timeout: 10_000 }).then(
        () => true,
        () => false,
      ),
      "A is asked to allow Cid in, mid-Visit",
    );
    check(
      ((await allow.textContent()) ?? "").includes("Everyone reloads for a moment"),
      "with the note that everyone reloads",
    );
    await shots(a, "invite-allow-a");
    await allow.getByRole("button", { name: "Allow" }).click();
    const t1 = Date.now();
    for (;;) {
      await sleep(2000);
      const codes = [a, b].map((p) => new URL(p.url()).searchParams.get("visit"));
      [pa, pb] = [await visitProbe(a), await visitProbe(b)];
      console.log(
        `restart ${((Date.now() - t1) / 1000).toFixed(0)}s  ${codes.join(" ")}  A ${show(pa)}  B ${show(pb)}`,
      );
      if (codes.every((c) => c && c !== was) && !pa?.ready) {
        // (Cid never comes: A starts without waiting)
        const go = a.locator(".who").getByRole("button", { name: "Start" });
        if (await go.isVisible().catch(() => false)) {
          const coming = await a.locator(".who").textContent();
          check(!!coming?.includes("1 on the way"), `A's lobby shows Cid on the way (${coming})`);
          await go.click();
        }
      }
      if (codes.every((c) => c && c !== was) && pa?.ready && pb?.ready) break;
      if (Date.now() - t1 > 600_000) throw new Error("the restarted Visit never started");
    }
    check(pa.players === 2 && pb.players === 2, "both went straight on to the new Visit");
    console.log(`restart: playing again ${((Date.now() - t1) / 1000).toFixed(0)} s after Allow`);
    cid.close();
  }
  if (CRASH) {
    const [lost, stays, who, was] = CRASH_HOST ? [a, b, "A", before[0]] : [b, a, "B", before[1]];
    const hero = new URL(lost.url()).searchParams.get("hero");
    const anon = await lost.evaluate(() => sessionStorage.getItem("dqix-anon"));
    await lost.close(); // that player's PC is gone: the Visit ends by itself
    const tGone = Date.now();
    while (!atHome(stays)) {
      await sleep(2000);
      console.log(`crash ${((Date.now() - tGone) / 1000).toFixed(0)}s  ${show(await visitProbe(stays))}`);
      if (Date.now() - tGone > 300_000) throw new Error("the Visit never ended after the tab closed");
    }
    const saved = async () =>
      new Uint8Array(
        await stays.evaluate(
          async ([h, id]) => [
            ...new Uint8Array(await (await fetch(`/api/heroes/${h}/save?anon=${id}`)).arrayBuffer()),
          ],
          [hero, anon] as const,
        ),
      );
    let kept = await saved();
    for (let i = 0; i < 10 && (playTime(kept) ?? 0) <= (playTime(was) ?? 0); i++) {
      await sleep(1000);
      kept = await saved();
    }
    const [from, to] = [playTime(was), playTime(kept)];
    // Made at home at the end, like the save the other player kept (the same frames ran on both
    // consoles), not one from earlier in the Visit (going in is minutes before).
    const other = playTime(await keptSave(stays));
    check(
      from !== null && to !== null && other !== null && to > from && Math.abs(to - other) <= 30,
      `${who}'s Hero has the save the other PC played home for it (play time ${from} s before, ${to} s; the other's ${other} s)`,
    );
    return;
  }
  const tEnd = Date.now();
  await a.getByRole("button", { name: "End the party's Visit" }).click();
  for (;;) {
    await sleep(2000);
    [pa, pb] = [await visitProbe(a), await visitProbe(b)];
    console.log(
      `end ${((Date.now() - tEnd) / 1000).toFixed(0)}s  A ${atHome(a) ? "home" : show(pa)}  B ${atHome(b) ? "home" : show(pb)}`,
    );
    const done = (p: Page, x: VisitProbe | null) => atHome(p) || !!x?.screen?.includes("Not saved");
    if (done(a, pa) && done(b, pb)) break;
    if (Date.now() - tEnd > 300_000) throw new Error("the Visit never ended");
  }
  for (const [who, page, was] of [
    ["A", a, before[0]],
    ["B", b, before[1]],
  ] as const) {
    const [from, to] = [playTime(was), playTime(await keptSave(page))];
    check(
      atHome(page) && from !== null && to !== null && to > from,
      `${who} is home with a sealed save written at the end (play time ${from} s before the Visit, ${to} s kept)`,
    );
  }
  console.log(
    `visit: everyone in after ${ready.toFixed(0)} s; home ${((Date.now() - tEnd) / 1000).toFixed(0)} s after the end was asked; ${((Date.now() - t0) / 1000).toFixed(0)} s in all`,
  );
}

/** A player online in the Social room with no game: a socket that sends its Hero card and whatever it's told. */
async function bareSocial(name: string) {
  const url = new URL(`api/social/ws?anon=${crypto.randomUUID()}`, APP);
  url.protocol = url.protocol.replace("http", "ws");
  const ws = new WebSocket(url);
  await new Promise((r, e) => {
    ws.onopen = r;
    ws.onerror = e;
  });
  const send = (m: object) => ws.send(JSON.stringify(m));
  send({ t: "hero", hero: { name, vocation: 0, level: 1 } });
  return { send, close: () => ws.close() };
}
