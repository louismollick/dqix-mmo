/**
 * An iPhone plugged into this Mac by its cable, for e2e/bench.ts --device
 * iphone: its Safari driven by safaridriver (WebDriver), its pages from this
 * Mac's stacks over the cable's own network (the 169.254.x.x link macOS
 * makes with a plugged-in iPhone), each stack behind an HTTPS front with a
 * throwaway certificate: the game's storage (OPFS) and cross-origin isolation
 * need HTTPS, and the session takes the certificate (acceptInsecureCerts).
 *
 * Once per phone: Settings > Apps > Safari > Advanced: Web Inspector and
 * Remote Automation on. Once per Mac, if safaridriver asks:
 * `safaridriver --enable`. While it runs, the phone stays unlocked (Auto-Lock:
 * Never) and untouched: a touch ends the session.
 *
 * Safari's automation session keeps its own storage, emptied when it ends:
 * the game builds in the tab once per session and origin (bench.ts keeps one
 * session for all its runs).
 */
import { type ChildProcess, execFileSync, spawn } from "node:child_process";
import { mkdtempSync, readFileSync, rmSync } from "node:fs";
import { createServer as createHttps } from "node:https";
import { connect, createServer as createNet, type Server } from "node:net";
import { networkInterfaces, tmpdir } from "node:os";
import { join } from "node:path";
import { createServer as createTls } from "node:tls";
import type { Tab } from "./player";

/** This Mac's address on the cable's link to the phone (169.254.x.x), or `host`. */
export function usbHost(host?: string): string {
  if (host) return host;
  const a = Object.values(networkInterfaces())
    .flat()
    .find((i) => i?.family === "IPv4" && i.address.startsWith("169.254."));
  if (!a)
    throw new Error(
      "no 169.254.x.x address: is the iPhone plugged in, unlocked and trusting this Mac? (--host <ip> for another network)",
    );
  return a.address;
}

/** A throwaway certificate for `host` (an IP), its files gone at close(). */
function certificate(host: string) {
  const dir = mkdtempSync(join(tmpdir(), "dqix-iphone-"));
  execFileSync(
    "openssl",
    [
      ...["req", "-x509", "-newkey", "rsa:2048", "-nodes", "-days", "2", "-subj", "/CN=dqix-bench"],
      ...["-addext", `subjectAltName=IP:${host}`, "-keyout", "key.pem", "-out", "cert.pem"],
    ],
    { cwd: dir, stdio: "ignore" },
  );
  const tls = { key: readFileSync(join(dir, "key.pem")), cert: readFileSync(join(dir, "cert.pem")) };
  rmSync(dir, { recursive: true });
  return tls;
}

const listening = (s: Server, host: string) =>
  new Promise<number>((ok, fail) => {
    s.once("error", fail);
    s.listen(0, host, () => {
      const a = s.address();
      ok(a && typeof a === "object" ? a.port : 0);
    });
  });

/**
 * HTTPS on `host` for the phone: one front per stack (its page, every request
 * and websocket passed through as they are), and the ROM (GET /rom.nds, for
 * the page to store: a file picker can't be filled over WebDriver).
 */
export async function fronts(host: string, apps: string[], rom: string) {
  const tls = certificate(host);
  const servers: Server[] = [];
  const pages = [];
  for (const app of apps) {
    const to = new URL(app);
    const s = createTls(tls, (sock) => {
      const up = connect(Number(to.port), to.hostname);
      sock.pipe(up).pipe(sock);
      const end = () => {
        sock.destroy();
        up.destroy();
      };
      sock.on("error", end);
      up.on("error", end);
    });
    servers.push(s);
    pages.push(`https://${host}:${await listening(s, host)}/`);
  }
  const bytes = readFileSync(rom);
  const r = createHttps(tls, (req, res) => {
    if (req.url !== "/rom.nds") return void res.writeHead(404).end();
    res.writeHead(200, {
      "Content-Type": "application/octet-stream",
      "Access-Control-Allow-Origin": "*",
      "Cross-Origin-Resource-Policy": "cross-origin", // (the page is cross-origin isolated)
    });
    res.end(bytes);
  });
  servers.push(r);
  const romUrl = `https://${host}:${await listening(r, host)}/rom.nds`;
  return {
    /** Each app's page, in `apps`' order. */
    pages,
    romUrl,
    close: () => {
      for (const s of servers) s.close();
    },
  };
}

/**
 * The phone's reports since `since` of a crash of Safari's page process
 * (com.apple.WebKit.WebContent) or of the system killing apps for memory
 * (JetsamEvent), copied off it with devicectl: one line each, what happened
 * and where. Empty when there are none or devicectl can't read them.
 */
export function crashReports(udid: string, since: Date): string[] {
  const xcrun = (...a: string[]) =>
    execFileSync(
      "xcrun",
      ["devicectl", "device", ...a, "--device", udid, "--domain-type", "systemCrashLogs"],
      {
        maxBuffer: 1 << 24,
      },
    ).toString();
  let list: string;
  try {
    list = xcrun("info", "files");
  } catch {
    return [];
  }
  const dir = mkdtempSync(join(tmpdir(), "dqix-crash-"));
  try {
    const reports = list.matchAll(
      /^((?:com\.apple\.WebKit\.WebContent|JetsamEvent)-(\d{4})-(\d\d)-(\d\d)-(\d\d)(\d\d)(\d\d)\.ips)/gm,
    );
    const out: string[] = [];
    for (const [, name = "", ...t] of reports) {
      const [y = 0, mo = 1, d = 0, h = 0, mi = 0, sec = 0] = t.map(Number);
      if (new Date(y, mo - 1, d, h, mi, sec) < since) continue; // (its name: the phone's local time)
      const file = join(dir, name);
      try {
        execFileSync(
          "xcrun",
          [
            "devicectl",
            "device",
            "copy",
            "from",
            "--device",
            udid,
            "--domain-type",
            "systemCrashLogs",
            "--source",
            name,
            "--destination",
            file,
          ],
          { stdio: "ignore" },
        );
        out.push(`${name}: ${crashLine(readFileSync(file, "utf8"))}`);
      } catch (e) {
        out.push(`${name}: (not read: ${e instanceof Error ? e.message.split("\n")[0] : e})`);
      }
    }
    return out;
  } finally {
    rmSync(dir, { recursive: true, force: true });
  }
}

/** A crash report (.ips: a JSON line, then JSON) in a line: the exception and the thread it hit, or what jetsam killed. */
function crashLine(ips: string): string {
  const body = JSON.parse(ips.slice(ips.indexOf("\n") + 1)) as {
    exception?: { type?: string; signal?: string; subtype?: string };
    threads?: {
      triggered?: boolean;
      name?: string;
      queue?: string;
      frames?: { imageIndex?: number; symbol?: string }[];
    }[];
    usedImages?: { name?: string }[];
    processes?: { name?: string; reason?: string; rpages?: number }[];
    pageSize?: number;
  };
  if (body.processes) {
    const killed = body.processes
      .filter((p) => p.reason)
      .map(
        (p) =>
          `${p.name} (${p.reason}, ${Math.round(((p.rpages ?? 0) * (body.pageSize ?? 16384)) / 2 ** 20)} MB)`,
      );
    return `out of memory: killed ${killed.join(", ") || "nothing"}`;
  }
  const e = body.exception ?? {};
  const t = body.threads?.find((x) => x.triggered);
  const frames = t?.frames ?? [];
  const jit = frames.findIndex((f) => f.symbol); // (JIT code has no symbols: the page's JS and wasm)
  const named = frames[jit]?.symbol?.replace(/\(.*$/, "") ?? "?";
  return `${e.type} ${e.signal ?? ""} ${e.subtype ?? ""} on thread "${t?.name ?? t?.queue ?? "?"}" (${jit} frames of JIT code, then ${named})`;
}

/** safaridriver's address: one for this process (each session asks it for a new one), started on first use. */
let driver: Promise<string> | undefined;
function driverUrl(): Promise<string> {
  driver ??= (async () => {
    const probe = createNet();
    const port = await listening(probe, "127.0.0.1");
    probe.close(); // (a free port for safaridriver)
    const p: ChildProcess = spawn("safaridriver", ["-p", String(port)], { stdio: "ignore" });
    p.unref(); // (the bench ends when it's done, safaridriver with it:)
    process.on("exit", () => p.kill()); // (never outlives this process, whatever stops it)
    const base = `http://127.0.0.1:${port}`;
    for (let i = 0; ; i++) {
      if (
        await fetch(`${base}/status`).then(
          (r) => r.ok,
          () => false,
        )
      )
        return base;
      if (i > 100) throw new Error("safaridriver didn't start (run `safaridriver --enable` once)");
      await new Promise((r) => setTimeout(r, 100));
    }
  })();
  return driver;
}

/** The phone's Safari: one WebDriver session, its tab a Tab. */
export async function safari(): Promise<
  Tab & { version: string; device: string; udid: string; close(): Promise<void> }
> {
  const base = await driverUrl();
  const call = async (method: string, path: string, body?: unknown) => {
    const r = await fetch(`${base}${path}`, {
      method,
      headers: { "Content-Type": "application/json" },
      ...(body !== undefined && { body: JSON.stringify(body) }),
    });
    const j = (await r.json()) as { value: unknown };
    const v = j.value as { error?: string; message?: string } | null;
    if (v && typeof v === "object" && "error" in v && v.error)
      throw new Error(
        `safaridriver, ${method} ${path.replace(/^\/session\/[^/]+/, "")}: ${v.error}: ${v.message?.replace(/\n/g, " ")}`,
      );
    return j.value;
  };
  const caps = {
    capabilities: {
      alwaysMatch: {
        browserName: "safari",
        platformName: "iOS",
        "safari:useSimulator": false,
        acceptInsecureCerts: true,
      },
    },
  };
  // (refused for a few seconds after a crash ended the last one, or while the phone is locked: tried again for 10 minutes)
  let s: { sessionId: string; capabilities: Record<string, string> } | undefined;
  for (let i = 0; !s; i++)
    s = (await call("POST", "/session", caps).catch(async (e) => {
      if (i >= 120 || !/could not be used|already paired/.test(String(e))) throw e;
      if (i % 12 === 0 && /locked/.test(String(e)))
        console.log("the iPhone is locked: waiting for it (Auto-Lock: Never)");
      await new Promise((r) => setTimeout(r, 5000));
    })) as typeof s;
  const id = s.sessionId;
  await call("POST", `/session/${id}/timeouts`, { script: 30 * 60_000, pageLoad: 5 * 60_000 });
  /** fn(arg) in the page, awaited there; its error thrown here. */
  const run = async <R>(fn: string, arg: unknown): Promise<R> => {
    const v = (await call("POST", `/session/${id}/execute/async`, {
      script: `const done = arguments[arguments.length - 1];
        Promise.resolve().then(() => (${fn})(arguments[0]))
          .then((v) => done({ v: v === undefined ? null : v }), (e) => done({ e: String(e && e.stack || e) }));`,
      args: [arg],
    })) as { v: R } | { e: string };
    if (!v) throw new Error("the iPhone's page went away (reloaded?) before it answered");
    if ("e" in v) throw new Error(`in the iPhone's page: ${v.e}`);
    return v.v;
  };
  return {
    version: `Safari ${s.capabilities.browserVersion} (iOS ${s.capabilities["safari:platformVersion"]})`,
    device: s.capabilities["safari:deviceName"] ?? "iPhone",
    udid: s.capabilities["safari:deviceUDID"] ?? "",
    goto: async (url) => void (await call("POST", `/session/${id}/url`, { url })),
    evaluate: (fn, arg) => run(fn.toString(), arg),
    // (in the page in 10 s turns: a turn the page's reload cuts short gives null, and the next one goes on)
    until: async (fn, arg, timeout) => {
      const end = Date.now() + timeout;
      for (;;) {
        const turn = Math.max(0, Math.min(10_000, end - Date.now()));
        const done = await run<boolean | null>(
          `(a) => new Promise((ok) => {
            const t0 = performance.now();
            const tick = () => {
              if ((${fn.toString()})(a)) return ok(true);
              if (performance.now() - t0 > ${turn}) return ok(false);
              setTimeout(tick, 100);
            };
            tick();
          })`,
          arg,
        ).catch((e) => {
          if (/invalid session id/.test(String(e))) throw e; // (the session ended: the phone was touched or locked)
          return null; // (the page between two: its next one is asked)
        });
        if (done) return;
        if (Date.now() > end)
          throw new Error(`not so after ${timeout / 1000} s: ${fn.toString().slice(0, 200)}`);
      }
    },
    close: async () => void (await call("DELETE", `/session/${id}`).catch(() => {})),
  };
}
