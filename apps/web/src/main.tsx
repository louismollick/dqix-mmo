import { ClerkProvider } from "@clerk/clerk-react";
import { createRoot } from "react-dom/client";
import { App } from "./App";
import { startReports } from "./report";
import "./styles.css";

startReports();

// Without a Clerk key (local dev, or a self-hosted server with no accounts) there's no sign-in.
const clerkKey = import.meta.env.VITE_CLERK_PUBLISHABLE_KEY;
const root = document.getElementById("root");
if (!root) throw new Error("no #root");

// No StrictMode: it mounts components twice in dev, and the game engine can
// only be started once per page.
createRoot(root).render(
  clerkKey ? (
    <ClerkProvider publishableKey={clerkKey}>
      <App accounts />
    </ClerkProvider>
  ) : (
    <App accounts={false} />
  ),
);
