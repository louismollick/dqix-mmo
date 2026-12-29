import { required } from "./records.ts";

// SB2 operands keep their bits through JSON, including negative zero. Code addresses
// are offsets. Negative reference numbers address globals, starting at -1.
export type Value = { tag: number; bits: number };
export type Frame = { pc: number; locals: Value[]; stack: Value[] };
export type Machine = {
  frames: Frame[];
  globals: Value[];
  result?: Value;
  releasedOperands?: Record<number, Value>;
};
export type Call = { id: number; args: Value[] };
export const integer = (bits: number): Value => ({ tag: 0, bits: bits | 0 });
export function float(value: number): Value {
  return { tag: 1, bits: required(new Int32Array(new Float32Array([value]).buffer)[0]) };
}
export function numberOf(v: Value) {
  if (v.tag === 0) return v.bits;
  if (v.tag !== 1) throw Error("Expected numeric operand");
  return required(new Float32Array(new Int32Array([v.bits]).buffer)[0]);
}
function int(v: Value) {
  if (v.tag !== 0) throw Error("Expected integer");
  return v.bits;
}
function frame(file: DataView, at: number, args: Value[]): Frame {
  const count = file.getInt32(at + 8, true);
  if (args.length !== file.getInt32(at + 12, true) || count < args.length)
    throw Error("Script argument count");
  const locals = args.slice();
  while (locals.length < count) locals.push(integer(0));
  return { pc: file.getInt32(at, true), locals, stack: [] };
}
export function enter(file: DataView, s: Machine, entry: number, args: Value[] = []) {
  if (s.frames.length || file.getUint32(0, true) !== 0x324253) throw Error("Invalid script entry");
  delete s.result;
  if (entry < 0) {
    s.frames.push(frame(file, file.getInt32(4, true), args));
    return;
  }
  const at = entryOffset(file, entry);
  if (at === undefined) throw Error(`Missing script entry ${entry}`);
  s.frames.push(frame(file, at, args));
}
function entryOffset(file: DataView, entry: number) {
  for (let i = 0; i < file.getInt32(16, true); i++) {
    const at = file.getInt32(12, true) + 8 * i;
    if (file.getInt32(at, true) === entry) return file.getInt32(at + 4, true);
  }
}
function store(s: Machine, ref: Value, value: Value, copyTag: boolean) {
  if (ref.tag !== 3) throw Error("Expected script reference");
  const slots = ref.bits < 0 ? s.globals : required(s.frames.at(-1)).locals;
  const index = ref.bits < 0 ? -ref.bits - 1 : ref.bits;
  slots[index] = copyTag ? value : { tag: slots[index]?.tag ?? 0, bits: value.bits };
}
// Native setters write only the payload. Opcode 5 copies the entire tagged value.
export function writeRef(s: Machine, ref: Value, value: Value) {
  if (ref.tag !== 3) return;
  store(s, ref, value, false);
}
function compare(op: number, a: number, b: number) {
  switch (op) {
    case 40:
      return a === b;
    case 41:
      return a !== b;
    case 42:
      return a < b;
    case 43:
      return a <= b;
    case 44:
      return a > b;
    case 45:
      return a >= b;
    default:
      throw Error(`Invalid comparison ${op}`);
  }
}
function binary(op: number, x: number, l: Value, r: Value) {
  const real = l.tag === 1 || r.tag === 1;
  const a = real ? Math.fround(numberOf(l)) : int(l),
    b = real ? Math.fround(numberOf(r)) : int(r);
  const result = real ? float : integer;
  switch (op) {
    case 6:
      return result(a + b);
    case 7:
      return result(a - b);
    case 8:
      return result(real ? a * b : Math.imul(a, b));
    case 9:
      if (!real && !b) throw Error("Integer divide by zero");
      return result(a / b);
    case 10:
      return integer(int(l) % int(r));
    case 14:
      return integer(Number(compare(x, a, b)));
    case 25:
      return integer(int(l) | int(r));
    default:
      throw Error(`Invalid binary opcode ${op}`);
  }
}
// A few natives read one operand beyond the supplied list. Popping values
// leaves their old bits in place until the next push, including across calls.
function top(s: Machine) {
  return s.frames.reduce((height, f) => height + f.locals.length + f.stack.length, 0);
}
export function discarded(s: Machine, offset: number) {
  const v = s.releasedOperands?.[top(s) + offset] ?? integer(0);
  // A stale pointer used as a boolean is always non-null.
  if (v.tag === 2 || v.tag === 3) return 1;
  return Math.trunc(numberOf(v));
}
export function scriptRoll(seed: bigint, width: number) {
  if (width <= 0) return { seed, value: 0 };
  seed = BigInt.asUintN(64, seed * 0x5d588b656c078965n + 0x269ec3n);
  const fraction = Math.fround(Number(seed >> 32n) / 0xffffffff);
  return { seed, value: Math.min(width - 1, Math.trunc(Math.fround(width * fraction))) };
}
// Execute a single instruction so event, quest and other programs can each own
// their command table, scheduling, and responses to a yield.
export function instruction(file: DataView, s: Machine): Call | "wait" | "return" | undefined {
  const f = required(s.frames.at(-1));
  const base = file.getInt32(8, true),
    at = base + f.pc,
    op = file.getInt32(at, true),
    x = file.getInt32(at + 4, true),
    y = file.getInt32(at + 8, true);
  f.pc += 12;
  const release = (values: Value[]) => {
    const base = top(s);
    s.releasedOperands ??= {};
    for (const [index, v] of values.entries()) s.releasedOperands[base + index] = v;
    return values;
  };
  const pop = () => {
    const v = required(f.stack.pop());
    s.releasedOperands ??= {};
    s.releasedOperands[top(s)] = v;
    return v;
  };
  const take = (n: number) => {
    if (n < 0 || n > f.stack.length) throw Error("Missing arguments");
    return release(f.stack.splice(f.stack.length - n, n));
  };
  switch (op) {
    case 1:
    case 2: {
      if (y !== 1 && y !== 8 && y !== 64) throw Error(`Unsupported slot type ${y}`);
      const global = y === 64,
        slots = global ? s.globals : f.locals;
      if (!global && !slots[x]) throw Error("Missing local");
      if (op === 2) {
        f.stack.push({ tag: 3, bits: global ? -x - 1 : x });
        break;
      }
      let value = slots[x] ?? integer(0);
      if (y === 8) slots[x] = value = { tag: 1, bits: value.bits };
      f.stack.push(value);
      break;
    }
    case 3:
      if (x < 1 || x > 3) throw Error("Bad literal type");
      f.stack.push({ tag: x - 1, bits: y });
      break;
    case 4:
      pop();
      break;
    case 5: {
      const value = pop();
      store(s, pop(), value, true);
      f.stack.push(value);
      break;
    }
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 14:
    case 25: {
      const right = pop();
      f.stack.push(binary(op, x, pop(), right));
      break;
    }
    case 11: {
      const v = pop();
      f.stack.push(v.tag === 1 ? { tag: 1, bits: v.bits ^ 0x80000000 } : integer(-int(v)));
      break;
    }
    case 15: {
      const result = pop();
      s.frames.pop();
      release(f.locals);
      const parent = s.frames.at(-1);
      if (parent) {
        parent.stack.push(result);
        break;
      }
      s.result = result;
      return "return";
    }
    case 16:
      f.pc = x;
      break;
    case 17:
    case 18: {
      const value = pop(),
        truth = value.tag !== 0 || value.bits !== 0;
      if (truth === (op === 18)) {
        f.pc = x;
        if (y) f.stack.push(integer(Number(truth)));
      }
      break;
    }
    case 19:
      s.frames.push(frame(file, base + y, take(file.getInt32(base + y + 12, true))));
      break;
    case 20:
      take(x);
      break;
    case 21: {
      const args = take(x);
      return { id: int(required(args.shift())), args };
    }
    case 22:
      break;
    case 23:
      return "wait";
    case 26:
      f.stack.push(integer(Number(int(pop()) === 0)));
      break;
    case 29:
    case 30: {
      const angle = Math.fround(numberOf(pop()));
      f.stack.push(float(op === 29 ? Math.sin(angle) : Math.cos(angle)));
      break;
    }
    default:
      throw Error(`Unsupported script opcode ${op}`);
  }
}

// Battle programs initialize globals before dispatching the numbered quest.
// Native selection and settlement belong to battle. These entries never suspend.
export function battleQuests(program: (index: number) => DataView): import("./battle/quests.ts").QuestScript {
  return (quest, call) => {
    const file = program(Math.floor(quest / 50) + 1);
    const state: Machine = { frames: [], globals: [] };
    for (const entry of [-1, quest]) {
      // UpdateQuestBattleScript checks for the entry first. Some offers
      // request a battle update even though their file has no such entry.
      if (entry >= 0 && entryOffset(file, entry) === undefined) return;
      enter(file, state, entry);
      for (let budget = 10000; state.frames.length; budget--) {
        if (!budget) throw Error(`Quest ${quest} did not return`);
        const step = instruction(file, state);
        if (step === "wait") throw Error(`Unexpected wait in quest ${quest}`);
        if (!step || step === "return") continue;
        const refs = step.args.filter((arg) => arg.tag === 3);
        const values = step.args.filter((arg) => arg.tag !== 3).map(numberOf);
        if (step.id === 22 && step.args.length === 1) values.push(discarded(state, 2));
        const result = call(step.id, values);
        if (refs.length !== Number(result !== undefined))
          throw Error(`Unexpected output of quest command ${step.id}`);
        if (result != null) writeRef(state, required(refs[0]), integer(result));
      }
    }
  };
}
