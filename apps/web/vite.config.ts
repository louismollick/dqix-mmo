import { createHash } from "node:crypto";
import { appendFileSync, createReadStream, existsSync, readdirSync, readFileSync, statSync } from "node:fs";
import { join, normalize } from "node:path";
import { pipeline } from "node:stream";
import { createBrotliDecompress } from "node:zlib";
import tailwindcss from "@tailwindcss/vite";
import react from "@vitejs/plugin-react";
import { unzipSync, zipSync } from "fflate";
import { type Connect, defineConfig, loadEnv, type Plugin } from "vite";
import { ENGINE_SOURCES, engineVersion, watchedChange } from "../shadow/src/engine-version";
import { clerkHost } from "./src/clerk-host";
import { objectsRecipe } from "./src/game/objects-recipe";

// The toolchain bundle (scripts/build-toolchain-bundle.sh). The site is built
// for one version of it; production serves it from R2 (apps/server).
const TOOLCHAIN = join(import.meta.dirname, "../../build/toolchain");
const VERSION_FILE = join(TOOLCHAIN, "version");
const VERSION = existsSync(VERSION_FILE) ? readFileSync(VERSION_FILE, "utf8").trim() : "";
// The engine source as it is now: what the page tells the shadow it runs, and what a
// toolchain bundle or prebuilt engine must have been built from (their engine-version).
const ENGINE = join(import.meta.dirname, "../../engine");
const ENGINE_VERSION = engineVersion(ENGINE);
const read = (file: string) => (existsSync(file) ? readFileSync(file, "utf8").trim() : "");
/** Why `dir`'s engine isn't the source's (its engine-version file), or null. */
const stale = (dir: string, rebuild: string) =>
  read(join(dir, "engine-version")) === ENGINE_VERSION
    ? null
    : `${dir} is from older engine source than engine/ (or from before engine-version files): run ${rebuild}`;
// The page's code that builds the game from the bundle (game/build.ts): part of the key of
// the game it builds, so changing how it compiles or links never reuses a game an older one made.
const BUILD_CODE = ["build.ts", "objects-recipe.ts", "recomp-worker.ts", "tool-worker.ts"].map((f) =>
  join(import.meta.dirname, "src/game", f),
);
const sha = (...parts: string[]) => {
  const h = createHash("sha256");
  for (const p of parts) h.update(p).update("\0");
  return h.digest("hex").slice(0, 16);
};
const BUILD_CODE_VERSION = sha(...BUILD_CODE.map((f) => readFileSync(f, "utf8")));
// What the game's objects are made with: the bundle's files (objects-version.ts), the
// commands the page runs them with (objects-recipe.ts) and the workers that run them. A
// browser that kept objects under this key links them again instead of building the game,
// so an edit to the rest of the build code (build.ts: the progress bar, the order of the
// compiles) only relinks ("" for a bundle from before objects-version: always a full build).
const OBJECTS_VERSION = VERSION ? read(join(TOOLCHAIN, VERSION, "objects-version")) : "";
const WORKERS = ["recomp-worker.ts", "tool-worker.ts"].map((f) =>
  readFileSync(join(import.meta.dirname, "src/game", f), "utf8"),
);
const OBJECTS_KEY =
  OBJECTS_VERSION && sha(OBJECTS_VERSION, bundleRecipe(join(TOOLCHAIN, VERSION)), ...WORKERS);

/** objectsRecipe for the bundle in `dir`: its sdk.zip's cc1.txt and recomp/args.json. */
function bundleRecipe(dir: string): string {
  const want = ["cc1.txt", "recomp/args.json"];
  const sdk = unzipSync(readFileSync(join(dir, "sdk.zip")), { filter: (f) => want.includes(f.name) });
  const [cc1, args] = want.map((f) => {
    const b = sdk[f];
    if (!b) throw new Error(`${dir}/sdk.zip has no ${f}: run scripts/build-toolchain-bundle.sh`);
    return b;
  });
  return objectsRecipe(cc1 as Uint8Array, JSON.parse(new TextDecoder().decode(args)));
}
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
    const old =
      name.startsWith(`${VERSION}/`) && stale(join(TOOLCHAIN, VERSION), "scripts/build-toolchain-bundle.sh");
    if (old) {
      res.statusCode = 409;
      return res.end(old);
    }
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
          const old = stale(join(engine, "web"), "scripts/build-engine-web.sh rom.nds");
          if (old) {
            res.statusCode = 409;
            return res.end(old);
          }
          res.setHeader("Content-Type", TYPES[name.slice(name.lastIndexOf("."))] ?? "");
          createReadStream(join(engine, "web", name)).pipe(res);
        } else next();
      }),
  };
}

/**
 * Dev: a new toolchain bundle, a change to the engine's source or to the code
 * that builds the game (BUILD_CODE) restarts the server, so the page gets the
 * versions (all read once, above) as they are now, never a cached older engine.
 */
function restartOnEngine(): Plugin {
  const watched = [VERSION_FILE, ...BUILD_CODE, ...ENGINE_SOURCES.map((p) => join(ENGINE, p))];
  return {
    name: "restart-on-engine",
    apply: "serve",
    configureServer(server) {
      server.watcher.add(watched);
      let soon: ReturnType<typeof setTimeout> | undefined;
      const changed = (file: string) => {
        if (!watchedChange(watched, file)) return; // (not Python's caches: not source)
        clearTimeout(soon);
        soon = setTimeout(() => void server.restart(), 500);
      };
      for (const e of ["add", "change", "unlink"] as const) server.watcher.on(e, changed);
    },
  };
}

/**
 * Build: the browser keeps each file Vite emits under assets/ for a year
 * without asking again (its name is a hash of its content, so it never
 * changes). One rule per file in the build's _headers (Workers static assets
 * apply it), not one for /assets/*: a path that isn't a file gets the site's
 * index.html (not_found_handling in apps/server/wrangler.jsonc), and a browser
 * that kept that would never load the real file, if a deploy brings it back.
 */
function cacheHashedAssets(): Plugin {
  return {
    name: "cache-hashed-assets",
    apply: "build",
    writeBundle({ dir = "dist" }, bundle) {
      const files = Object.keys(bundle).filter((f) => f.startsWith("assets/"));
      // (Cloudflare reads at most 100 rules; public/_headers has one)
      if (files.length > 99)
        throw new Error(
          `${files.length} files in assets/, more than _headers can list: emit fewer (fonts' subsets?) or give them one rule per kind`,
        );
      const rules = files.map((f) => `/${f}\n  Cache-Control: public, max-age=31536000, immutable\n`);
      appendFileSync(join(dir, "_headers"), `\n${rules.join("")}`);
    },
  };
}

/**
 * Opens the connections to Clerk's Frontend API (from the publishable key) as
 * the HTML arrives, not once our script has run and asked Clerk for its
 * scripts. Two, because the browser won't share one between them: clerk-js
 * loads its scripts with crossorigin="anonymous" (no credentials) and calls
 * its API with credentials: "include". No key: no links.
 */
function preconnectClerk(key: string | undefined): Plugin {
  const host = clerkHost(key);
  return {
    name: "preconnect-clerk",
    transformIndexHtml: () =>
      host
        ? [
            {
              tag: "link",
              attrs: { rel: "preconnect", href: `https://${host}`, crossorigin: true },
              injectTo: "head-prepend",
            },
            { tag: "link", attrs: { rel: "preconnect", href: `https://${host}` }, injectTo: "head-prepend" },
          ]
        : [],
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
export default defineConfig(({ command, mode }) => ({
  plugins: [
    localToolchain(),
    devEngine(),
    restartOnEngine(),
    cacheHashedAssets(),
    // (the key the page gets: from the environment or a .env file, like Vite reads it for src/)
    preconnectClerk(loadEnv(mode, import.meta.dirname, "VITE_").VITE_CLERK_PUBLISHABLE_KEY),
    react(),
    tailwindcss(),
  ],
  define: {
    "import.meta.env.VITE_TOOLCHAIN_VERSION": JSON.stringify(VERSION),
    "import.meta.env.VITE_BUILD_CODE_VERSION": JSON.stringify(BUILD_CODE_VERSION),
    "import.meta.env.VITE_OBJECTS_KEY": JSON.stringify(OBJECTS_KEY),
    // the engine this build's game runs, for the server's shadow (apps/shadow/src/engine-version.ts)
    "import.meta.env.VITE_ENGINE_VERSION": JSON.stringify(ENGINE_VERSION),
    // dev: why the bundle isn't the engine's source (else ""): the page refuses to load a game the
    // browser kept from it too (game/build.ts), not only what it asks the server for
    "import.meta.env.VITE_ENGINE_STALE": JSON.stringify(
      (command === "serve" &&
        VERSION &&
        stale(join(TOOLCHAIN, VERSION), "scripts/build-toolchain-bundle.sh")) ||
        "",
    ),
  },
  worker: { format: "es" },
  // e2e/run.ts gives each run its own (Vite lets one dev server use a cache dir), else node_modules/.vite
  ...(process.env.DQIX_VITE_CACHE && { cacheDir: process.env.DQIX_VITE_CACHE }),
  server: { headers: ISOLATION, proxy: api },
  preview: { headers: ISOLATION, proxy: api },
}));
