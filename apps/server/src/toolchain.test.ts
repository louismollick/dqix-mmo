import { expect, test } from "vitest";
import { serveToolchain, TOOLCHAIN_ROUTE } from "./toolchain";

/** An R2 bucket holding the given objects (only what serveToolchain uses). */
function bucket(objects: Record<string, string>, encoding?: string): R2Bucket {
  const fake = {
    async get(key: string) {
      const body = objects[key];
      return body === undefined
        ? null
        : {
            body: new Response(body).body,
            httpEtag: `"${key}"`,
            httpMetadata: { contentEncoding: encoding },
          };
    },
  };
  return fake as unknown as R2Bucket;
}

const key = (path: string) => path.match(TOOLCHAIN_ROUTE)?.[1] ?? null;

test("routes only versioned paths", () => {
  expect(key("/toolchain/0123456789abcdef/clang.wasm")).toBe("0123456789abcdef/clang.wasm");
  expect(key("/toolchain/0123456789abcdef/pyodide/pyodide.mjs")).toBe("0123456789abcdef/pyodide/pyodide.mjs");
  expect(key("/toolchain/latest/clang.wasm")).toBeNull();
  expect(key("/toolchain/0123456789abcdef/")).toBeNull();
});

test("serves objects with their type, cached forever", async () => {
  const res = await serveToolchain("v/clang.wasm", bucket({ "v/clang.wasm": "wasm" }));
  expect(res.status).toBe(200);
  expect(res.headers.get("Content-Type")).toBe("application/wasm");
  expect(res.headers.get("Cache-Control")).toContain("immutable");
  expect(await res.text()).toBe("wasm");
});

test("sends brotli'd objects as they are stored, with their encoding", async () => {
  const res = await serveToolchain("v/clang.wasm", bucket({ "v/clang.wasm": "br bytes" }, "br"));
  expect(res.headers.get("Content-Encoding")).toBe("br");
  expect(res.headers.get("Content-Type")).toBe("application/wasm");
});

test("404s missing objects and dot-dot paths", async () => {
  const b = bucket({ "v/a.js": "x" });
  expect((await serveToolchain("v/b.js", b)).status).toBe(404);
  expect((await serveToolchain("v/../a.js", b)).status).toBe(404);
});
