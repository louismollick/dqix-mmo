import tailwindcss from "@tailwindcss/vite";
import { defineConfig } from "vite";

export default defineConfig({
  plugins: [tailwindcss()],
  clearScreen: false,
  worker: { format: "es" },
  build: { target: "es2023" },
  server: { proxy: { "/game": { target: "ws://localhost:8080", ws: true } } },
});
