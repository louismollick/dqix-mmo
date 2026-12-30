import { execFileSync } from "node:child_process";
import { mkdtempSync, readFileSync, rmSync, statSync } from "node:fs";
import { tmpdir } from "node:os";
import { join } from "node:path";

// Use tracked sources as the inventory. Check the actual suites in each Bun report against its assignment.
const files = execFileSync("git", ["ls-files", "-z"], { encoding: "utf8" })
  .split("\0")
  .filter((name) => /[._-](test|spec)\.[cm]?[jt]sx?$/.test(name))
  .map((name) => ({ name, size: statSync(name).size }))
  .sort((a, b) => b.size - a.size);
const dir = mkdtempSync(join(tmpdir(), "deploy-check-"));
const run = (...args: string[]) =>
  Bun.spawn([process.execPath, ...args], { stdout: "inherit", stderr: "inherit" }).exited;

async function part(index: number) {
  const assigned = files.filter((_, i) => i % 3 === index).map(({ name }) => name);
  const report = join(dir, `${index}.xml`);
  const code = await run(
    "test",
    "--smol",
    "--timeout",
    "120000",
    "--reporter=junit",
    `--reporter-outfile=${report}`,
    ...assigned.map((name) => `./${name}`),
  );
  const xml = readFileSync(report, "utf8");
  const missing = new Set(assigned);
  for (const [, file] of xml.matchAll(/<testsuite .*?file="([^"]+)" tests="[1-9]\d*"/g)) {
    if (!file || !missing.delete(file)) throw Error(`Unexpected or repeated suite: ${file}`);
  }
  if (missing.size) throw Error(`No tests reported for ${[...missing].join(", ")}`);
  if (code || !/<testsuites .*?failures="0" skipped="0"/.test(xml))
    throw Error(`Deploy requires zero failures and skips. See ${report}`);
}

// Use the same three assignments and reports on memory-limited build hosts.
const checks = [() => run("run", "static"), () => part(0), () => part(1), () => part(2)];
const batches = process.env.DQIX_DEPLOY_SERIAL === "1" ? checks.map((check) => [check]) : [checks];
const results = [];
for (const batch of batches) results.push(...(await Promise.allSettled(batch.map((check) => check()))));
for (const result of results) {
  if (result.status === "rejected") console.error(result.reason);
  if (result.status === "rejected" || result.value) process.exitCode = 1;
}
if (process.exitCode) console.error("Reports:", dir);
else {
  rmSync(dir, { recursive: true });
  console.log(`All ${files.length} files ran once with zero skips.`);
}
