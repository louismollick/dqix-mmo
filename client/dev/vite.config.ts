/** `DQIX_PICTURES=<folder of picture files> bun run dev`: a page that draws them. Nothing here is deployed. */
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
      },
    },
  ],
});
