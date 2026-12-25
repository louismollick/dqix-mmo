/**
 * Reads the symbols of the compiler's object files and writes one of our own:
 * `ds.o`, which gives every data symbol of the original program its original
 * address (docs in build.ts).
 */

export type Sig = string; // e.g. "ii:i"
export type FuncSym = {
  name: string;
  sig: Sig;
  defined: boolean;
  weak: boolean;
  local: boolean;
  isCalled: boolean;
  /** Its address is taken. */
  isPointedAt: boolean;
};
export type DataSym = { name: string; defined: boolean; weak: boolean; local: boolean; size: number };
export type ObjectSymbols = { funcs: FuncSym[]; data: DataSym[]; ctors: string[] };

const TYPES: Record<number, string> = { 127: "i", 126: "l", 125: "f", 124: "d" };
const CODES: Record<string, number> = { i: 0x7f, l: 0x7e, f: 0x7d, d: 0x7c };
const utf8 = new TextDecoder();
const toUtf8 = new TextEncoder();

class Reader {
  at: number;
  readonly b: Uint8Array;
  constructor(b: Uint8Array, at = 0) {
    this.b = b;
    this.at = at;
  }
  u8(): number {
    return this.b[this.at++] ?? 0;
  }
  u(): number {
    let r = 0;
    for (let s = 0; ; s += 7) {
      const c = this.u8();
      r += (c & 0x7f) * 2 ** s;
      if (!(c & 0x80)) return r;
    }
  }
  str(): string {
    const n = this.u();
    this.at += n;
    return utf8.decode(this.b.subarray(this.at - n, this.at));
  }
  limits(): void {
    const f = this.u();
    this.u();
    if (f & 1) this.u();
  }
}

export function readObject(bytes: Uint8Array): ObjectSymbols {
  const r = new Reader(bytes, 8);
  const types: Sig[] = [];
  const funcSigs: Sig[] = [];
  const importNames: string[] = [];
  const out: ObjectSymbols = { funcs: [], data: [], ctors: [] };
  const symbols: (FuncSym | undefined)[] = [];
  while (r.at < bytes.length) {
    const id = r.u8();
    const end = r.u() + r.at;
    if (id === 1) {
      for (let n = r.u(); n > 0; n--) {
        r.u8();
        const list = () => Array.from({ length: r.u() }, () => TYPES[r.u8()] ?? "?").join("");
        const params = list();
        types.push(`${params}:${list()}`);
      }
    } else if (id === 2) {
      for (let n = r.u(); n > 0; n--) {
        r.str();
        const name = r.str();
        const kind = r.u8();
        if (kind === 0) {
          funcSigs.push(types[r.u()] ?? "?");
          importNames.push(name);
        } else if (kind === 1) {
          r.u8();
          r.limits();
        } else if (kind === 2) r.limits();
        else r.at += 2;
      }
    } else if (id === 3) for (let n = r.u(); n > 0; n--) funcSigs.push(types[r.u()] ?? "?");
    else if (id === 0) {
      const name = r.str();
      if (name === "linking") readLinking(r, end, funcSigs, importNames, out, symbols);
      if (name.startsWith("reloc.")) readUses(r, symbols);
    }
    r.at = end;
  }
  return out;
}

/** Which functions are called and which only pointed at. */
function readUses(r: Reader, symbols: (FuncSym | undefined)[]): void {
  r.u();
  for (let n = r.u(); n > 0; n--) {
    const type = r.u8();
    r.u();
    const symbol = r.u();
    if ([3, 4, 5, 8, 9, 11].includes(type)) r.u(); // an addend, whose value doesn't matter here
    const f = symbols[symbol];
    if (f && type === 0) f.isCalled = true;
    if (f && (type === 1 || type === 2)) f.isPointedAt = true;
  }
}

function readLinking(
  r: Reader,
  end: number,
  sigs: Sig[],
  imports: string[],
  out: ObjectSymbols,
  symbols: (FuncSym | undefined)[],
): void {
  r.u();
  const names: string[] = [];
  const ctors: number[] = [];
  while (r.at < end) {
    const kind = r.u8();
    const stop = r.u() + r.at;
    if (kind === 6)
      for (let n = r.u(); n > 0; n--) {
        r.u();
        ctors.push(r.u());
      }
    if (kind === 8)
      for (let n = r.u(); n > 0; n--) {
        const type = r.u8();
        const flags = r.u();
        const defined = !(flags & 0x10);
        symbols.push(undefined);
        const about = { defined, weak: (flags & 3) === 1, local: (flags & 3) === 2 };
        if (type === 1) {
          const name = r.str();
          names.push(name);
          let size = 0;
          if (defined) {
            r.u();
            r.u();
            size = r.u();
          }
          out.data.push({ name, ...about, size });
        } else if (type === 3) {
          r.u();
          names.push("");
        } else {
          const index = r.u();
          const name = defined || flags & 0x40 ? r.str() : (imports[index] ?? "");
          names.push(name);
          if (type === 0) {
            const f = { name, sig: sigs[index] ?? "?", ...about, isCalled: false, isPointedAt: false };
            out.funcs.push(f);
            symbols[symbols.length - 1] = f;
          }
        }
      }
    r.at = stop;
  }
  out.ctors = ctors.map((i) => names[i] ?? "");
}

class Writer {
  parts: number[] = [];
  u8(n: number): this {
    this.parts.push(n & 255);
    return this;
  }
  u(n: number): this {
    let v = n;
    do {
      const c = v % 128;
      v = Math.floor(v / 128);
      this.parts.push(v ? c | 0x80 : c);
    } while (v);
    return this;
  }
  /** A signed LEB constant. */
  s(n: number): this {
    let v = n;
    for (;;) {
      const c = v & 0x7f;
      v >>= 7;
      const done = (v === 0 && !(c & 0x40)) || (v === -1 && c & 0x40);
      this.parts.push(done ? c : c | 0x80);
      if (done) return this;
    }
  }
  str(s: string): this {
    const b = toUtf8.encode(s);
    this.u(b.length);
    return this.bytes(b);
  }
  bytes(b: ArrayLike<number>): this {
    for (let i = 0; i < b.length; i++) this.parts.push(b[i] ?? 0);
    return this;
  }
}

/** The same object with some of its imported functions renamed, or given another signature. */
export function changeImports(
  bytes: Uint8Array,
  rename: Map<string, string>,
  retype: Map<string, Sig>,
): Uint8Array {
  const r = new Reader(bytes, 8);
  const parts: Uint8Array[] = [bytes.subarray(0, 8)];
  const newTypes = [...new Set(retype.values())];
  let typeCount = 0;
  while (r.at < bytes.length) {
    const start = r.at;
    const id = r.u8();
    const end = r.u() + r.at;
    const w = new Writer();
    if (id === 1 && newTypes.length) {
      typeCount = r.u();
      w.u(typeCount + newTypes.length).bytes(bytes.subarray(r.at, end));
      for (const sig of newTypes) {
        w.u8(0x60);
        for (const list of sig.split(":")) w.u(list.length).bytes([...list].map((c) => CODES[c] ?? 0));
      }
    } else if (id === 2) {
      const count = r.u();
      w.u(count);
      for (let n = count; n > 0; n--) {
        w.str(r.str());
        const name = r.str();
        const from = r.at;
        const kind = r.u8();
        w.str(kind === 0 ? (rename.get(name) ?? name) : name);
        if (kind === 0) {
          const type = r.u();
          const sig = retype.get(name);
          w.u8(0).u(sig === undefined ? type : typeCount + newTypes.indexOf(sig));
          continue;
        }
        if (kind === 1) {
          r.u8();
          r.limits();
        } else if (kind === 2) r.limits();
        else r.at += 2;
        w.bytes(bytes.subarray(from, r.at));
      }
    } else {
      parts.push(bytes.subarray(start, end));
      r.at = end;
      continue;
    }
    parts.push(Uint8Array.from(new Writer().u8(id).u(w.parts.length).parts), Uint8Array.from(w.parts));
    r.at = end;
  }
  const out = new Uint8Array(parts.reduce((n, p) => n + p.length, 0));
  let at = 0;
  for (const p of parts) {
    out.set(p, at);
    at += p.length;
  }
  return out;
}

export type DsObject = {
  /** Where the segment starts in memory (a power of two: its alignment puts it there). */
  base: number;
  size: number;
  /** Data symbols at their original addresses. */
  symbols: { name: string; addr: number }[];
  /** Functions some data table points at: their table indexes end up in `ds_functions`. */
  functions: { name: string; sig: Sig }[];
};

/** Writes the object: one zero segment with a symbol per address, one table of function pointers. */
export function writeDsObject(o: DsObject): Uint8Array {
  const sigs = [...new Set(o.functions.map((f) => f.sig))];
  const section = (id: number, w: Writer) => new Writer().u8(id).u(w.parts.length).bytes(w.parts).parts;
  const custom = (name: string, w: Writer) => section(0, new Writer().str(name).bytes(w.parts));

  const types = new Writer().u(sigs.length);
  for (const s of sigs) {
    const [params = "", results = ""] = s.split(":");
    types.u8(0x60).u(params.length);
    for (const c of params) types.u8(CODES[c] ?? 0);
    types.u(results.length);
    for (const c of results) types.u8(CODES[c] ?? 0);
  }
  const imports = new Writer().u(o.functions.length + 2);
  imports.str("env").str("__linear_memory").u8(2).u8(0).u(1);
  for (const f of o.functions) imports.str("env").str(f.name).u8(0).u(sigs.indexOf(f.sig));
  imports.str("env").str("__indirect_function_table").u8(1).u8(0x70).u8(0).u(0);

  const pointerBytes = Math.max(4, o.functions.length * 4);
  const head = new Writer().u(2);
  head.u8(0).u8(0x41).s(0).u8(0x0b).u(pointerBytes);
  const pointersAt = head.parts.length;
  head.bytes(new Uint8Array(pointerBytes));
  head.u8(0).u8(0x41).s(16).u8(0x0b).u(o.size);
  const dataSize = head.parts.length + o.size;

  const linking = new Writer().u(2);
  const info = new Writer().u(2);
  info.str(".rodata.ds_functions").u(2).u(0);
  info.str(".bss.ds").u(Math.log2(o.base)).u(0);
  linking.u8(5).u(info.parts.length).bytes(info.parts);
  const table = new Writer().u(o.functions.length + o.symbols.length + 1);
  for (const i of o.functions.keys()) table.u8(0).u(0x10).u(i);
  table.u8(1).u(0).str("ds_functions").u(0).u(0).u(pointerBytes);
  for (const s of o.symbols)
    table
      .u8(1)
      .u(0)
      .str(s.name)
      .u(1)
      .u(s.addr - o.base)
      .u(1);
  linking.u8(8).u(table.parts.length).bytes(table.parts);

  // sections before the data: type, import, datacount
  const sections = [0x00, 0x61, 0x73, 0x6d, 1, 0, 0, 0, ...[]];
  const before = [section(1, types), section(2, imports), section(12, new Writer().u(2))];
  const relocs = new Writer().u(before.length).u(o.functions.length);
  for (const i of o.functions.keys())
    relocs
      .u8(2)
      .u(pointersAt + 4 * i)
      .u(i);

  const dataHead = new Writer().u8(11).u(dataSize).bytes(head.parts).parts;
  const after = [custom("linking", linking), custom("reloc.DATA", relocs)];
  const chunks = [sections, ...before, dataHead, new Uint8Array(o.size), ...after];
  const out = new Uint8Array(chunks.reduce((n, c) => n + c.length, 0));
  let at = 0;
  for (const c of chunks) {
    out.set(c, at);
    at += c.length;
  }
  return out;
}
