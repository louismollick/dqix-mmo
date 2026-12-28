import { checkInputs } from "./inputs.ts";

const args = process.argv.slice(2);
const publicOnly = args[0] === "--public";
if (publicOnly) {
  args.shift();
  for (const key of Object.keys(process.env)) if (key.startsWith("DQIX_")) delete process.env[key];
} else checkInputs();

function run(...args: string[]) {
  const child = Bun.spawnSync([process.execPath, ...args], {
    env: { ...process.env },
    stdout: "inherit",
    stderr: "inherit",
  });
  if (!child.success) process.exit(child.exitCode || 1);
}
run("run", "static");
run("--no-env-file", "test", "--timeout", "120000", ...args);
if (publicOnly) console.warn("Public check only. Private comparisons did not run.");
