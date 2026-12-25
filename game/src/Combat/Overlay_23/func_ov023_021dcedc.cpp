#include "host.h"
#include <globaldefs.h>

#include "NitroSDK/Cache.h"
#include "NitroSDK/LoadToVRAM.h"

struct Struct_ov023_021dcedc {
    unsigned char unknown1_0_[0x77c];
    signed char unknown_77c_;
    signed char unknown_77d_;
    unsigned char unknown_77e_[6];
    const char* unknown_784_[3];
    unsigned char unknown_790_[3];
    unsigned char unknown_793_[3];
    unsigned char unknown_796_[3];
    unsigned char unknown_799_;
};
struct Struct_ov023_021ff9e0_7 { int unknown_0_; int unknown1_4_; int unknown_8_; int unknown_c_; };
enum { Enum_ov023_021dcedc_0_2 = 0, Enum_ov023_021dcedc_192 = 0xc0, Enum_ov023_021dcedc_200 = 0xc8,
       Enum_ov023_021dcedc_64 = 0x40, Enum_ov023_021dcedc_192_2 = 0xc0, Enum_ov023_021dcedc_200_2 = 0xc8,
       Enum_ov023_021dcedc_0 = 0 };
extern Struct_ov023_021ff9e0_7 data_ov023_021ff9e0;
extern char gTimesSignText_ov023_021fdb2d[];
extern char gTwoDigitDecimalFormat_ov023_021fdb31[];
extern char gThreeDigitDecimalFormat_ov023_021fdb35[];
extern char data_ov023_021fdb39[];
extern char gDecimalFormat_ov023_021fdb3b[];
extern char data_ov023_021fdb3e[];
extern "C" void* GetMessageWindow_020421a0();
extern "C" int sprintf(char*, const char*, ...);
extern "C" void CopyCapitalizedText_0206819c(const char*, char*, int);
extern "C" void func_02046608(void*, int, const char*, char*, int, int, unsigned char);
extern "C" void func_0204f41c(void*, short, short, const char*, int, int, short*, short*, int);
static inline void inline_ov023_021dcedc(void* arg0, short arg1, short arg2, const char* arg3, int arg4, int arg5) {
    short var0;
    short var1;
    func_0204f41c(arg0, arg1, arg2, arg3, arg4, arg5, &var1, &var0, 0);
}

// USA: func_ov023_021dcedc
extern "C" ARM void func_ov023_021dcedc(Struct_ov023_021dcedc* arg0, void* arg1) {
    if (!data_ov023_021ff9e0.unknown1_4_) return;
    if (arg0->unknown_77c_ == 0) {
        unsigned short var0 = 0x110f;
        unsigned int var1 = data_ov023_021ff9e0.unknown_c_ * 32;
        CleanInvalidateCacheRange((const void*)(&var0), 2);
        host_tile_run(&var0, 1, var0, false);
        LoadToMainBGStandardPalette(&var0, var1 + 0x12, 2);
    }
    char var2[64] = {};
    void* var3 = GetMessageWindow_020421a0();
    for (int var4 = 0; var4 < 3; var4++) {
        const char* var5 = arg0->unknown_784_[var4];
        if (!var5) continue;
        unsigned char var6 = arg0->unknown_799_ * arg0->unknown_790_[var4];
        unsigned char var7 = arg0->unknown_793_[var4];
        unsigned char var8 = arg0->unknown_796_[var4];
        int var9 = 15;
        if (var6 > var7) var9 = 9;
        if (!var6) continue;
        if (arg0->unknown_77d_ == 1) {
            short var10 = var4 * 14 + 7;
            char var12[256] = {};
            char var13[256] = {};
            CopyCapitalizedText_0206819c(var5, var12, 0);
            func_02046608(var3, 10, var12, var13, 0x400, 0, 0);
            inline_ov023_021dcedc(arg1, Enum_ov023_021dcedc_0_2, var10, var13, 10, var9);
            sprintf(var2, gTimesSignText_ov023_021fdb2d);
            inline_ov023_021dcedc(arg1, 0x72, var10, var2, 8, var9);
            sprintf(var2, gTwoDigitDecimalFormat_ov023_021fdb31, var6);
            inline_ov023_021dcedc(arg1, 0x7d, var10, var2, 8, var9);
            sprintf(var2, gThreeDigitDecimalFormat_ov023_021fdb35, var7);
            inline_ov023_021dcedc(arg1, 0xa1, var10, var2, 8, var9);
            sprintf(var2, data_ov023_021fdb39);
            inline_ov023_021dcedc(arg1, Enum_ov023_021dcedc_192, var10, var2, 10, var9);
            sprintf(var2, gDecimalFormat_ov023_021fdb3b, var8);
            inline_ov023_021dcedc(arg1, 0xc3, var10, var2, 8, var9);
            sprintf(var2, data_ov023_021fdb3e);
            inline_ov023_021dcedc(arg1, Enum_ov023_021dcedc_200, var10, var2, 10, var9);
        } else {
            short var14 = var4 * 14;
            char var16[256] = {};
            char var17[256] = {};
            CopyCapitalizedText_0206819c(var5, var16, 0);
            func_02046608(var3, 10, var16, var17, 0x400, 0, 0);
            inline_ov023_021dcedc(arg1, Enum_ov023_021dcedc_64, var14, var17, 10, var9);
            sprintf(var2, gTimesSignText_ov023_021fdb2d);
            inline_ov023_021dcedc(arg1, Enum_ov023_021dcedc_192_2, var14, var2, 8, var9);
            sprintf(var2, gTwoDigitDecimalFormat_ov023_021fdb31, var6);
            inline_ov023_021dcedc(arg1, Enum_ov023_021dcedc_200_2, var14, var2, 8, var9);
        }
    }
}
