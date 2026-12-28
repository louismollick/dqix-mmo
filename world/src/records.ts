export function required<T>(value: T | undefined): T {
  if (value === undefined) throw Error("Missing script operand");
  return value;
}

// Packed Script records. String operands are offsets from the end of the record area.
export function* records(file: DataView) {
  let at = 16;
  for (let row = 1; row <= file.getUint32(0, true); row++) {
    const op = file.getUint16(at, true),
      n = file.getUint8(at + 2);
    at += (3 + Math.ceil(n / 4) + 3) & ~3;
    const args = Array.from({ length: n }, (_, i) => file.getInt32(at + i * 4, true));
    at += 4 * n;
    if (at > file.getUint32(4, true)) throw Error("Truncated script");
    yield { row, op, args };
  }
}

// Number of extra words consumed by ParseConditionsAndActions, before expansion.
function width(op: number) {
  if (op === 143) return 7;
  if (op === 50 || op === 82) return 4;
  if ([122, 132, 148, 178, 214].includes(op)) return 3;
  if (
    [
      29, 53, 54, 56, 57, 58, 59, 60, 61, 64, 65, 78, 108, 109, 136, 152, 153, 154, 188, 190, 207, 213, 215,
    ].includes(op)
  )
    return 2;
  if (
    [
      32, 33, 44, 46, 47, 48, 49, 52, 55, 62, 63, 66, 69, 70, 73, 74, 75, 76, 79, 83, 85, 90, 91, 116, 117,
      118, 123, 130, 131, 133, 134, 135, 138, 139, 140, 144, 149, 150, 155, 156, 157, 158, 159, 167, 168, 169,
      171, 172, 174, 176, 177, 179, 180, 195, 196, 200, 201, 226, 230, 232, 500,
    ].includes(op)
  )
    return 1;
  return 0;
}
export function triggers(file: DataView) {
  return Array.from(records(file), ({ row, op, args }) => {
    if (op !== 1 || args.length < 6) throw Error("Invalid trigger");
    const { conditions, actions } = commands(args.slice(6));
    return {
      row,
      map: required(args[0]),
      min: required(args[1]) * 1000 + required(args[2]),
      max: required(args[3]) * 1000 + required(args[4]),
      kind: required(args[5]),
      conditions,
      actions,
    };
  });
}
export type Command = { code: number; value: number; extra: number[] };

export function commands(args: number[]) {
  const conditions: Command[] = [],
    actions: Command[] = [];
  for (let i = 0; i < args.length; ) {
    const word = required(args[i++]),
      code = word >>> 16,
      n = width(code);
    if (i + n > args.length) throw Error("Incomplete trigger");
    (code < 100 || code >= 500 ? conditions : actions).push({
      code,
      value: word & 65535,
      extra: args.slice(i, i + n),
    });
    i += n;
  }
  return { conditions, actions };
}
