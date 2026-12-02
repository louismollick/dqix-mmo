import { SignIn } from "@clerk/clerk-react";

/**
 * Clerk's sign-in (and sign-up: `withSignUp`), dressed as one of the game's
 * windows. Which ways to sign in it offers (Discord, Google, an emailed code)
 * is set in the Clerk dashboard. Redirects, never popups: cross-origin
 * isolation (COOP) cuts a popup off from this page. Hash routing: the site
 * has no router, and ?hero= and the like stay in the URL. Either way Clerk
 * then loads this page again, which the game needs (TitleScreen.tsx).
 */
export function SignInWindow() {
  return (
    <SignIn
      routing="hash"
      withSignUp
      oauthFlow="redirect"
      forceRedirectUrl={location.href}
      signUpForceRedirectUrl={location.href}
      appearance={{
        variables: {
          colorBackground: "#0d0f1c",
          colorText: "#fff",
          colorTextSecondary: "#9da1ab",
          colorPrimary: "#f2c13a",
          colorInputBackground: "#060a1c",
          colorInputText: "#fff",
          colorNeutral: "#e2e2e6",
          fontFamily: '"Nunito Variable", ui-sans-serif, system-ui, sans-serif',
          borderRadius: "9px",
        },
        elements: {
          cardBox: "win",
          headerTitle: "font-serif",
          formButtonPrimary: "text-black",
        },
      }}
    />
  );
}
