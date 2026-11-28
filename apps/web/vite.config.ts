import react from "@vitejs/plugin-react";
import { defineConfig } from "vite";

// In dev, /api goes to `wrangler dev` (apps/server) on its default port.
export default defineConfig({
  plugins: [react()],
  server: { proxy: { "/api": { target: "http://localhost:8787", ws: true } } },
});
