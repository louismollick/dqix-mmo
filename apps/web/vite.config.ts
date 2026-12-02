import { createReadStream, existsSync, readdirSync, readFileSync, statSync } from "node:fs";
import { join, normalize } from "node:path";
import { pipeline } from "node:stream";
import { createBrotliDecompress } from "node:zlib";
import tailwindcss from "@tailwindcss/vite";
import react from "@vitejs/plugin-react";
import { zipSync } from "fflate";
import { type Connect, defineConfig, type Plugin } from "vite";
import { engineVersion } from "../shadow/src/engine-version";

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
    if (!file.startsWith(`${TOOLCHAIN}/`)) return next();
    // brotli'd in the bundle (<file>.br): sent as it is, like the Worker does, to a
    // browser that takes brotli here (Chrome only does over HTTPS), unpacked otherwise
    const br = existsSync(`${file}.br`);
    const path = br ? `${file}.br` : file;
    if (!existsSync(path) || !statSync(path).isFile()) return next();
    const sendBr = br && /\bbr\b/.test(String(req.headers["accept-encoding"] ?? ""));
    if (sendBr) res.setHeader("Content-Encoding", "br");
    res.setHeader("Content-Type", TYPES[name.slice(name.lastIndexOf("."))] ?? "application/octet-stream");
    res.setHeader("Cache-Control", "public, max-age=31536000, immutable");
    const fail = (e: unknown) => e && res.destroy();
    if (br && !sendBr) pipeline(createReadStream(path), createBrotliDecompress(), res, fail);
    else pipeline(createReadStream(path), res, fail);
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
 * Dev only (`vite`, never `vite build` or `vite preview`): the engine
 * scripts/build-engine-web.sh built from your ROM (engine/build/web/, and
 * the code it took out of the ROM, engine/build/extract/) at /@dev-engine/,
 * so e2e scripts can skip the in-tab build with ?prebuilt (game/build.ts).
 * It is the same engine the tab builds: same flags, same frame checksums.
 * Also /@dev-engine/blank, an empty page for e2e scripts (e2e/player.ts).
 */
function devEngine(): Plugin {
  const engine = join(import.meta.dirname, "../../engine/build");
  const files = (dir: string, rel = ""): [string, Uint8Array][] =>
    readdirSync(join(dir, rel), { withFileTypes: true }).flatMap((e) =>
      e.isDirectory()
        ? files(dir, `${rel}${e.name}/`)
        : [[`${rel}${e.name}`, readFileSync(join(dir, rel, e.name))] as [string, Uint8Array]],
    );
  return {
    name: "dev-engine",
    apply: "serve",
    configureServer: (server) =>
      void server.middlewares.use("/@dev-engine/", (req, res, next) => {
        const name = (req.url ?? "").split("?")[0]?.replace(/^\/+/, "");
        if (name === "blank") {
          // a page of this origin that isn't the app: e2e scripts set up its storage here (e2e/player.ts)
          res.setHeader("Content-Type", "text/html");
          res.end("<!doctype html><title>e2e</title>");
        } else if (name === "extract.zip" && existsSync(join(engine, "extract"))) {
          res.setHeader("Content-Type", "application/zip");
          res.end(zipSync(Object.fromEntries(files(join(engine, "extract"))), { level: 0 }));
        } else if ((name === "dqix.js" || name === "dqix.wasm") && existsSync(join(engine, "web", name))) {
          res.setHeader("Content-Type", TYPES[name.slice(name.lastIndexOf("."))] ?? "");
          createReadStream(join(engine, "web", name)).pipe(res);
        } else next();
      }),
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
  plugins: [localToolchain(), devEngine(), react(), tailwindcss()],
  define: {
    "import.meta.env.VITE_TOOLCHAIN_VERSION": JSON.stringify(VERSION),
    // the engine this build's game runs, for the server's shadow (apps/shadow/src/engine-version.ts)
    "import.meta.env.VITE_ENGINE_VERSION": JSON.stringify(
      engineVersion(join(import.meta.dirname, "../../engine")),
    ),
  },
  worker: { format: "es" },
  server: { headers: ISOLATION, proxy: api },
  preview: { headers: ISOLATION, proxy: api },
});
