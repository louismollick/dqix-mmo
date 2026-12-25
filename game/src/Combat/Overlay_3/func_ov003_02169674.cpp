#include <globaldefs.h>

struct Struct_ov003_02169674 {
    short originX_0_;
    short originY_2_;
    signed char entryCount_4_;
    char unknown_5_;
    short* pEntryXs_8_;
    short* pEntryYs_c_;
    short* pEntryWidths_10_;
    short* pEntryHeights_14_;
};

// USA: func_ov003_02169674
extern "C" ARM int func_ov003_02169674(int arg0, int arg1, int arg2, Struct_ov003_02169674* arg3) {
    int var0 = arg1 - arg3->originX_0_;
    int var1 = arg2 - arg3->originY_2_;
    short* var2 = arg3->pEntryXs_8_;
    short* var3 = arg3->pEntryYs_c_;
    short* var4 = arg3->pEntryWidths_10_;
    short* var5 = arg3->pEntryHeights_14_;
    int var6 = arg3->entryCount_4_;
    for (int var7 = 0; var7 < var6; var7++) {
        int var8 = var2[var7] + var4[var7];
        int var9 = var3[var7] + var5[var7];
        if (var0 < var2[var7]) continue;
        if (var0 > var8) continue;
        if (var1 < var3[var7]) continue;
        if (var1 <= var9) return var7;
    }
    return -1;
}
