/**
 * `DQIX_PICTURES=<folder of picture files> DQIX_ROM=<the game> bun run pictures`: a page that draws them. Nothing
 * here is deployed.
 */
import { createReadStream, existsSync } from "node:fs";
import { join, normalize } from "node:path";
import { defineConfig } from "vite";

export default defineConfig({
  root: import.meta.dirname,
  clearScreen: false,
  server: { fs: { allow: ["../.."] } },
  plugins: [
    {
      name: "pictures",
      configureServer(server) {
        server.middlewares.use("/pictures", (request, response) => {
          const path = join(process.env.DQIX_PICTURES ?? ".", normalize(decodeURI(request.url ?? "/")));
          if (!existsSync(path)) response.writeHead(404).end();
          else createReadStream(path).pipe(response);
        });
        // the player's own ROM, of which the page reads the parts it needs
        server.middlewares.use("/rom", (request, response) => {
          const [, start, end] = /bytes=(\d+)-(\d+)/.exec(request.headers.range ?? "") ?? [];
          if (!process.env.DQIX_ROM || !start || !end) return void response.writeHead(404).end();
          response.writeHead(206);
          createReadStream(process.env.DQIX_ROM, { start: +start, end: +end }).pipe(response);
        });
      },
    },
  ],
});
