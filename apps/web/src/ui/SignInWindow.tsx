import { SignIn } from "@clerk/react";
import type { ComponentProps } from "react";
import { TitleWindow } from "./kit";

type Appearance = NonNullable<ComponentProps<typeof SignIn>["appearance"]>;

/** Where to come back to after signing in: this page as it is, without Clerk's own #/route. */
export const here = () => location.origin + location.pathname + location.search;

/** Clerk's windows (this one, and the landing page's Sign in, App.tsx) dressed as the game's. */
export const LOOK = {
  variables: {
    colorBackground: "#0d0f1c",
    colorForeground: "#fff",
    colorMutedForeground: "#9da1ab",
    colorPrimary: "#f2c13a",
    colorPrimaryForeground: "#000",
    colorInput: "#060a1c",
    colorInputForeground: "#fff",
    colorNeutral: "#e2e2e6",
    fontFamily: '"Nunito Variable", ui-sans-serif, system-ui, sans-serif',
    borderRadius: "9px",
  },
  elements: {
    cardBox: "win",
    headerTitle: "font-serif",
  },
} satisfies Appearance;

/**
 * Clerk's sign-in (and sign-up: `withSignUp`), dressed as one of the game's
 * windows. Which ways to sign in it offers (Discord, Google, an emailed code)
 * is set in the Clerk dashboard. Redirects, never popups: cross-origin
 * isolation (COOP) cuts a popup off from this page. Hash routing: the site
 * has no router, and ?hero= and the like stay in the URL. Either way Clerk
 * then loads this page again, which the game needs (GameView.tsx).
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
        appearance={LOOK}
      />
    </TitleWindow>
  );
}
