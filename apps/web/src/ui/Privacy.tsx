import type { ReactNode } from "react";
import { PAGE } from "./kit";
import { DISCORD, GITHUB } from "./RomPicker";

/** When this policy last changed. */
const UPDATED = "December 2, 2026";

/**
 * The privacy policy (/privacy): what the site keeps, where, and why, in
 * plain words. Its own page, outside the game (main.tsx), so it loads with
 * no ROM, no sign-in and no engine. Keep it true to the code: the Clerk
 * account, the Heroes' saves (apps/server), the server's copy of the game
 * (apps/shadow), PostHog's error reports (report.ts).
 */
export function Privacy() {
  return (
    <div className={`${PAGE} px-4 py-10`}>
      <article className="mx-auto max-w-[680px] leading-relaxed">
        <a href="/" className="font-pixel text-[28px] font-bold text-gold no-underline">
          DQIX MMO
        </a>
        <h1 className="mt-4 mb-1 font-serif text-[28px] font-bold">Privacy policy</h1>
        <p className="mt-0 text-grey">Last updated {UPDATED}</p>

        <Section title="Your ROM">
          Your ROM never leaves your browser. The game is built from it on your own computer and kept in your
          browser's storage, so later visits start right away. Nothing from the ROM is uploaded to us.
        </Section>

        <Section title="Your account">
          Sign-in is handled by Clerk. When you sign in with Discord or Google, or with an emailed code, Clerk
          keeps your email address and the name and picture your Discord or Google account shares, so you can
          sign in again on any computer. Clerk sets cookies to keep you signed in. We use your account only to
          know which Heroes are yours.
        </Section>

        <Section title="Your Heroes">
          Each Hero's save file is kept on our server (Cloudflare), with one backup up to an hour old, so you
          can play it from any computer. While you play, the buttons you press are sent to the server's own
          copy of your game (on a machine we run), which checks your saves are genuine and writes them. Those
          inputs are not kept after your game ends. You can delete a Hero and its save at any time from your
          Heroes.
        </Section>

        <Section title="What other players see">
          Other players see your Hero's name, look, title, vocation and level, on the map and on your Hero
          card, and can open your Hero's collection. The treasure-map registry lists the maps your Hero found
          and cleared. The front page shows a few of the Heroes playing right now, with the same name, title,
          vocation and level. Chat and whispers are passed on to the players they're for and not stored.
        </Section>

        <Section title="Error reports and feedback">
          When something breaks, the page sends an error report to PostHog, with your account's id, your
          browser, the page's address and a rough location from your connection's address. Feedback you send
          with the feedback button goes there too. There's no tracking of what you click or view, no session
          recording and no ads.
        </Section>

        <Section title="Who else gets your data">
          Only the services above: Clerk for accounts, Cloudflare for the server, and PostHog for error
          reports. We don't sell your data or share it with anyone else.
        </Section>

        <Section title="Deleting your data">
          Delete your Heroes from your Heroes list. To delete your account and everything kept with it, ask us
          on{" "}
          <a href={DISCORD} className="text-gold">
            Discord
          </a>{" "}
          or in a{" "}
          <a href={`${GITHUB}/issues`} className="text-gold">
            GitHub issue
          </a>
          .
        </Section>

        <Section title="Changes">
          If this policy changes, the new version is posted here with a new date.
        </Section>
      </article>
    </div>
  );
}

function Section({ title, children }: { title: string; children: ReactNode }) {
  return (
    <section className="mt-7">
      <h2 className="mb-1.5 font-serif text-[19px] font-bold">{title}</h2>
      <p className="m-0 font-normal text-[#d9dbe2]">{children}</p>
    </section>
  );
}
