import { type ClerkProvider, SignIn } from "@clerk/react";
import type { ComponentProps } from "react";
import { NAME_TAB, TitleWindow } from "./kit";

type Provider = ComponentProps<typeof ClerkProvider>;

/** Where to come back to after signing in: this page as it is, without Clerk's own #/route. */
export const here = () => location.origin + location.pathname + location.search;

/**
 * Every Clerk window (this one, and the landing page's Sign in, App.tsx) dressed
 * as one of the game's: its title is the window's name tab, its buttons and
 * fields are ours. Set once on ClerkProvider (main.tsx). Clerk's styles are in
 * a layer under Tailwind's utilities (styles.css), so these classes win.
 */
export const LOOK = {
  cssLayerName: "clerk",
  variables: {
    colorBackground: "#0d0f1c",
    colorForeground: "#fff",
    colorMutedForeground: "#9da1ab",
    colorPrimary: "#f2c13a",
    colorPrimaryForeground: "#1a1205",
    colorDanger: "#ff5a4e",
    colorInput: "#060a1c",
    colorInputForeground: "#fff",
    colorNeutral: "#e2e2e6",
    fontFamily: '"Nunito Variable", ui-sans-serif, system-ui, sans-serif',
    borderRadius: "6px",
  },
  elements: {
    cardBox: "win relative mt-[19px] w-[360px] max-w-[calc(100vw-32px)] overflow-visible bg-fill-solid!",
    // (static: the name tab sits on the cardBox's edge, not the card's)
    card: "static gap-5 rounded-none border-0 bg-transparent px-5 pt-6 pb-3 shadow-none",
    headerTitle: `${NAME_TAB} m-0 text-white`,
    headerSubtitle: "text-grey",
    socialButtonsBlockButton:
      "h-9 border-[1.5px] border-solid border-[#4a4c58] bg-transparent text-white shadow-none hover:border-gold hover:bg-transparent hover:text-gold focus-visible:outline-2 focus-visible:outline-offset-2 focus-visible:outline-white",
    socialButtonsBlockButtonText: "font-extrabold text-current",
    dividerLine: "h-[1.5px] bg-[#2a2c38]",
    dividerText: "text-[12.5px] text-grey",
    formFieldLabel: "font-extrabold text-white",
    formFieldInput:
      "h-[38px] rounded-md border-[1.5px] border-solid border-[#4a4c58] bg-night pl-[11px] font-semibold text-white shadow-none placeholder:text-[#6f7380] focus:border-gold focus:shadow-[0_0_0_2px_rgb(242_193_58/.25)] aria-invalid:border-ko",
    formFieldErrorText: "text-ko",
    formButtonPrimary:
      "h-[38px] bg-gold font-black text-[#1a1205] shadow-[inset_0_-3px_0_var(--color-gold-deep),0_0_0_1.5px_#3b2412] after:hidden hover:bg-[#f6cd57] focus-visible:outline-2 focus-visible:outline-offset-2 focus-visible:outline-white",
    buttonArrowIcon: "hidden",
    footer: "mt-0 border-0 bg-transparent bg-none pt-0 [&>*]:border-0",
    footerActionText: "text-grey",
    footerActionLink: "font-extrabold text-gold hover:text-gold",
    modalCloseButton: "text-grey hover:bg-transparent hover:text-gold",
  },
} satisfies Provider["appearance"];

/** Clerk's wording: the window's name tab says what it is, with no welcome line under it. */
export const WORDS = {
  signIn: { start: { title: "Sign in", titleCombined: "Sign in", subtitle: "", subtitleCombined: "" } },
  signUp: {
    start: { title: "New account", titleCombined: "New account", subtitle: "", subtitleCombined: "" },
  },
} satisfies Provider["localization"];

/**
 * Clerk's sign-in (and sign-up: `withSignUp`) over the title screen. Which ways
 * to sign in it offers (Discord, Google, an emailed code) is set in the Clerk
 * dashboard. Redirects, never popups: cross-origin isolation (COOP) cuts a
 * popup off from this page. Hash routing: the site has no router, and ?hero=
 * and the like stay in the URL. Either way Clerk then loads this page again,
 * which the game needs (GameView.tsx).
 */
export function SignInWindow() {
  return (
    <TitleWindow turned={false}>
      <SignIn
        routing="hash"
        withSignUp
        oauthFlow="redirect"
        forceRedirectUrl={here()}
        signUpForceRedirectUrl={here()}
      />
    </TitleWindow>
  );
}
