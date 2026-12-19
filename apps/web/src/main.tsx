import { ClerkProvider } from "@clerk/react";
import { createRoot } from "react-dom/client";
import { App, startLoading } from "./App";
import { keepConsole } from "./dev";
import { startReports } from "./report";
import { Privacy } from "./ui/Privacy";
import { LOOK, WORDS } from "./ui/SignInWindow";
import { spinFavicon } from "./ui/sword";
import "./styles.css";

if (import.meta.env.DEV) keepConsole();
startReports();
spinFavicon();

// Without a Clerk key (local dev, or a self-hosted server with no accounts) there's no sign-in.
const clerkKey = import.meta.env.VITE_CLERK_PUBLISHABLE_KEY;
const root = document.getElementById("root");
if (!root) throw new Error("no #root");
const privacy = location.pathname.replace(/\/$/, "") === "/privacy";
// The game's files, read while Clerk loads
if (!privacy) startLoading();

// No StrictMode: it mounts components twice in dev, and the game engine can
// only be started once per page.
createRoot(root).render(
  // The privacy policy is a page of its own: no Clerk, no game.
  privacy ? (
    <Privacy />
  ) : clerkKey ? (
    <ClerkProvider publishableKey={clerkKey} appearance={LOOK} localization={WORDS}>
      <App accounts />
    </ClerkProvider>
  ) : (
    <App accounts={false} />
  ),
);
