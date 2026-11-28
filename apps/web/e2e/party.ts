/**
 * Two players team up, end to end, through the UI as a player would: two
 * browser profiles, the real web app and the local server. A opens B's Hero
 * card from B's Ghost nameplate and invites B; B joins; they talk in Party
 * chat both ways; B whispers A from the who-list; A starts a Visit; B leaves.
 *
 * Needs your ROM and two saves standing in the Quester's Rest lobby with
 * different Hero names (never committed). Each profile builds the game from
 * the ROM first (scripts/build-toolchain-bundle.sh once). With `bun run dev`:
 *
 *   bun e2e/party.ts <rom.nds> <a.sav> <b.sav>
 *
 * Screenshots: e2e/party-a.png and e2e/party-b.png (in the Party, after the chat).
 */
import { chromium, type Page } from "playwright-core";
import { openPlayer, sleep } from "./player";

const [rom, saveA, saveB] = process.argv.slice(2);
if (!rom || !saveA || !saveB) throw new Error("usage: bun e2e/party.ts <rom.nds> <a.sav> <b.sav>");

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
/** Says something in the chat box, as typed. */
async function say(page: Page, text: string) {
  const input = page.locator(".chat input");
  await input.click();
  await input.fill(text);
  await input.press("Enter");
}

const browser = await chromium.launch({ channel: "chrome", headless: true });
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

  // A clicks B's nameplate on the field (the big screen: Screens' layout, at 1024x768 that is 4x).
  const [, px, py] = pa.plate ?? [0, 0, 0];
  const box = await a.locator("canvas").boundingBox();
  const k = Math.min((box?.width ?? 0) / 256, (box?.height ?? 0) / 192);
  const ox = (box?.x ?? 0) + ((box?.width ?? 0) - 256 * k) / 2;
  const oy = (box?.y ?? 0) + ((box?.height ?? 0) - 192 * k) / 2;
  await a.mouse.click(ox + px * k, oy + (py - 192) * k - 8);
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
  await card.getByRole("button", { name: "Invite" }).click();

  // B joins.
  const invite = b.locator(".party-panel .row", { hasText: `${nameA} invites you` });
  check(
    await invite.waitFor({ timeout: 10_000 }).then(
      () => true,
      () => false,
    ),
    `B is invited by ${nameA}`,
  );
  await invite.getByRole("button", { name: "Join" }).click();
  for (const [p, who] of [
    [a, "A"],
    [b, "B"],
  ] as const) {
    await p
      .locator(".party-panel button.mate")
      .nth(1)
      .waitFor({ timeout: 10_000 })
      .catch(() => {});
    const names = await p.locator(".party-panel button.mate").allInnerTexts();
    check(
      names.join(",") === `${nameA},${nameB}`,
      `${who}'s Party panel lists ${nameA}, ${nameB} (${names})`,
    );
  }
  check(await line(a, "notice", `${nameB} joined the Party.`), "A is told B joined");
  check(
    (await a.locator(".who button.mate", { hasText: nameB }).count()) === 1,
    "A's who-list marks B as Party",
  );
  check((await a.getByRole("button", { name: "Start Visit" }).count()) === 1, "the leader has Start Visit");
  check((await b.getByRole("button", { name: "Start Visit" }).count()) === 0, "others don't");

  // Party chat both ways.
  await say(a, "/p ready when you are");
  check(await line(b, "party", "ready when you are"), "B gets A's Party chat");
  await say(b, "/p on my way");
  check(await line(a, "party", "on my way"), "A gets B's Party chat");

  // B whispers A from A's Hero card in the who-list.
  await b.locator(".who button", { hasText: nameA }).click();
  await b.locator(".card").getByRole("button", { name: "Whisper" }).click();
  let draft = "";
  for (let i = 0; i < 20 && !draft; i++) {
    draft = await b.locator(".chat input").inputValue();
    if (!draft) await sleep(100);
  }
  if (!draft) await b.screenshot({ path: "e2e/party-b-whisper.png" });
  check(draft === `/w ${nameA} `, `Whisper starts "/w ${nameA} " (${JSON.stringify(draft)})`);
  await b.locator(".chat input").pressSequentially("just you");
  await b.locator(".chat input").press("Enter");
  check(await line(a, "whisper", `from ${nameB}just you`), "A gets B's whisper");
  check(await line(b, "whisper", `to ${nameA}just you`), "B sees it sent");
  await say(a, "and Map chat for all");
  check(await line(b, "map", "and Map chat for all"), "Map chat still works");
  // The leader starts a Visit: everyone in the Party hears of it (the Visit itself is visit.ts's).
  await a.getByRole("button", { name: "Start Visit" }).click();
  check(await line(b, "notice", `to ${nameA}'s world.`), "B hears the leader started a Visit");
  await a.screenshot({ path: "e2e/party-a.png" });
  await b.screenshot({ path: "e2e/party-b.png" });

  // B leaves: the Party of one ends.
  await b.locator(".party-panel").getByRole("button", { name: "Leave" }).click();
  check(await line(a, "notice", `${nameB} left the Party.`), "A is told B left");
  await a
    .locator(".party-panel")
    .waitFor({ state: "detached", timeout: 10_000 })
    .catch(() => {});
  check((await a.locator(".party-panel").count()) === 0, "A's Party is gone");
  check(
    await b
      .locator(".party-panel")
      .waitFor({ state: "detached", timeout: 10_000 })
      .then(
        () => true,
        () => false,
      ),
    "B's Party is gone",
  );
} finally {
  await browser.close();
}
