#include <globaldefs.h>
#include <std_library_functions.h>
#include <NitroSDK/BGBases.h>

struct Struct_0204cd60 {
    char unknown_0_[8];
    unsigned char* unknown_8_;
    short unknown_c_[18];
    short unknown_30_[18];
    short unknown_54_[18];
    short unknown_78_[18];
    char unknown_9c_[4];
    int unknown_a0_;
    int unknown_a4_;
    short width_a8_;
    short height_aa_;
    char unknown_ac_[4];
    short unknown_b0_;
    short unknown_b2_;
    char unknown_b4_[2];
    short unknown_b6_;
    char unknown_b8_[2];
    short unknown_ba_;
    short unknown_bc_;
    short unknown_be_;
    char unknown_c0_[5];
    unsigned char flags_c5_;
    unsigned char unknown_c6_;
    unsigned char unknown_c7_;
    char unknown_c8_[0x10];
    unsigned char unknown_d8_0_ : 2;
    unsigned char unknown_d8_2_ : 1;
    unsigned char unknown_d8_3_ : 5;
    char unknown_d9_[2];
    signed char unknown_db_[4];
};

struct Struct_0204cd60_2 {
    int unknown_0_;
    char unknown_4_;
    signed char unknown_5_0_ : 6;
    signed char unknown_5_6_ : 2;
    char unknown_6_[2];
};

extern "C" void* __clear(void* arg0, int arg1);
extern "C" int func_020420e8(char* arg0, int arg1);
extern "C" int FindFontGlyphIndex_020424e4(int text, int font);
extern "C" Struct_0204cd60_2* GetFontGlyph_020425b4(int glyphIndex, int font);
extern "C" int GetFontKerning_020425e4(int previousGlyphIndex, int glyphIndex, int font);
extern "C" void FillTextWindowRect_0204cc68(Struct_0204cd60* textWindow, int colorIndex, short left, short top, short right, short bottom);
extern "C" void FillTextWindowRect_0204f914(Struct_0204cd60* textWindow, int colorIndex, short left, short top, short right, short bottom);
extern "C" void DrawTextWindowCorners_0204ea5c(Struct_0204cd60* textWindow);
extern "C" void DrawTextWindowFrame_0204ecb4(Struct_0204cd60* textWindow, int tileX, int tileY, int width, int height, signed char* margins);
extern "C" int ParseTextTag_0204fc40(void* textWindow, char** readPosition, char* keyword, short* values, int valueCount);
extern "C" void DrawTextWindowHorizontalLine_0204f3bc(Struct_0204cd60* textWindow, int y);
extern "C" void func_0204df9c(Struct_0204cd60* arg0, Struct_0204cd60_2* arg1, int arg2, int arg3, int arg4, int arg5);
extern "C" void func_0204fae8(Struct_0204cd60* arg0);
extern "C" void DrawTextWindowCursorMark_0204fa0c(Struct_0204cd60* textWindow, short x, short y);

extern const unsigned char data_020e7bdc[];
extern char gFontSizeTag_020f0248[];
extern char gXPositionTag_020f024e[];
extern char gYPositionTag_020f0251[];
extern char gXYPositionTag_020f0254[];
extern char gXOffsetTag_020f0258[];
extern char gYOffsetTag_020f025b[];
extern char gXYOffsetTag_020f025e[];
extern char gHorizontalLineTag_020f0262[];
extern char gHorizontalSegmentTag_020f0268[];
extern char gVerticalSegmentTag_020f026f[];
extern char data_020f0276[];
extern char data_020f027c[];
extern char data_020f0283[];
extern char gRedTextColorTag_020f0288[];
extern char gTextColorTag_020f028c[];
extern char gFillRectangleTag_020f0292[];
extern char gBorderWidthTag_020f0298[];
extern char gEntryStartTag_020f029d[];
extern char gEntryEndTag_020f02a0[];
extern char data_020f02a3[];
extern char gFramedEntryTag_020f02aa[];
extern char gCursorEntryTag_020f02b1[];
extern char gUpMarkAboveTag_020f02b9[];
extern char gUpMarkBelowTag_020f02bd[];
extern char gDownMarkAboveTag_020f02c1[];
extern char data_020f02c5[];
extern char gEntryOutlineTag_020f02c9[];
extern char gSquareMarksTag_020f02cf[];
extern char gTitleTag_020f02d4[];
extern char gTitleEndTag_020f02db[];
extern char gSelectedEntryTag_020f02e2[];
extern char gRightAlignTag_020f02e7[];
extern char gRightAlignEndTag_020f02eb[];
extern char data_020f02f1[];

static inline void inline_01ff8b48(Struct_0204cd60* arg0, short arg1, short arg2) {
    arg0->unknown_bc_ = arg1;
    arg0->unknown_be_ = arg2;
}

// USA: func_0204cd60
extern "C" ARM void func_0204cd60(Struct_0204cd60* arg0, char* arg1, short arg2, short arg3) {
    char* var0;
    short var1[8];
    char var2[0x100];
    int var3;
    short var4;
    short var5;
    unsigned char* var6;
    short var7;
    unsigned char* var8;
    short var9;
    Struct_0204cd60_2* var10;
    unsigned char var11;
    int var12;
    int var13;
    short var14;
    short var15;
    short var16;
    short var17, var18, var19, var20, var21, var22;
    int var23;
    int var24, var25, var26, var27;
    int var28;
    short var29, var30, var31, var32;
    int var33;
    short var34;
    short var35;
    int var36;
    int var37, var38, var39, var40;
    int var41;
    short var42, var43, var44, var45;
    short var46, var47, var48, var49;
    unsigned char var50;
    int var51;
    char* var52;

    var52 = arg1;
    if (var52 == 0) return;

    var14 = 0;
    var11 = 0xff;
    arg0->flags_c5_ &= ~2;
    var13 = -1;
    var7 = (arg0->width_a8_ << 3) >> 1;
    var35 = arg0->unknown_b6_;
    var9 = var35 * var7;
    var5 = arg0->unknown_b2_;
    var8 = arg0->unknown_8_;
    var6 = var8 + var5 * var7;
    var15 = var14;
    var16 = var14;
    var17 = var14;
    var18 = var14;
    var19 = var14;
    var20 = var14;
    var21 = var14;
    var22 = var14;
    var28 = var27 = var23 = var26 = var25 = var24 = var13;
    var29 = var14;
    var30 = var14;
    var31 = var14;
    var32 = var14;
    var3 = var13;
    var33 = arg0->unknown_c7_;
    var4 = arg0->unknown_b0_;

    if (arg0->unknown_d8_2_) {
        memcpy(arg0->unknown_8_, (char*)GetSubBG2CharacterBase() + arg0->unknown_a0_, arg0->unknown_a4_);
    } else {
        memset(arg0->unknown_8_, 0, arg0->unknown_a4_);
    }

    if (arg0->flags_c5_ & 4) {
        var36 = 0;
    } else {
        if (!arg0->unknown_d8_2_) {
            short var53 = 0;
            short var54 = 0;
            short var55 = arg0->width_a8_ << 3;
            short var56 = arg0->height_aa_ << 3;
            var54 += arg0->unknown_db_[0];
            var56 -= arg0->unknown_db_[0] + arg0->unknown_db_[1];
            var53 += arg0->unknown_db_[2];
            var55 -= arg0->unknown_db_[2] + arg0->unknown_db_[3];
            FillTextWindowRect_0204f914(arg0, 0x11, var53, var54, var55, var56);
            DrawTextWindowCorners_0204ea5c(arg0);
        }
        var36 = 0x11;
    }

    if (arg2 > 0) {
        short var57 = arg0->width_a8_ << 3;
        short var58 = arg0->height_aa_ << 3;
        FillTextWindowRect_0204cc68(arg0, 3, 0, 0, var57, var58);
        FillTextWindowRect_0204cc68(arg0, var36, (int)arg2, (int)arg2, var57 - arg2, var58 - arg2);
    } else if (!(arg0->flags_c5_ & 0x10)) {
        DrawTextWindowFrame_0204ecb4(arg0, 0, 0, arg0->width_a8_, arg0->height_aa_, arg0->unknown_db_);
    }

    var37 = 0xf0;
    var38 = 0xf;
    var39 = var37;
    var40 = var38;

    while ((var51 = *var52) != 0) {
        int var59 = var52[1];
        if ((var51 == '\\' && var59 == 'n') || (var51 == '\r' && var59 == '\n')) {
            var5 += var35;
            var4 = arg0->unknown_b0_;
            var52 += 2;
            var6 += var9;
            continue;
        }
        if (var51 == '\n') {
            var5 += var35;
            var4 = arg0->unknown_b0_;
            var52 += 1;
            var6 += var9;
            continue;
        }
        if (var51 == '<') {
            var41 = 1;
            var0 = var52 + 1;
            if (ParseTextTag_0204fc40(arg0, &var0, gFontSizeTag_020f0248, var1, 1)) {
                switch (var1[0]) {
                case 8:
                    var33 = 8;
                    var35 = 9;
                    break;
                case 12:
                    var33 = 12;
                    var35 = 13;
                    break;
                default:
                    var33 = 10;
                    var35 = arg0->unknown_b6_;
                    break;
                }
                if (arg0->unknown_ba_ != 0) var35 = arg0->unknown_ba_;
            } else if (ParseTextTag_0204fc40(arg0, &var0, gXPositionTag_020f024e, var1, 1)) {
                var4 = var1[0];
                var11 = 0xff;
            } else if (ParseTextTag_0204fc40(arg0, &var0, gYPositionTag_020f0251, var1, 1)) {
                var5 = var1[0];
                var6 = var8 + var7 * var5;
                var11 = 0xff;
            } else if (ParseTextTag_0204fc40(arg0, &var0, gXYPositionTag_020f0254, var1, 2)) {
                var5 = var1[1];
                var4 = var1[0];
                var6 = var8 + var7 * var5;
                var11 = 0xff;
            } else if (ParseTextTag_0204fc40(arg0, &var0, gXOffsetTag_020f0258, var1, 1)) {
                var4 += var1[0];
                var11 = 0xff;
            } else if (ParseTextTag_0204fc40(arg0, &var0, gYOffsetTag_020f025b, var1, 1)) {
                var6 += var7 * var1[0];
                var5 += var1[0];
                var11 = 0xff;
            } else if (ParseTextTag_0204fc40(arg0, &var0, gXYOffsetTag_020f025e, var1, 2)) {
                var4 += var1[0];
                var5 += var1[1];
                var6 += var7 * var1[1];
                var11 = 0xff;
            } else if (ParseTextTag_0204fc40(arg0, &var0, gHorizontalLineTag_020f0262, var1, 1)) {
                DrawTextWindowHorizontalLine_0204f3bc(arg0, var1[0]);
            } else if (ParseTextTag_0204fc40(arg0, &var0, gHorizontalSegmentTag_020f0268, var1, 4)) {
                FillTextWindowRect_0204cc68(arg0, (unsigned char)var1[0], var1[1], var1[3], var1[2], var1[3] + 1);
            } else if (ParseTextTag_0204fc40(arg0, &var0, gVerticalSegmentTag_020f026f, var1, 4)) {
                FillTextWindowRect_0204cc68(arg0, (unsigned char)var1[0], var1[1], var1[2], var1[1] + 1, var1[3]);
            } else if (ParseTextTag_0204fc40(arg0, &var0, data_020f0276, var1, 0)) {
                var37 = 0xf0;
                var38 = 0xf;
            } else if (ParseTextTag_0204fc40(arg0, &var0, data_020f027c, var1, 0)) {
                var37 = 0xd0;
                var38 = 0xd;
            } else if (ParseTextTag_0204fc40(arg0, &var0, data_020f0283, var1, 0)) {
                var37 = 0xb0;
                var38 = 0xb;
            } else if (ParseTextTag_0204fc40(arg0, &var0, gRedTextColorTag_020f0288, var1, 0)) {
                var37 = 0x90;
                var38 = 0x9;
            } else if (ParseTextTag_0204fc40(arg0, &var0, gTextColorTag_020f028c, var1, 1)) {
                var1[0] &= 0xf;
                var37 = (unsigned char)(var1[0] << 4);
                var38 = (unsigned char)var1[0];
            } else if (ParseTextTag_0204fc40(arg0, &var0, gFillRectangleTag_020f0292, var1, 5)) {
                FillTextWindowRect_0204cc68(arg0, (unsigned char)var1[0], var1[1], var1[2], var1[1] + var1[3], var1[2] + var1[4]);
            } else if (ParseTextTag_0204fc40(arg0, &var0, gBorderWidthTag_020f0298, var1, 1)) {
            } else if (ParseTextTag_0204fc40(arg0, &var0, gEntryStartTag_020f029d, var1, 1)) {
                var3 = var1[0];
                if (var3 >= 0 && var3 < 18) {
                    arg0->unknown_c_[var3] = var4;
                    arg0->unknown_30_[var3] = var5;
                }
                if (var3 >= 0 && var3 == var13) {
                    var39 = var37;
                    var40 = var38;
                    var37 = 0xe0;
                    var38 = 0xe;
                } else if (var3 >= 0 && var3 == var28) {
                    var39 = var37;
                    var40 = var38;
                    var37 = 0x50;
                    var38 = 0x5;
                }
            } else if (ParseTextTag_0204fc40(arg0, &var0, gEntryEndTag_020f02a0, var1, 0)) {
                if (var3 >= 0) {
                    if (var3 == var13 || var3 == var28) {
                        var37 = var39;
                        var38 = var40;
                    }
                }
                if (var3 >= 0 && var3 < 18) {
                    arg0->unknown_54_[var3] = var4 - arg0->unknown_c_[var3];
                    arg0->unknown_78_[var3] = var33 + (var5 - arg0->unknown_30_[var3]) + 1;
                    if (arg0->unknown_54_[var3] < 4) arg0->unknown_54_[var3] = 4;
                }
                if (var28 >= 0 && var3 == var28) {
                    if (!(arg0->flags_c5_ & 0x10) && (var24 >= 0 || var25 >= 0 || var26 >= 0 || var27 >= 0)) {
                        arg0->unknown_c_[var3] -= var29 + arg0->unknown_c6_;
                        arg0->unknown_30_[var3] -= var30;
                        arg0->unknown_54_[var3] += var29 + var31;
                        arg0->unknown_78_[var3] += var30 + var32;
                    }
                    arg0->flags_c5_ |= 2;
                }
                if (!(arg0->flags_c5_ & 0x10) && var17 != 0) {
                    arg0->unknown_54_[var3] = var18;
                    var42 = arg0->unknown_c_[var3];
                    var43 = arg0->unknown_54_[var3];
                    var44 = arg0->unknown_30_[var3];
                    var45 = arg0->unknown_78_[var3];
                    var46 = var42 - var19;
                    var47 = var21 + (var42 + var43);
                    var48 = var44 - var20;
                    var49 = var22 + (var44 + var45);
                    FillTextWindowRect_0204cc68(arg0, 3, var46 + 1, var48, var47 - 1, var48 + 1);
                    FillTextWindowRect_0204cc68(arg0, 3, var46 + 1, var49 - 1, var47 - 1, var49);
                    FillTextWindowRect_0204cc68(arg0, 3, var46, var48 + 1, var46 + 1, var49 - 1);
                    FillTextWindowRect_0204cc68(arg0, 3, var47 - 1, var48 + 1, var47, var49 - 1);
                }
                var3 = -1;
            } else if (ParseTextTag_0204fc40(arg0, &var0, data_020f02a3, var1, 2)) {
            } else if (ParseTextTag_0204fc40(arg0, &var0, gFramedEntryTag_020f02aa, var1, 5)) {
                var28 = var1[0];
                var29 = var1[1];
                var30 = var1[2];
                var31 = var1[3];
                var32 = var1[4];
            } else if (ParseTextTag_0204fc40(arg0, &var0, gCursorEntryTag_020f02b1, var1, 1)) {
                var23 = var1[0];
            } else if (ParseTextTag_0204fc40(arg0, &var0, gUpMarkAboveTag_020f02b9, var1, 3)) {
                var24 = (signed char)var1[0];
            } else if (ParseTextTag_0204fc40(arg0, &var0, gUpMarkBelowTag_020f02bd, var1, 3)) {
                var25 = (signed char)var1[0];
            } else if (ParseTextTag_0204fc40(arg0, &var0, gDownMarkAboveTag_020f02c1, var1, 3)) {
                var26 = (signed char)var1[0];
            } else if (ParseTextTag_0204fc40(arg0, &var0, data_020f02c5, var1, 3)) {
                var27 = (signed char)var1[0];
            } else if (ParseTextTag_0204fc40(arg0, &var0, gEntryOutlineTag_020f02c9, var1, 5)) {
                var17 = 1;
                var18 = var1[0];
                var19 = var1[1];
                var20 = var1[2];
                var21 = var1[3];
                var22 = var1[4];
                if (var18 == 0) var17 = 0;
            } else if (ParseTextTag_0204fc40(arg0, &var0, gSquareMarksTag_020f02cf, var1, 2)) {
                var15 = var1[0];
                var16 = var1[1];
            } else if (ParseTextTag_0204fc40(arg0, &var0, gTitleTag_020f02d4, var1, 1)) {
                var14 = 1;
                DrawTextWindowHorizontalLine_0204f3bc(arg0, var1[0]);
                var6 = var8 + arg0->unknown_b2_ * var7;
                var5 = (var1[0] - 10) >> 1;
            } else if (ParseTextTag_0204fc40(arg0, &var0, gTitleEndTag_020f02db, var1, 0)) {
                if (var14 != 0) {
                    var5 = arg0->unknown_b2_;
                    var4 = arg0->unknown_b0_;
                    var6 = var8 + var5 * var7;
                    var14 = 0;
                }
            } else if (ParseTextTag_0204fc40(arg0, &var0, gSelectedEntryTag_020f02e2, var1, 1)) {
                var13 = var1[0];
            } else if (ParseTextTag_0204fc40(arg0, &var0, gRightAlignTag_020f02e7, var1, 1)) {
                var4 = var1[0];
                var11 = 0xff;
                var34 = var4;
                __clear(var2, 0x100);
                char* var60 = var0;
                char* var61 = strstr(var60, gRightAlignEndTag_020f02eb);
                if (var61 != 0) {
                    int var62 = var61 - var60;
                    if (var62 < 0x100) {
                        memcpy(var2, var60, var62);
                        var4 -= func_020420e8(var2, arg3);
                    }
                }
            } else if (ParseTextTag_0204fc40(arg0, &var0, data_020f02f1, var1, 0)) {
                var4 = var34;
                var11 = 0xff;
            } else {
                var41 = 0;
            }
            if (var41) {
                var52 = var0;
                continue;
            }
        }
        var50 = data_020e7bdc[arg3] + 1;
        int var63 = FindFontGlyphIndex_020424e4((int)var52, arg3);
        if (var63 >= 0) {
            var12 = var63 & 0xff;
            var10 = GetFontGlyph_020425b4(var63, arg3);
            var4 += GetFontKerning_020425e4(var11, var12, arg3);
            func_0204df9c(arg0, var10, var4, var5, var38, arg3);
            var11 = var12;
            var50 = (unsigned char)(var10->unknown_4_ + 1);
            var52 += var10->unknown_5_0_;
        } else {
            if (var51 != ' ') {
                func_0204df9c(arg0, GetFontGlyph_020425b4(0, arg3), var4, var5, var38, arg3);
            }
            var52++;
        }
        var4 += var50;
    }

    { int var64 = 0; if (var64) func_0204fae8((Struct_0204cd60*)var6); }
    if (arg0->flags_c5_ & 8) func_0204fae8(arg0);
    if (!(arg0->flags_c5_ & 0x10)) {
        if (var28 >= 0) arg0->flags_c5_ |= 2;
        if (var23 >= 0) {
            short var65 = arg0->unknown_c_[var23] - 8;
            short var66 = arg0->unknown_30_[var23] - 1;
            arg0->unknown_bc_ = var65;
            arg0->unknown_be_ = var66;
            DrawTextWindowCursorMark_0204fa0c(arg0, var65, var66);
        }
    }
    if (var15 > 0 && var16 > 0) {
        short var67 = var5 + var33;
        short var68 = (short)(arg0->width_a8_ << 3) - (var16 * 2 + 2);
        short var69 = var67 - var16;
        short var70;
        for (var70 = 0; var70 < var15; var70++) {
            FillTextWindowRect_0204cc68(arg0, 0xf, var68, var69, var68 + var16, var69 + var16);
            var68 -= var16 * 2;
        }
    }
}
