import { createReadStream, existsSync, readFileSync, statSync } from "node:fs";
import { join, normalize } from "node:path";
import react from "@vitejs/plugin-react";
import { type Connect, defineConfig, type Plugin } from "vite";

// The toolchain bundle (scripts/build-toolchain-bundle.sh). The site is built
// for one version of it; production serves it from R2 (apps/server).
const TOOLCHAIN = join(import.meta.dirname, "../../build/toolchain");
const VERSION_FILE = join(TOOLCHAIN, "version");
const VERSION = existsSync(VERSION_FILE) ? readFileSync(VERSION_FILE, "utf8").trim() : "";
const TYPES: Record<string, string> = {
  ".wasm": "application/wasm",
  ".mjs": "text/javascript",
  ".js": "text/javascript",
  ".json": "application/json",
  ".zip": "application/zip",
};

/** Serves the local toolchain bundle at /toolchain/ in `vite` and `vite preview`, like the Worker does. */
function localToolchain(): Plugin {
  const serve: Connect.NextHandleFunction = (req, res, next) => {
    const name = normalize(decodeURIComponent((req.url ?? "").split("?")[0] ?? "")).replace(/^\/+/, "");
    const file = join(TOOLCHAIN, name);
    if (!file.startsWith(`${TOOLCHAIN}/`) || !existsSync(file) || !statSync(file).isFile()) return next();
    res.setHeader("Content-Type", TYPES[name.slice(name.lastIndexOf("."))] ?? "application/octet-stream");
    res.setHeader("Cache-Control", "public, max-age=31536000, immutable");
    createReadStream(file).pipe(res);
  };
  return {
    name: "local-toolchain",
    config(_, { command }) {
      if (command === "build" && !VERSION)
        throw new Error("No toolchain bundle: run scripts/build-toolchain-bundle.sh");
    },
    configureServer: (server) => void server.middlewares.use("/toolchain/", serve),
    configurePreviewServer: (server) => void server.middlewares.use("/toolchain/", serve),
  };
}

/**
 * Cross-origin isolation: SharedArrayBuffer needs it, and a Visit runs one
 * Worker per console over shared memory. `require-corp`, the one Safari
 * supports (it ignores `credentialless`); everything the site loads is its
 * own. With accounts on, check Clerk's cross-origin script and images still
 * load (they need CORP or CORS). Production sends the same from public/_headers.
 */
const ISOLATION = {
  "Cross-Origin-Opener-Policy": "same-origin",
  "Cross-Origin-Embedder-Policy": "require-corp",
};

// In dev, /api goes to `wrangler dev` (apps/server), on its default port unless DQIX_API says otherwise.
const api = { "/api": { target: process.env.DQIX_API ?? "http://localhost:8787", ws: true } };
export default defineConfig({
  plugins: [localToolchain(), react()],
  define: { "import.meta.env.VITE_TOOLCHAIN_VERSION": JSON.stringify(VERSION) },
  worker: { format: "es" },
  server: { headers: ISOLATION, proxy: api },
  preview: { headers: ISOLATION, proxy: api },
});
