#include <globaldefs.h>

struct Struct_ov025_021e120c {
    unsigned char adjacentCells_0_[6];
};

extern "C" void GetAdjacentCells_ov000_0216f82c(Struct_ov025_021e120c* outAdjacentCells, const int* cell);

static inline int inline_ov025_021e120c(unsigned char* arg0, unsigned int arg1) {
    return arg0[arg1] >= 0xf2 ? 1 : 0;
}

static inline void inline_ov025_021e120c_2(unsigned char* arg0, unsigned int arg1, unsigned char arg2) {
    if (arg1 < 0x51) {
        arg0[arg1] = arg2;
    }
}

// USA: func_ov025_021e120c
extern "C" ARM void func_ov025_021e120c(unsigned char* arg0, int arg1, unsigned char arg2, unsigned char arg3, unsigned char arg4) {
    if (arg3 != 0) {
        arg3--;
    }
    if (arg3 == 0) {
        arg4++;
    }
    Struct_ov025_021e120c var0;
    Struct_ov025_021e120c var1;
    int var2;
    var2 = arg1;
    GetAdjacentCells_ov000_0216f82c(&var1, &var2);
    var0 = var1;
    for (int var3 = 0; var3 < 6; var3++) {
        unsigned char var4 = var0.adjacentCells_0_[var3];
        if (var4 >= 0x51) {
            continue;
        }
        if (arg3 == 0 && inline_ov025_021e120c(arg0, var4)) {
            continue;
        }
        if (arg4 < arg2) {
            func_ov025_021e120c(arg0, var4, arg2, arg3, arg4);
        }
        unsigned char var5 = arg0[var4];
        if (arg4 >= var5 && var5 != 0) {
            continue;
        }
        if (arg3 != 0) {
            continue;
        }
        inline_ov025_021e120c_2(arg0, var4, arg4);
    }
}
