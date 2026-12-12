typedef u32 (*op_fn)(u32, u32, u32, u32);
T u32 t_fnptr(u32 a, u32 b, u32 c, u32 d) {
    /* Clang 23 can turn a constant table into a switch of direct calls.
     * Read the selected pointer at runtime so we test indirect dispatch. */
    static const volatile op_fn ops[4] = { t_add, t_logic, t_switch, t_minmax };
    return ops[a & 3](b, c, d, a);
}
