import type { ReactNode } from "react";
import { PAGE } from "./kit";
import { DISCORD } from "./RomPicker";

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
          sign in again on any computer. Clerk sets cookies to keep you signed in. We use your account to know
          which Heroes are yours.
        </Section>

        <Section title="Your Heroes">
          Each Hero's save is kept on our server (Cloudflare), with the save before it as a backup, replaced
          at most once an hour while you play. While you play, what your game takes in (your buttons and
          touches, its clock and time zone, the other Heroes around you) is sent to our own copy of your game,
          on a server we rent, which checks your saves are genuine and writes them. That is not kept after
          your game ends, except a note of which Hero and when if a save fails the check.
        </Section>

        <Section title="Visits">
          On a Visit, every player's game runs the whole Visit, so each one gets every player's save from the
          start of the Visit and the buttons everyone presses during it.
        </Section>

        <Section title="What other players see">
          Other players see your Hero's name, look, title, vocation and level, and where it stands on the map,
          and can open your Hero's card and collection. At the Quester's Rest, your Hero's guest card (its
          records and message, and maybe a cleared treasure map) is passed to the players there, who keep it
          in their game, as in the original. The treasure-map registry lists the maps your Hero found and
          cleared. The front page shows anyone, signed in or not, a few of the Heroes playing right now, with
          their name, title, vocation and level. Chat and whispers are passed on to the players they're for
          and not stored.
        </Section>

        <Section title="Error reports and feedback">
          When something breaks, the page sends an error report to PostHog: the error, the game's version,
          your browser, the page's address and your IP address (for a rough location). Once you sign in, your
          browser's reports are linked to your account's id. Feedback you send with the feedback button goes
          there too. PostHog keeps an id in your browser's storage, cleared when you sign out. There's no
          tracking of what you click or view, no session recording and no ads.
        </Section>

        <Section title="In your browser">
          Besides your ROM and the game built from it: Clerk's sign-in cookies, PostHog's id, and your display
          setting (Enhanced or Classic).
        </Section>

        <Section title="Who else gets your data">
          Only the services above: Clerk for accounts, Cloudflare for our server, the provider of the server
          we rent for our copy of the game, and PostHog for error reports. We don't sell your data or share it
          with anyone else.
        </Section>

        <Section title="Deleting your data">
          Delete a Hero from your Heroes list: its save goes, though our server can still restore it for up to
          30 days, and the maps it found or cleared keep its name in the registry. To delete your account,
          delete your Heroes, then message us on{" "}
          <a href={DISCORD} className="text-gold">
            Discord
          </a>
          : we delete your sign-in and your error reports.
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
