/**
 * Shifts by a number known only when the game runs, as the DS does them: by the
 * number's low byte, and 32 or more shifts every bit out. C++ leaves those
 * undefined and WebAssembly wraps them around to 0-31. The game has some, such
 * as the bit of a combatant that has none.
 *
 * Works on LLVM's own language, before LLVM optimizes by C++'s rules.
 */
const HELPERS = `
define internal i32 @arm_shl(i32 %x, i32 %n) alwaysinline nounwind {
  %byte = and i32 %n, 255
  %fits = icmp ult i32 %byte, 32
  %by = and i32 %byte, 31
  %shifted = shl i32 %x, %by
  %all = select i1 %fits, i32 %shifted, i32 0
  ret i32 %all
}
define internal i32 @arm_lshr(i32 %x, i32 %n) alwaysinline nounwind {
  %byte = and i32 %n, 255
  %fits = icmp ult i32 %byte, 32
  %by = and i32 %byte, 31
  %shifted = lshr i32 %x, %by
  %all = select i1 %fits, i32 %shifted, i32 0
  ret i32 %all
}
define internal i32 @arm_ashr(i32 %x, i32 %n) alwaysinline nounwind {
  %byte = and i32 %n, 255
  %fits = icmp ult i32 %byte, 32
  %by = select i1 %fits, i32 %byte, i32 31
  %shifted = ashr i32 %x, %by
  ret i32 %shifted
}
`;

export function armShifts(ir: string): string {
  const changed = ir.replace(
    /= (shl|lshr|ashr)(?: nuw| nsw| exact)* i32 ([^,\n]+), (%[^,\s]+)/g,
    "= call i32 @arm_$1(i32 $2, i32 $3)",
  );
  return changed === ir ? ir : changed + HELPERS;
}
