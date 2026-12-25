#include <globaldefs.h>

struct MenuLayoutWindowEntry_0207f0ac_2 {
    short* unknown_0_;
    char unknown_4_[0xc];
    short unknown_10_;
    unsigned char unknown_12_;
    unsigned char textCount_13_;
    char unknown_14_[4];
};
struct MenuLayoutTextEntry_0207f6ac {
    char unknown_0_[8];
    short unknown_8_;
    short unknown_a_;
    short unknown_c_;
    char unknown_e_[0x22];
};
struct MenuLayoutWindowEntryList_0207f0ac { MenuLayoutWindowEntry_0207f0ac_2* pEntries_0_; short count_4_; };
struct MenuLayoutTextEntryList_0207f524 { MenuLayoutTextEntry_0207f6ac* pEntries_0_; short count_4_; };
struct MenuLayout_0207fdcc_2 {
    void* unknown_0_;
    MenuLayoutTextEntryList_0207f524 unknown_4_;
    MenuLayoutWindowEntryList_0207f0ac unknown_c_;
};
extern "C" MenuLayoutWindowEntry_0207f0ac_2* FindMenuLayoutWindowEntry_0207f0ac(MenuLayoutWindowEntryList_0207f0ac*, int);
extern "C" MenuLayoutTextEntry_0207f6ac* FindMenuLayoutTextEntry_0207f6ac(MenuLayoutTextEntryList_0207f524*, int);
extern "C" int OpenMenuLayoutWindow_020813ec(void*, int);
extern "C" void CloseMenuLayoutWindow_0207fdcc(MenuLayout_0207fdcc_2*, int);

// USA: func_02081224
extern "C" ARM void func_02081224(MenuLayout_0207fdcc_2* arg0, int arg1) {
    int var0[8];
    int var1[8];
    int var2[8];
    MenuLayoutWindowEntry_0207f0ac_2* var3 = FindMenuLayoutWindowEntry_0207f0ac(&arg0->unknown_c_, arg1);
    if (!var3) return;
    OpenMenuLayoutWindow_020813ec(arg0, arg1);
    int var4 = 0;
    int var5 = var3->textCount_13_;
    int var6 = 0;
    for (; var6 < var5; var6++) {
        int var7 = var3->unknown_0_[var6];
        MenuLayoutTextEntry_0207f6ac* var8 = FindMenuLayoutTextEntry_0207f6ac(&arg0->unknown_4_, var7);
        if (var8) {
            var0[var4] = var7;
            var1[var4] = var8->unknown_8_;
            var2[var4] = var8->unknown_c_;
            var4++;
        }
    }
    if (var4 <= 1) return;
    for (int var9 = 0; var9 < var4 - 1; var9++) {
        for (int var10 = var9 + 1; var10 < var4; var10++) {
            if (var1[var10] < var1[var9]) {
                int var11 = var1[var9];
                var1[var9] = var1[var10];
                int var12 = var0[var9];
                int var13 = var2[var9];
                var0[var9] = var0[var10];
                var0[var10] = var12;
                var1[var10] = var11;
                var2[var9] = var2[var10];
                var2[var10] = var13;
            }
        }
    }
    int var14 = 0;
    for (int var15 = 0; var15 < var4; var15++) var14 += var2[var15];
    int var16 = var3->unknown_10_ * 8;
    if (var16 <= var14) return;
    int var17 = var16 - var14;
    int var18 = var17 / (var4 - 1);
    int var19 = var17 % (var4 - 1);
    while (var19 < 12) {
        var19 += var4 - 1;
        var18--;
    }
    int var20 = var19 >> 1;
    for (int var21 = 0; var21 < var4; var21++) {
        MenuLayoutTextEntry_0207f6ac* var22 = FindMenuLayoutTextEntry_0207f6ac(&arg0->unknown_4_, (short)var0[var21]);
        if (var22) {
            var22->unknown_8_ = var20;
            var20 += var18 + var22->unknown_c_;
        }
    }
    CloseMenuLayoutWindow_0207fdcc(arg0, arg1);
}
