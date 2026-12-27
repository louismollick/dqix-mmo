import { ClerkProvider, SignIn, SignInButton, useSession } from "@clerk/react";
import { type ComponentProps, useEffect, useEffectEvent, useState } from "react";
import { NAME_TAB, TitleWindow } from "./kit";

type Provider = ComponentProps<typeof ClerkProvider>;

/** Where to come back to after signing in: this page as it is, without Clerk's own #/route. */
const here = () => location.origin + location.pathname + location.search;

// Use the same game window for the homepage modal and the title screen.
const LOOK = {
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
    modalBackdrop: "turns",
    formFieldRow: "typing",
    cardBox: "win relative mt-[19px] w-[360px] max-w-[calc(100vw-32px)] overflow-visible bg-fill-solid!",
    // (static: the name tab sits on the cardBox's edge, not the card's)
    card: "static gap-5 rounded-none border-0 bg-transparent px-5 pt-6 pb-3 shadow-none",
    headerTitle: `${NAME_TAB} m-0 text-white`,
    socialButtonsBlockButton:
      "h-9 border-[1.5px] border-solid border-[#4a4c58] bg-transparent text-white shadow-none hover:border-gold hover:bg-transparent hover:text-gold focus-visible:outline-2 focus-visible:outline-offset-2 focus-visible:outline-white",
    socialButtonsBlockButtonText: "font-extrabold text-current",
    dividerLine: "h-[1.5px] bg-[#2a2c38]",
    dividerText: "text-[12.5px] text-grey",
    formFieldLabel: "font-extrabold text-white",
    formFieldInput:
      "h-[38px] rounded-md border-[1.5px] border-solid border-[#4a4c58] bg-night pl-[11px] font-semibold text-white shadow-none placeholder:text-[#6f7380] focus:border-gold focus:shadow-[0_0_0_2px_rgb(242_193_58/.25)] aria-invalid:border-ko",
    formButtonPrimary:
      "h-[38px] bg-gold font-black shadow-[inset_0_-3px_0_var(--color-gold-deep),0_0_0_1.5px_#3b2412] after:hidden hover:bg-[#f6cd57] focus-visible:outline-2 focus-visible:outline-offset-2 focus-visible:outline-white",
    buttonArrowIcon: "hidden",
    footer: "mt-0 border-0 bg-transparent bg-none pt-0 [&>*]:border-0",
    footerActionText: "text-grey",
    footerActionLink: "font-extrabold text-gold hover:text-gold",
    modalCloseButton: "text-grey hover:bg-transparent hover:text-gold",
  },
} satisfies Provider["appearance"];

/** Clerk's wording: the window's name tab says what it is, with no welcome line under it. */
const WORDS = {
  signIn: { start: { title: "Sign in", titleCombined: "Sign in", subtitle: "", subtitleCombined: "" } },
  signUp: {
    start: { title: "New account", titleCombined: "New account", subtitle: "", subtitleCombined: "" },
  },
} satisfies Provider["localization"];

type Props = { landing: boolean; done: () => void };

export function SignInWindow({ publishableKey, ...props }: Props & { publishableKey: string }) {
  return (
    <ClerkProvider publishableKey={publishableKey} appearance={LOOK} localization={WORDS}>
      <Login {...props} />
    </ClerkProvider>
  );
}

function Login({ landing, done }: Props) {
  const { isLoaded, session } = useSession();
  const [failed, setFailed] = useState(false);
  const finish = useEffectEvent(done);

  // The game uses its own HttpOnly cookie. Exchange the Clerk session once,
  // including when a social sign-in returns to this page.
  useEffect(() => {
    if (!session || failed) return;
    const controller = new AbortController();
    const timeout = setTimeout(() => controller.abort(), 15000);
    let active = true;
    async function signIn() {
      const token = await session?.getToken({ skipCache: true });
      if (!token) throw new Error("Missing Clerk session");
      const response = await fetch("/api/callback", {
        method: "POST",
        headers: { Authorization: `Bearer ${token}` },
        signal: controller.signal,
      });
      if (!response.ok) throw new Error("Sign-in failed");
      if (active) finish();
    }
    void signIn()
      .catch(() => {
        if (active) setFailed(true);
      })
      .finally(() => clearTimeout(timeout));
    return () => {
      active = false;
      clearTimeout(timeout);
      controller.abort();
    };
  }, [session, failed]);

  if (!isLoaded && landing)
    return (
      <button type="button" disabled>
        Sign in
      </button>
    );
  if (!isLoaded || session) {
    const status = failed ? (
      <button type="button" onClick={() => setFailed(false)}>
        Retry sign in
      </button>
    ) : (
      <span role="status">{isLoaded ? "Signing in…" : "Loading sign-in…"}</span>
    );
    return landing ? (
      status
    ) : (
      <TitleWindow>
        <div className="win p-5">{status}</div>
      </TitleWindow>
    );
  }
  if (landing)
    return (
      <SignInButton
        mode="modal"
        oauthFlow="redirect"
        forceRedirectUrl={here()}
        signUpForceRedirectUrl={here()}
      >
        <button type="button">Sign in</button>
      </SignInButton>
    );
  return (
    <TitleWindow>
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
