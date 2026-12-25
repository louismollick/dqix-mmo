#include <globaldefs.h>
#include "std_library_functions.h"

struct FontGlyph_0204254c { int unknown_0_; signed char width_4_; signed char codeLength_5_0_ : 6; signed char unknown_5_6_ : 2; unsigned char unknown_6_[2]; };
extern "C" FontGlyph_0204254c* FindFontGlyph_0204254c(int, int);
extern "C" int GetFontDefaultWidth_02042648(int);
struct Struct_0204500c_4;
extern "C" void ReleaseMessageTextGlyph_0206b198(Struct_0204500c_4*, unsigned short);
extern char data_020f08dc[];
extern char data_020f0979[];
extern char data_020f097c[];
extern "C" void __clear(void*, int);
struct Struct_0206ad74 {
    unsigned char unknown_0_[0x50];
    char* unknown_50_;
    unsigned char unknown_54_[0x74-0x54];
    int unknown_74_;
    int unknown_78_;
    unsigned char unknown_7c_[8];
    int unknown_84_;
    int unknown_88_;
    unsigned char unknown_8c_[0x912-0x8c];
    unsigned char unknown_912_;
    unsigned char unknown_913_[0x934-0x913];
    short unknown_934_;
    short unknown_936_;
    unsigned char unknown_938_[0x1882-0x938];
    unsigned short unknown_1882_[64];
    char unknown_1902_[64];
    unsigned short unknown_1942_;
    short unknown_1944_;
    short unknown_1946_;
    unsigned char unknown_1948_[0x19c2-0x1948];
    unsigned char unknown_19c2_;
    unsigned char unknown_19c3_;
    unsigned char unknown_19c4_[0x19dc-0x19c4];
    unsigned char unknown_19dc_;
};

// USA: func_0206ad74
extern "C" ARM void func_0206ad74(Struct_0206ad74* arg0) {
    int var0;
    int var1 = 0;
    arg0->unknown_84_ = 0;
    arg0->unknown_88_ = 0;
    arg0->unknown_1944_ = 0;
    arg0->unknown_1942_ = 0;
    arg0->unknown_1946_ = 0;
    unsigned char var2 = arg0->unknown_19c2_;
    int var3 = 1;
    int var4 = 0;
    char var5[64];
    __clear(var5, sizeof(var5));
    unsigned char var6;
    char* var7;
    char* var8 = arg0->unknown_50_;
    char* var9 = strstr(var8, data_020f08dc);
    char* var10 = strstr(var8, data_020f0979);
    char* var11 = strstr(var8, data_020f097c);
    var6 = GetFontDefaultWidth_02042648(arg0->unknown_19dc_);
    if (var9) {
        for (;;) {
            if (var8 == var9) break;
            unsigned short var12;
            memcpy(&var12, var8, 2);
            var4++;
            if ((var12 & 0xff00) == 0xff00) var8++;
            var8++;
        }
        char* var13 = var9 + 2;
        char* var14 = strstr(var13, data_020f08dc);
        if (var14) {
            var1 = var14 - var13;
            memcpy(var5, var13, var1);
            var3 = 0;
            arg0->unknown_19c2_ = var3;
            var7 = var5;
            for (;;) {
                var0 = var6 + 1;
                if (!*var7) break;
                FontGlyph_0204254c* var15 = FindFontGlyph_0204254c((int)var7, arg0->unknown_19dc_);
                if (var15) {
                    arg0->unknown_1942_++;
                    int var16 = var15->width_4_;
                    int var17 = var15->codeLength_5_0_;
                    arg0->unknown_1944_ += var16 + 1;
                    var7 += var17;
                } else {
                    arg0->unknown_1942_++;
                    var7++;
                    arg0->unknown_1944_ += var0;
                }
            }
            arg0->unknown_1946_ = var14 - var9;
            arg0->unknown_1946_ += 3;
            arg0->unknown_1946_ += var4 - 2;
            arg0->unknown_912_ = 4;
            short var18 = 8 - (arg0->unknown_1944_ & 7);
            arg0->unknown_934_ = arg0->unknown_1944_ + 18 + var18;
            arg0->unknown_936_ = 22;
        } else arg0->unknown_19c2_ = var2;
    } else {
        if (var10 || var11) arg0->unknown_912_ = 3;
        else arg0->unknown_1946_ = -1;
    }
    if (!arg0->unknown_19c2_ && var1) var3 = strcmp(arg0->unknown_1902_, var5);
    if (var3) {
        for (int var19 = 0; var19 < arg0->unknown_1942_; var19++) ReleaseMessageTextGlyph_0206b198((Struct_0204500c_4*)arg0, arg0->unknown_1882_[var19]);
        memset(arg0->unknown_1882_, 0xff01, sizeof(arg0->unknown_1882_));
        memset(arg0->unknown_1902_, 0, sizeof(arg0->unknown_1902_));
        memcpy(arg0->unknown_1902_, var5, var1);
        arg0->unknown_19c3_ = 0;
        if (arg0->unknown_1942_) {
            arg0->unknown_84_ = arg0->unknown_1946_;
            arg0->unknown_88_ = arg0->unknown_1942_ + var4 + 3;
        }
    } else if (arg0->unknown_1942_) {
        arg0->unknown_84_ = arg0->unknown_1946_;
        arg0->unknown_88_ = arg0->unknown_1942_ + var4 + 3;
        arg0->unknown_74_ = arg0->unknown_1942_ + var4 + 3;
        arg0->unknown_78_ = arg0->unknown_1942_ + var4 + 3;
        arg0->unknown_1942_++;
        return;
    }
    arg0->unknown_1942_ = 0;
}

