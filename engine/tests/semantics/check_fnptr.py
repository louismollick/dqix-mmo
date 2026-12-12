"""Keep t_fnptr exercising an indirect call even if its results still match."""

from insn import CALL_REG, JUMP_REG, Decoder


def check_fnptr(rc, func):
    insns, _ = rc.discover(func, Decoder(func.module.base, func.module.data))
    # A tail call can use bx instead of blx. The decoder marks bx lr as a
    # return. Clang 23's switches use ldr pc (ARM) or add pc (Thumb).
    if not any(i.flow == CALL_REG or (i.flow == JUMP_REG and i.mn == "bx") for i in insns.values()):
        mode = "Thumb" if func.thumb else "ARM"
        raise SystemExit(f"{mode} t_fnptr has no indirect call or tail call")
