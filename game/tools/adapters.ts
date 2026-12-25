/**
 * The original compiler let two files disagree about a function's parameters
 * and result, because on the DS they are just registers. WebAssembly doesn't,
 * so a call through another declaration goes through a small adapter that
 * moves the values as the registers would.
 */
import type { Sig } from "./wasmobj.ts";

const NAMES: Record<string, string> = { i: "i32", l: "i64", f: "f32", d: "f64" };
const isWide = (c: string) => c === "l" || c === "d";

export const adapterName = (name: string, sig: Sig, overlay?: number) =>
  `${name}$${sig.replace(":", "_")}${overlay === undefined ? "" : "$checked"}`;

/** What a call through `used` needs from a function defined as `defined` that no declaration gives. */
export function lost(defined: Sig, used: Sig): string | undefined {
  const words = (s: string) => [...s].reduce((n, c) => n + (isWide(c) ? 2 : 1), 0);
  const [dp = "", dr = ""] = defined.split(":");
  const [up = "", ur = ""] = used.split(":");
  if (words(dp) > words(up)) return "argument";
  if (words(ur) > words(dr)) return "result";
  return undefined;
}

const sigText = (sig: Sig) => {
  const [p = "", r = ""] = sig.split(":");
  const list = (s: string) => `(${[...s].map((c) => NAMES[c]).join(", ")})`;
  return `${list(p)} -> ${list(r)}`;
};

/**
 * The adapter's assembly: a function with the caller's signature that calls
 * the defined one. With `overlay`, it first checks that this one is loaded.
 */
export function adapter(
  name: string,
  defined: Sig,
  used: Sig,
  options: { isMissing?: boolean; overlay?: number | undefined } = {},
): string {
  const [dp = "", dr = ""] = defined.split(":");
  const [up = "", ur = ""] = used.split(":");
  // each register or stack word the caller fills, as code that pushes it
  const words: string[] = [];
  [...up].forEach((c, i) => {
    const get = `local.get ${i}`;
    if (c === "i") words.push(get);
    else if (c === "f") words.push(`${get}\n\ti32.reinterpret_f32`);
    else {
      const wide = c === "l" ? get : `${get}\n\ti64.reinterpret_f64`;
      words.push(`${wide}\n\ti32.wrap_i64`, `${wide}\n\ti64.const 32\n\ti64.shr_u\n\ti32.wrap_i64`);
    }
  });
  const take = () => words.shift() ?? "i32.const 0";
  const body: string[] = [];
  for (const c of dp) {
    if (isWide(c)) {
      const [low, high] = [take(), take()];
      body.push(low, "i64.extend_i32_u", high, "i64.extend_i32_u", "i64.const 32", "i64.shl", "i64.or");
      if (c === "d") body.push("f64.reinterpret_i64");
    } else {
      body.push(take());
      if (c === "f") body.push("f32.reinterpret_i32");
    }
  }
  if (options.overlay !== undefined) body.push(`i32.const ${options.overlay}`, "call NeedOverlay");
  body.push(`call ${name}`);
  if (dr !== ur) {
    // by way of an integer
    if (dr === "f") body.push("i32.reinterpret_f32");
    if (dr === "d") body.push("i64.reinterpret_f64");
    if (dr && !ur) body.push("drop");
    if (!dr && ur) body.push(isWide(ur) ? "i64.const 0" : "i32.const 0");
    if (dr && ur && isWide(dr) && !isWide(ur)) body.push("i32.wrap_i64");
    if (dr && ur && !isWide(dr) && isWide(ur)) body.push("i64.extend_i32_u");
    if (ur === "f") body.push("f32.reinterpret_i32");
    if (ur === "d") body.push("f64.reinterpret_i64");
  }
  const self = adapterName(name, used, options.overlay);
  return `\t.functype NeedOverlay (i32) -> ()
${options.isMissing ? "" : `\t.functype ${name} ${sigText(defined)}`}
\t.section .text.${self},"",@
\t.globl ${self}
\t.type ${self},@function
${self}:
\t.functype ${self} ${sigText(used)}
\t${body.join("\n\t")}
\tend_function
`;
}

/** A function nobody has decompiled: calling it is a trap that carries its name. */
export function missingFunction(name: string, sig: Sig): string {
  return `\t.section .text.${name},"",@
\t.globl ${name}
\t.type ${name},@function
${name}:
\t.functype ${name} ${sigText(sig)}
\tunreachable
\tend_function
`;
}
