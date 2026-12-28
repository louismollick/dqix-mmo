export type FieldRandom = { hi: number; lo: number };
const f = Math.fround;
export function next(r: FieldRandom) {
  const state = BigInt.asUintN(64, ((BigInt(r.hi) << 32n) | BigInt(r.lo)) * 0x5d588b656c078965n + 0x269ec3n);
  r.hi = Number(state >> 32n);
  r.lo = Number(state & 0xffffffffn);
  return f(r.hi / 0xffffffff);
}
