import { existsSync, lstatSync, readdirSync, readFileSync, realpathSync } from "node:fs";
import { isAbsolute, join, relative, resolve } from "node:path";
import tailwindcss from "@tailwindcss/vite";
import { defineConfig, type Plugin } from "vite";

const root = import.meta.dirname;
const asset = /\.(?:css|svg|woff2?|ttf|otf|png|jpe?g|webp|avif)$/i;

function refuse(file: string): never {
  throw new Error(`Private or unexpected client build input/output: ${file}`);
}

// Check the actual file, including workspace symlinks, before Vite turns ?raw
// and ?url imports into JS. client/src/game is part of the browser.
function checkInput(id: string) {
  const file = id.replace(/[?#].*$/, "");
  if (!isAbsolute(file)) return;
  const path = relative(resolve(root, ".."), realpathSync(file)).replaceAll("\\", "/");
  if (
    !/^(?:client|node_modules|packages\/(?:movie|rom|sound|wire)\/src)\//i.test(path) ||
    /^packages\/rom\/src\/program\./i.test(path) ||
    !(asset.test(path) || /\.(?:[cm]?[jt]sx?|html)$/i.test(path))
  )
    refuse(id);
  if (asset.test(path) && /[?&](?:raw|inline)\b/.test(id)) checkFile(file, false);
}

function checkFile(file: string, output: boolean, content?: string | Uint8Array) {
  if (!asset.test(file) && !(output && /\.(?:html|js)$/.test(file))) refuse(file);
  const bytes = content ?? readFileSync(file);
  if (!/\.(?:css|svg|html|js)$/i.test(file)) {
    // Don't trust an image or font extension on a renamed binary.
    const header = Buffer.from(bytes.slice(0, 12)).toString("latin1");
    const font = ["wOFF", "wOF2", "OTTO", "\0\x01\0\0"].includes(header.slice(0, 4));
    if (!font && !/^(?:\x89PNG|\xff\xd8\xff|RIFF....WEBP|....ftypavi[fs])/s.test(header)) refuse(file);
    return;
  }
  const text = typeof bytes === "string" ? bytes : Buffer.from(bytes).toString();
  // Explicit ?inline URLs bypass asset emission, even with assetsInlineLimit set to zero.
  const data = /data:(?!image\/|font\/|application\/(?:x-)?font)[\w.+-]+\/[\w.+-]+[;,]/i;
  if (data.test(text) || /\0|sourceMappingURL\s*=|AGFzbQ|#\s*include\s*[<"]/.test(text)) refuse(file);
}

// Public files bypass the module graph. Check before copying, and check
// everything on disk after writing (including leftovers in a reused outDir).
function checkDirectory(dir: string, output: boolean) {
  if (lstatSync(dir).isSymbolicLink()) refuse(dir);
  for (const entry of readdirSync(dir, { withFileTypes: true })) {
    const file = join(dir, entry.name);
    if (entry.isDirectory()) {
      if (/^(game|server)$/i.test(entry.name)) refuse(file);
      checkDirectory(file, output);
    } else if (entry.isFile()) checkFile(file, output);
    else refuse(file);
  }
}

function privateFiles(): Plugin {
  return {
    name: "no-private-files",
    apply: "build",
    enforce: "pre",
    configResolved(config) {
      if (config.build.sourcemap) refuse("source maps");
      if (config.publicDir && existsSync(config.publicDir)) checkDirectory(config.publicDir, false);
    },
    load(id) {
      checkInput(id);
    },
    generateBundle(_, bundle) {
      for (const item of Object.values(bundle)) {
        checkFile(item.fileName, true, item.type === "asset" ? item.source : item.code);
        if (item.type === "asset") {
          for (const name of item.originalFileNames) checkInput(resolve(root, name));
        }
      }
    },
    writeBundle(options) {
      checkDirectory(options.dir ?? refuse("missing output directory"), true);
    },
  };
}

export default defineConfig({
  clearScreen: false,
  // PostCSS resolves nested @imports outside Vite's normal load hooks.
  css: {
    postcss: {
      plugins: [
        {
          postcssPlugin: "no-private-css",
          OnceExit(_, { result }) {
            for (const message of result.messages) {
              if (message.type === "dependency") checkInput(message.file);
            }
          },
        },
      ],
    },
  },
  plugins: [privateFiles(), tailwindcss()],
  worker: { format: "es", plugins: () => [privateFiles()] },
  build: { target: "es2023", assetsInlineLimit: 0 },
  server: { proxy: { "/game": { target: "ws://localhost:8080", ws: true } } },
});
