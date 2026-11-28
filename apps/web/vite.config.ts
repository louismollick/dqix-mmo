import { createReadStream, existsSync } from "node:fs";
import { join, normalize } from "node:path";
import react from "@vitejs/plugin-react";
import { defineConfig, type Plugin } from "vite";

const GAME_BUILD = join(import.meta.dirname, "game-build");
const TYPES: Record<string, string> = {
  ".js": "text/javascript",
  ".wasm": "application/wasm",
  ".zip": "application/zip",
};

/**
 * Dev server only: serves your local game build (scripts/build-engine-web.sh)
 * at /game/. It lives outside public/ on purpose, so `vite build` never puts
 * the game's code into a deploy.
 */
function devGameBuild(): Plugin {
  return {
    name: "dev-game-build",
    apply: "serve",
    configureServer(server) {
      server.middlewares.use("/game/", (req, res, next) => {
        const name = normalize(decodeURIComponent((req.url ?? "").split("?")[0] ?? "")).replace(/^\/+/, "");
        const file = join(GAME_BUILD, name);
        if (!file.startsWith(GAME_BUILD) || !existsSync(file)) return next();
        res.setHeader("Content-Type", TYPES[name.slice(name.lastIndexOf("."))] ?? "application/octet-stream");
        createReadStream(file).pipe(res);
      });
    },
  };
}

// In dev, /api goes to `wrangler dev` (apps/server) on its default port.
export default defineConfig({
  plugins: [devGameBuild(), react()],
  server: { proxy: { "/api": { target: "http://localhost:8787", ws: true } } },
});
