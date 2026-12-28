class Reader {
  at: number;
  constructor(
    readonly b: Uint8Array,
    at = 0,
  ) {
    this.at = at;
  }
  u8() {
    return this.b[this.at++] ?? 0;
  }
  /** Steps over a number of either sign, which is all most operands need. */
  skip() {
    while (this.u8() & 0x80);
  }
  u() {
    let n = 0;
    for (let shift = 0; ; shift += 7) {
      const byte = this.u8();
      n += (byte & 0x7f) * 2 ** shift;
      if (!(byte & 0x80)) return n;
    }
  }
}

function leb(n: number): number[] {
  const out: number[] = [];
  do {
    const low = n % 128;
    n = Math.floor(n / 128);
    out.push(n ? low | 0x80 : low);
  } while (n);
  return out;
}

function signedLeb(n: number): number[] {
  if (n < 0 && n >= -64) return [128 + n];
  if (n < 0) throw Error("negative immediate");
  const out = leb(n);
  if ((out.at(-1) ?? 0) & 0x40) out.push((out.pop() ?? 0) | 0x80, 0);
  return out;
}

/** Steps over one instruction's operands. Only what LLVM writes for this target. */
function skipOperands(r: Reader, op: number) {
  if (op === 0x02 || op === 0x03 || op === 0x04) r.skip();
  else if (op === 0x0c || op === 0x0d || op === 0x10 || (op >= 0x20 && op <= 0x26)) r.skip();
  else if (op === 0x0e) for (let n = r.u() + 1; n > 0; n--) r.skip();
  else if (op === 0x11) {
    r.skip();
    r.skip();
  } else if (op >= 0x28 && op <= 0x3e) {
    r.skip();
    r.skip();
  } else if (op === 0x3f || op === 0x40 || op === 0x41 || op === 0x42) r.skip();
  else if (op === 0x43) r.at += 4;
  else if (op === 0x44) r.at += 8;
  else if (op === 0xfc) {
    const kind = r.u();
    if (kind === 8 || kind === 10 || kind === 12 || kind === 14) {
      r.skip();
      r.skip();
    } else if (kind === 9 || kind === 11 || kind === 13 || kind >= 15) r.skip();
  } else if (op > 0xc4 || (op > 0x11 && op < 0x1a) || op === 0x1c)
    throw new Error(`unknown opcode ${op.toString(16)}`);
}

// Instrument only the offline debug build. A second function table lets the test
// supply a callback without changing any imports or shifting function indices.
export function instrument(wasm: Buffer, watch: RegExp, allArguments = false, callsOnly = false) {
  const r = new Reader(wasm, 8);
  const sections: { id: number; p: Buffer }[] = [];
  const names: string[] = [],
    types: number[][] = [],
    funcs: number[] = [];
  let nf = 0,
    ng = 0;
  const str = () => {
    const n = r.u();
    r.at += n;
    return wasm.subarray(r.at - n, r.at).toString();
  };
  while (r.at < wasm.length) {
    const id = r.u8(),
      n = r.u(),
      end = r.at + n;
    sections.push({ id, p: wasm.subarray(r.at, end) });
    if (id === 1)
      for (let k = r.u(); k--; ) {
        if (r.u8() !== 96) throw Error();
        types.push(Array.from({ length: r.u() }, () => r.u8()));
        r.at = r.at + r.u() + 1;
      } // 0/1 results
    if (id === 2)
      for (let k = r.u(); k--; ) {
        str();
        names[nf++] = str();
        if (r.u8() !== 0) throw Error();
        funcs.push(r.u());
      }
    if (id === 3) for (let k = r.u(); k--; ) funcs.push(r.u());
    if (id === 6) ng = r.u();
    if (id === 7)
      for (let k = r.u(); k--; ) {
        const name = str(),
          kind = r.u8(),
          idx = r.u();
        if (!kind) names[idx] = name;
      }
    if (id === 0 && str() === "name")
      while (r.at < end) {
        const kind = r.u8(),
          size = r.u(),
          to = r.at + size;
        if (kind === 1)
          for (let k = r.u(); k--; ) {
            const idx = r.u();
            const v = str();
            names[idx] ??= v;
          }
        r.at = to;
      }
    r.at = end;
  }
  const section = (id: number) => {
    const result = sections.find((q) => q.id === id);
    if (!result) throw Error(`missing wasm section ${id}`);
    return result;
  };
  const buf = (a: number[]) => Buffer.from(a);
  const append = (id: number, parts: Buffer[]) => {
    const s = section(id),
      t = new Reader(s.p),
      count = t.u();
    s.p = Buffer.concat([buf(leb(count + parts.length)), s.p.subarray(t.at), ...parts]);
  };
  const callbackType = types.length;
  const table = new Reader(section(4).p).u();
  append(1, [buf([96, 5, 127, 127, 127, 127, 127, 0])]);
  append(4, [buf([112, 0, 1])]);
  const expose = (name: string, kind: number, id: number) =>
    buf([...leb(name.length), ...Buffer.from(name), kind, ...leb(id)]);
  append(7, [expose("trace", 3, ng), expose("observer", 1, table)]);

  const int = (n: number) => [65, ...signedLeb(n)],
    get = (i: number) => [32, ...leb(i)],
    set = (i: number) => [33, ...leb(i)];
  const glob = (i: number) => [35, ...leb(ng + i)],
    put = (i: number) => [36, ...leb(ng + i)];
  const send = [...int(0), 17, ...leb(callbackType), ...leb(table)];
  const helper = /^(Store(8|16|32|64|F32|F64|64Low\d+)|MoveBytes|FillBytes)$/;
  const random = /NextRandom|^rand$/;
  // The joined recording follows both field random wrappers to their actual caller.
  const generator = callsOnly ? /NextRandom|^rand$|^func_020323(70|2c)$/ : random;
  const wrapper = callsOnly ? /^func_020323(70|2c)$/ : random;
  const sites = new Map<number, number>();
  let outcomes = 0;
  const w = [4, 8, 4, 8, 1, 1, 2, 2, 1, 1, 2, 2, 4, 4, 4, 8, 4, 8, 1, 2, 1, 2, 4];
  const t = new Reader(section(10).p),
    N = t.u(),
    extra: Buffer[] = [],
    ft: Buffer[] = [],
    bodies: Buffer[] = [];

  const code = (b: Buffer) => Buffer.concat([buf(leb(b.length)), b]);
  for (let i = nf; i < nf + N; i++) {
    const size = t.u(),
      end = t.at + size,
      type = funcs[i],
      name = names[i] ?? "";
    if (type === undefined) throw Error("missing function type");
    const params = types[type];
    if (!params) throw Error("missing params");
    const n = t.u(),
      p = t.at;
    let k = params.length;
    for (let j = 0; j < n; j++) {
      k += t.u();
      t.u8();
    }
    const locals = buf([...leb(n + 4), ...t.b.subarray(p, t.at), 4, 127, 1, 126, 1, 125, 1, 124]);
    const chunks: Buffer[] = [locals];
    let start = t.at;
    const action = (a: number, b: number[], write: boolean) => [
      ...int(i),
      ...get(a),
      ...b,
      ...int(+write),
      ...(helper.test(name) ? glob(1) : int(i)),
      ...send,
    ];
    while (t.at < end) {
      const at = t.at,
        op = t.u8();
      if (callsOnly && op !== 16) skipOperands(t, op);
      else if (op === 4 || op === 13 || op === 14) {
        const max = op === 14 ? t.u() : 1;
        t.at = at + 1;
        skipOperands(t, op);
        const pre = [
          34,
          ...leb(k),
          ...glob(0),
          4,
          64,
          ...int(i),
          ...int(outcomes),
          ...get(k),
          ...int(max),
          ...int(-1),
          ...send,
          11,
        ];
        chunks.push(Buffer.from(t.b.subarray(start, at)), buf(pre));
        start = at;
        outcomes += max + 1;
        sites.set(i, (sites.get(i) ?? 0) + max + 1);
      } else if (op >= 0x28 && op <= 0x3e) {
        t.u();
        const offset = t.u(),
          store = op >= 0x36,
          v = k + ([3, 4, 5, 6, 3, 3, 4, 4, 4].at(op - 0x36) ?? 0);
        const pre = [
          ...(store ? set(v) : []),
          34,
          ...leb(k),
          ...glob(0),
          4,
          64,
          ...int(i),
          ...get(k),
          ...int(offset),
          106,
          ...int(w[op - 0x28] ?? 0),
          ...int(+store),
          ...(helper.test(name) ? glob(1) : int(i)),
          ...send,
          11,
          ...(store ? get(v) : []),
        ];
        chunks.push(Buffer.from(t.b.buffer, t.b.byteOffset + start, at - start), buf(pre));
        start = at;
      } else if (op === 0xfc) {
        const kind = t.u();
        t.at = at + 1;
        skipOperands(t, op);
        if (kind === 8) throw Error("init");
        if (kind === 10 || kind === 11) {
          const pre = [
            ...set(k + 2),
            ...set(k + 1),
            34,
            ...leb(k),
            ...glob(0),
            4,
            64,
            ...(kind === 10 ? action(k + 1, get(k + 2), false) : []),
            ...action(k, get(k + 2), true),
            11,
            ...get(k + 1),
            ...get(k + 2),
          ];
          chunks.push(Buffer.from(t.b.subarray(start, at)), buf(pre));
          start = at;
        }
      } else if (op === 16) {
        const target = t.u();
        if (generator.test(names[target] ?? "") && !wrapper.test(name)) {
          chunks.push(Buffer.from(t.b.subarray(start, at)), buf([...int(i), ...put(2)]));
          start = at;
        }
        if (helper.test(names[target] ?? "")) {
          chunks.push(Buffer.from(t.b.subarray(start, at)), buf([...int(i), ...put(1)]));
          start = at;
        }
      } else skipOperands(t, op);
    }
    if (t.at !== end) throw Error("drift");
    chunks.push(Buffer.from(t.b.subarray(start, end)));
    const body = code(Buffer.concat(chunks));

    const draw = random.test(name);
    if (watch.test(name) || draw) {
      // Wrapping also catches early returns. Only integer arguments are reported.
      const mark = (kind: number, offset = 0) => [
        ...glob(0),
        4,
        64,
        ...int(i),
        ...[offset, offset + 1, offset + 2].flatMap((j) =>
          draw && j === 2
            ? glob(2)
            : name === "rand" && j === 1 && kind === -3
              ? get(params.length)
              : params[j] === 127
                ? get(j)
                : int(0),
        ),
        ...int(kind),
        ...send,
        11,
      ];
      bodies.push(
        code(
          buf([
            1,
            1,
            127,
            ...mark(-2),
            // Optional extra argument triples use codes -4, -5, ... on entry.
            ...(allArguments && !draw
              ? Array.from({ length: Math.ceil(params.length / 3) - 1 }, (_, i) =>
                  mark(-4 - i, 3 * (i + 1)),
                ).flat()
              : []),
            ...params.flatMap((_, j) => get(j)),
            16,
            ...leb(nf + N + extra.length),
            ...(name === "rand" ? [34, ...leb(params.length)] : []),
            ...mark(-3),
            11,
          ]),
        ),
      );
      ft.push(buf(leb(type)));
      extra.push(body);
    } else bodies.push(body);
  }
  append(3, ft);
  append(
    6,
    Array.from({ length: 3 }, () => buf([127, 1, 65, 0, 11])),
  );
  section(10).p = Buffer.concat([buf(leb(N + extra.length)), ...bodies, ...extra]);
  const out = Buffer.concat([
    wasm.subarray(0, 8),
    ...sections.flatMap(({ id, p }) => [buf([id, ...leb(p.length)]), p]),
  ]);
  return { code: new WebAssembly.Module(out), names, sites };
}

// Re-export a JS callback as a typed Wasm function for the observer table.
export function observe(
  table: WebAssembly.Table,
  callback: (fn: number, a: number, b: number, c: number, kind: number) => void,
) {
  const bridge = new WebAssembly.Module(
    new Uint8Array([
      0, 97, 115, 109, 1, 0, 0, 0, 1, 9, 1, 96, 5, 127, 127, 127, 127, 127, 0, 2, 7, 1, 1, 109, 1, 102, 0, 0,
      7, 5, 1, 1, 102, 0, 0,
    ]),
  );
  table.set(0, new WebAssembly.Instance(bridge, { m: { f: callback } }).exports.f);
}

// Initialized LLVM constants are inputs too. Only accept active data segments
// with a constant nonnegative address in linear memory zero.
export function initializedData(wasm: Buffer) {
  const r = new Reader(wasm, 8);
  const ranges: { at: number; size: number }[] = [];
  while (r.at < wasm.length) {
    const id = r.u8(),
      n = r.u(),
      end = r.at + n;
    if (id === 11) {
      for (let i = r.u(); i > 0; i--) {
        if (r.u() !== 0 || r.u8() !== 65) throw Error("Unsupported data segment");
        const at = r.u();
        if (r.u8() !== 11) throw Error("Unsupported data offset");
        const size = r.u();
        ranges.push({ at, size });
        r.at += size;
      }
      if (r.at !== end) throw Error("Invalid data segment");
    }
    r.at = end;
  }
  return ranges;
}
