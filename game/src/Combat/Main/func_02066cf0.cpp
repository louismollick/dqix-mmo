#include <globaldefs.h>
#include "Graphics/VRAMStaging.h"

#if defined(jpn)
struct Struct_02066cf0_2 {
    char unknown_0_[0xc];
    int unknown_c_;
    int unknown_10_;
    int unknown_14_;
    signed char pGlyph_18_[2];
    char unknown_1a_[2];
};

struct Struct_02066cf0_3 {
    int unknown_0_;
    void* unknown_4_;
    int unknown_8_;
    unsigned int unknown_c_;
    unsigned int unknown_10_;
    char unknown_14_[4];
    unsigned short* unknown_18_;
    char unknown_1c_[4];
    int unknown_20_;
    int unknown_24_;
    char unknown_28_[0x10];
    int pCanvasWindow_38_;
    char unknown_3c_[4];
    unsigned int drawnCodeCount_40_;
    unsigned int unknown_44_;
    char unknown_48_[0x868 - 0x48];
    int unknown_868_;
    char unknown_86c_[0x880 - 0x86c];
    int unknown_880_;
    char unknown_884_[4];
    Struct_02066cf0_2 unknown_888_[128];
    char unknown_1688_[0x1718 - 0x1688];
    char unknown_1718_[0x10];
    int unknown_1728_;
    int unknown_172c_;
    int unknown_1730_;
    int unknown_1734_;
    int unknown_1738_;
    char unknown_173c_[0x174c - 0x173c];
    unsigned short unknown_174c_;
    char unknown_174e_[0x1772 - 0x174e];
    unsigned short unknown_1772_;
    short unknown_1774_;
    char unknown_1776_[0x1789 - 0x1776];
    unsigned char unknown_1789_;
    char unknown_178a_[0x17e1 - 0x178a];
    unsigned char unknown_17e1_;
    char unknown_17e2_[0x17e8 - 0x17e2];
    unsigned char unknown_17e8_;
    unsigned char unknown_17e9_;
    char unknown_17ea_[0x17f4 - 0x17ea];
    unsigned char unknown_17f4_;
    char unknown_17f5_;
    unsigned char unknown_17f6_;
    char unknown_17f7_[0x17fc - 0x17f7];
    unsigned char unknown_17fc_;
    unsigned char unknown_17fd_;
    char unknown_17fe_;
    unsigned char unknown_17ff_0_ : 1;
    unsigned char unknown_17ff_1_ : 7;
    char unknown_1800_[4];
    char unknown_1804_[0x1c4c - 0x1804];
    void* unknown_1c4c_;
};

struct Struct_0205ce28_2;
extern "C" void GetMessageWindowShakeOffset_0206b804(char* messageWindow, int* offsetX, int* offsetY);
extern "C" int func_0205ce28(struct Struct_0205ce28_2* arg0);
struct Struct_0202f6a4;
extern "C" void OpenWindowFrame_0202f6a4(struct Struct_0202f6a4* frame);
extern "C" void UpdateWindowFrame_0202f380(void* frame, int ticks);
struct Struct_02066a6c_2;
extern "C" void GetWindowFramePosition_02066cc0(struct Struct_02066a6c_2* frame, short* x, short* y);
struct Struct_02042b98_3;
extern "C" void SetWindowFramePosition_02042c24(struct Struct_02042b98_3* frame, int x, int y);
extern "C" void DrawWindowFrame_0202f404(void* frame, int isBorderDrawn, int arg2);
extern "C" void func_020e2310(char* arg0, int arg1, int arg2, int arg3, int arg4, unsigned char arg5, unsigned char arg6);
extern "C" void DrawMessageWindowChoiceList_02044530(char* window, int isTextWindowPass);

extern "C" void ColorEffect_ConfigureAlphaBlend(unsigned int* out, unsigned char a, unsigned char b, int c, int d);
extern "C" void* __clear(void* arg0, int arg1);
extern "C" void func_02066a6c(void* arg0, int arg1);
extern "C" void DrawCanvasFrame_020e2110(void* canvasWindow);
extern "C" void func_020675fc(void* arg0);
extern "C" int func_02069408(Struct_02066cf0_3* arg0, unsigned short arg1);
extern "C" int func_02069430(Struct_02066cf0_3* arg0, unsigned short arg1);
extern "C" void func_0206cf44(Struct_02066cf0_3* arg0);
extern "C" void func_02044f5c(Struct_02066cf0_3* arg0, int* arg1, int* arg2);
extern "C" int func_02067ea0(Struct_02066cf0_3* arg0, int arg1, int arg2, unsigned short* arg3, unsigned short* arg4, int arg5, int arg6);
extern "C" void func_02066934(Struct_02066cf0_3* arg0, int arg1, Struct_02066cf0_2* arg2, short arg3, short arg4, int arg5);
extern "C" void func_02066794(void* arg0, int arg1, int arg2, Struct_02066cf0_2* arg3, short arg4, short arg5, int arg6);
extern "C" void DrawGlyphQuad_020417b0(Struct_02066cf0_2* glyphSlot, unsigned short textColor, void* textBounds, int textAlpha);
extern "C" void func_0204459c(void* arg0, int arg1);
extern "C" void func_020653e4(int arg0, int arg1);
extern int gMessageGlyphPaletteAddress_021077fc;

extern "C" ARM void DrawMessageWindowContents_02066cf0(Struct_02066cf0_3* window, int isTextWindowPass) {
    unsigned short var0;
    int var1;
    int var2;
    int var3;
    unsigned int var4;

    if (window->unknown_17fd_) return;

    int var5, var6;
    GetMessageWindowShakeOffset_0206b804((char*)window, &var5, &var6);

    if ((window->unknown_868_ && window->unknown_17e1_) || window->unknown_17fc_) {
        if (window->unknown_17fc_) {
            if (func_0205ce28((Struct_0205ce28_2*)window->unknown_1804_)) {
                OpenWindowFrame_0202f6a4((Struct_0202f6a4*)window->unknown_1804_);
                UpdateWindowFrame_0202f380(window->unknown_1804_, 1);
            }
        }

        if (window->unknown_868_ && window->unknown_17e1_) {
            func_02066a6c(window, isTextWindowPass);
        }

        short var7, var8;
        GetWindowFramePosition_02066cc0((Struct_02066a6c_2*)window->unknown_1804_, &var7, &var8);
        SetWindowFramePosition_02042c24((Struct_02042b98_3*)window->unknown_1804_, (short)(var7 + var5), (short)(var8 + var6));

        if (isTextWindowPass == 0) {
            if (window->unknown_4_) {
                DrawCanvasFrame_020e2110(window->unknown_4_);
            } else {
                DrawWindowFrame_0202f404(window->unknown_1804_, 1, 1);
            }
        }

        SetWindowFramePosition_02042c24((Struct_02042b98_3*)window->unknown_1804_, var7, var8);
    }

    if (!window->unknown_868_) return;
    func_020675fc(window);

    void* var9 = 0;
    Struct_02066cf0_2* var10;
    if (window->unknown_17e9_ == 1) {
        var9 = window->unknown_1718_;
    }

    if (!window->unknown_20_ | !window->unknown_24_) return;
    if (!window->pCanvasWindow_38_) return;

    DrawMessageWindowChoiceList_02044530((char*)window, isTextWindowPass);

    int var11[16];
    int var12[16];
    var1 = 0;
    __clear(var11, sizeof(var11));
    __clear(var12, sizeof(var12));

    int var13 = 0x1f;
    int var14 = 0;
    int var15 = 0x1f;
    if (window->unknown_1789_ & 4) {
        var15 = window->unknown_880_ >> 16;
        if (isTextWindowPass != 0) {
            var15 &= 0x1f;
            if (var15 != 0) {
                var13 = 0xf - (var15 >> 1);
            }
            ColorEffect_ConfigureAlphaBlend((unsigned int*)0x04000050, 8, 1, var15, var13);
        }
    }

    if (window->unknown_17f6_) {
        if (!func_02069408(window, window->unknown_18_[window->unknown_44_])) return;
    }

    if (window->unknown_1789_ & 0x40) {
        func_0206cf44(window);
    }

    if (window->unknown_17e8_) {
        func_02044f5c(window, var11, var12);
        for (int var16 = 0; var16 < 0x10; var16++) {
            var12[var16] = window->unknown_172c_;
        }
    } else {
        if (window->unknown_1774_ < 0) var14 = 10;
        for (int var17 = 0; var17 < 0x10; var17++) {
            var11[var17] = window->unknown_1728_;
            var12[var17] = window->unknown_172c_;
        }
    }

    unsigned int var18 = window->unknown_44_;
    var4 = window->drawnCodeCount_40_;
    if (window->unknown_17f4_ && window->unknown_1774_ >= 0 && var4 < window->unknown_1772_) var4 = window->unknown_1774_;

    unsigned char var19 = 1;
    int var20, var21;
    unsigned short* var22 = 0;
    unsigned short* var23 = 0;
    var3 = var12[0] - window->unknown_1738_;
    var2 = var11[0];

    for (; var4 < var18; var4++) {
        var0 = window->unknown_18_[var4];

        if (func_02069430(window, var0)) {
            if (func_02069408(window, var0)) {
                break;
            }
            if (var0 == 0xff18) {
                var1++;
                var2 = var11[var1];
                var3 += window->unknown_1734_;
                var19 = 1;
            } else if (var0 == 0xff1a) {
                if (var19) var2 += window->unknown_1730_;
                else var2 += window->unknown_8_;
            } else if (var0 == 0xff1b) {
                var2 += window->unknown_1730_ >> 1;
            } else if (var0 == 0xff1c || var0 == 0xff1f || var0 == 0xff20 || var0 == 0xff21) {
            } else if (var0 == 0xff36) {
                var21 = var3;
                var20 = var2 + var14;
                var22 = &window->unknown_18_[var4];
            } else if (var0 == 0xff37) {
                var23 = &window->unknown_18_[var4];
            } else if (var0 == 0xff19) {
                var2 += window->unknown_1730_;
            } else if (var0 == 0xff22) {
                var4++;
                var2 = var11[var1] + window->unknown_18_[var4];
            } else if (var0 == 0xff23) {
                var4++;
                var3 = var12[var1] + window->unknown_18_[var4];
            } else if (var0 == 0xff24) {
                var2 = var11[var1] + window->unknown_18_[var4 + 1];
                var4 += 2;
                var3 = var12[var1] + window->unknown_18_[var4];
            } else if (var0 == 0xff25) {
                var4++;
                var2 += window->unknown_18_[var4];
            } else if (var0 == 0xff26) {
                var4++;
                var3 += window->unknown_18_[var4];
            } else if (var0 == 0xff27) {
                var2 += window->unknown_18_[var4 + 1];
                var4 += 2;
                var3 += window->unknown_18_[var4];
            }
            continue;
        }

        var10 = &window->unknown_888_[var0];
        var19 = 0;
        if (var22 && var23) {
            var4 += func_02067ea0(window, var20, var21, var22, var23, var15, isTextWindowPass);
            var22 = 0;
            var23 = 0;
            continue;
        }

        int var24 = var2 + var14;
        if (isTextWindowPass != 0) {
            if (window->unknown_c_ <= var4) {
                func_02066934(window, window->unknown_0_, var10, (short)var24, (short)(var3 + 2), 0xf);
            }
        } else if (window->unknown_17ff_0_) {
            if (window->unknown_10_ != window->unknown_44_) {
                void* var25 = AllocateVRAMStagingMemory(0x3000);
                if (var25 != 0) {
                    int var26 = (int)(((unsigned int)*(int*)((char*)window->unknown_1c4c_ + 0x50) << 16) >> 13);
                    func_02066794(var25, 0x100, 0x60, var10, (short)var24, (short)(var3 - 0x74), 0xf);
                    StageMemoryToVRAM(VRAMSubregion_TextureImage, var25, var26 + 0x700, 0x3000, true, false);
                    FreeVRAMStagingMemory(var25);
                }
            }
        } else if (window->unknown_4_) {
            char var27[3] = {0};
            var27[0] = var10->pGlyph_18_[0];
            var27[1] = var10->pGlyph_18_[1];
            func_020e2310((char*)window->unknown_4_, 0, var24, var3 - 0x74, (int)var27, 0xc, 0xf);
        } else {
            var10->unknown_c_ = var24;
            var10->unknown_10_ = var3;
            var10->unknown_14_ = 0;
            DrawGlyphQuad_020417b0(var10, window->unknown_174c_, var9, var15);
        }

        var2 += window->unknown_1730_;
    }

    func_0204459c(window, isTextWindowPass);
    window->unknown_c_ = var18;

    if (!window->unknown_17ff_0_) return;
    void* var28 = window->unknown_1c4c_;
    if (!var28) return;

    unsigned int var29 = (unsigned int)(*(int*)((char*)var28 + 0x50) << 16) >> 13;

    *(volatile unsigned int*)0x04000444 = 0;
    *(volatile unsigned int*)0x04000470 = 0;
    *(volatile unsigned int*)0x04000470 = 0x74000;
    *(volatile unsigned int*)0x04000470 = 0x400000;
    *(volatile unsigned int*)0x0400046c = 0x1000;
    *(volatile unsigned int*)0x0400046c = 0x1000;
    *(volatile unsigned int*)0x0400046c = 0x1000;

    *(volatile unsigned int*)0x04000444 = 0;
    *(volatile unsigned int*)0x04000470 = 0;
    *(volatile unsigned int*)0x04000470 = 0x80000;
    *(volatile unsigned int*)0x04000470 = 0;
    *(volatile unsigned int*)0x0400046c = 0x1000;
    *(volatile unsigned int*)0x0400046c = 0xfffff000;
    *(volatile unsigned int*)0x0400046c = 0x1000;

    *(volatile unsigned int*)0x04000444 = 0;
    *(volatile unsigned int*)0x040004c0 = 0x7fffffff;
    *(volatile unsigned int*)0x040004c4 = 0x4210;
    *(volatile unsigned int*)0x040004a8 = 0x6e500000u | ((var29 + 0x700) >> 3);
    *(volatile unsigned int*)0x040004ac = (unsigned int)gMessageGlyphPaletteAddress_021077fc >> 4;
    *(volatile unsigned int*)0x040004a4 = 0x3e1f00c0;

    *(volatile unsigned int*)0x0400046c = 0x100000;
    *(volatile unsigned int*)0x0400046c = 0x80000;
    *(volatile unsigned int*)0x0400046c = 0x1000;

    *(volatile unsigned int*)0x04000500 = 1;
    *(volatile unsigned int*)0x04000480 = 0x7fff;

    int var30 = 0x80;
    float var31 = 0.0f;
    int var32 = (int)(var30 * var31);
    float var33 = 1.0f - var31;
    var32 = var32 << 12;
    func_020653e4(0, var32);

    unsigned int var34 = ((unsigned int)(unsigned short)(int)(4096.0f * var33)) << 16;
    *(volatile unsigned int*)0x0400048c = var34;
    *(volatile unsigned int*)0x0400048c = 0;
    func_020653e4(0x100000, var32);

    unsigned int var35 = ((unsigned int)(unsigned short)(int)(4096.0f * var33)) << 16;
    var35 |= 0x1000;
    *(volatile unsigned int*)0x0400048c = var35;
    *(volatile unsigned int*)0x0400048c = 0;
    func_020653e4(0x100000, 0x80000);

    *(volatile unsigned int*)0x0400048c = 0x1000;
    *(volatile unsigned int*)0x0400048c = 0;
    func_020653e4(0, 0x80000);

    *(volatile unsigned int*)0x0400048c = 0;
    *(volatile unsigned int*)0x0400048c = 0;
    *(volatile unsigned int*)0x04000504 = 0;
    *(volatile unsigned int*)0x04000448 = 1;
    *(volatile unsigned int*)0x04000448 = 1;
    *(volatile unsigned int*)0x04000448 = 1;
}
#else
struct Struct_0205ce28_2;
extern "C" void GetMessageWindowShakeOffset_0206b804(char* messageWindow, int* offsetX, int* offsetY);
extern "C" int func_0205ce28(struct Struct_0205ce28_2* arg0);
struct Struct_0202f6a4;
extern "C" void OpenWindowFrame_0202f6a4(struct Struct_0202f6a4* frame);
extern "C" void UpdateWindowFrame_0202f380(void* frame, int ticks);
struct Struct_02066a6c_2;
extern "C" void GetWindowFramePosition_02066cc0(struct Struct_02066a6c_2* frame, short* x, short* y);
struct Struct_02042b98_3;
extern "C" void SetWindowFramePosition_02042c24(struct Struct_02042b98_3* frame, int x, int y);
extern "C" void DrawWindowFrame_0202f404(void* frame, int isBorderDrawn, int arg2);
extern "C" bool func_02067a9c(void* arg0, void* arg1);
extern "C" void func_0206b6b8(unsigned char* arg0);
extern "C" int GetFontDefaultWidth_02042648(int font);
extern "C" bool IsControlCode_02044494(void* window, void* text);
extern "C" int GetFontKerning_020425e4(int previousGlyphIndex, int glyphIndex, int font);
extern "C" int GetMessageWindow_020421a0();
struct Struct_020416cc_2;
extern "C" int func_020416cc(struct Struct_020416cc_2* arg0);
extern "C" void func_020e2310(char* arg0, int arg1, int arg2, int arg3, int arg4, unsigned char arg5, unsigned char arg6);
struct Struct_02066a6c_4;
extern "C" void func_02066ce0(struct Struct_02066a6c_4* arg0, int arg1, int arg2, short arg3);
extern "C" void DrawMessageWindowChoiceList_02044530(char* window, int isTextWindowPass);

extern "C" void func_02044830(void*, int*, int*);

extern "C" void ColorEffect_ConfigureAlphaBlend(unsigned int* out, unsigned char a, unsigned char b, int c, int d);
extern "C" void* __clear(void* arg0, int arg1);
extern "C" void func_02066a6c(void* arg0, int arg1);
extern "C" void DrawCanvasFrame_020e2110(void* canvasWindow);
extern "C" void func_020675fc(void* arg0);
extern "C" void func_020654b8(void* arg0, int arg1, void* arg2, short arg3, short arg4, int arg5);
extern "C" void DrawGlyphToBuffer_02045864(int arg0, int arg1, void* arg2, void* arg3, int arg4, int arg5, int arg6, unsigned char arg7);
extern "C" void DrawGlyphQuad_020417b0(void* glyphSlot, unsigned short textColor, void* textBounds, int textAlpha);
extern "C" void func_0204459c(void* arg0, int arg1);
extern "C" void func_020653e4(int arg0, int arg1);

extern short data_020e7e54[];
extern short data_020e7e3c[];
extern int gMessageGlyphPaletteAddress_021077fc;

struct Struct_02066cf0 {
    char unknown_0_[4];
    signed char width_4_;
};

struct Struct_02066cf0_2 {
    char unknown_0_[0x17];
    unsigned char glyphIndex_17_;
    Struct_02066cf0* pGlyph_18_;
};

struct Struct_02066cf0_3 {
    char unknown_0_[0x34];
    int pTextWindow_34_;
    void* pCanvasWindow_38_;
    char unknown_3c_[4];
    unsigned int drawnCodeCount_40_;
    int unknown_44_;
    char unknown_48_[4];
    unsigned short* pGlyphCodes_4c_;
    char unknown_50_[4];
    int unknown_54_;
    int unknown_58_;
    char unknown_5c_[0x10];
    int glyphCodeCount_6c_;
    char unknown_70_[4];
    unsigned int firstShownCodeIndex_74_;
    unsigned int typingPosition_78_;
    char unknown_7c_[0xc];
    unsigned int unknown_88_;
    char unknown_8c_[0x998 - 0x8c];
    int isOpen_998_;
    char unknown_99c_[0x9b0 - 0x99c];
    int textAlpha_9b0_;
    char unknown_9b4_[4];
    Struct_02066cf0_2 glyphSlots_9b8_[80];
    char unknown_1278_[0x1848 - 0x1278];
    char textBounds_1848_[0x10];
    int textX_1858_;
    int textY_185c_;
    char unknown_1860_[4];
    int lineHeight_1864_;
    int scrollOffset_1868_;
    char unknown_186c_[0x187c - 0x186c];
    unsigned short textColor_187c_;
    char unknown_187e_[0x195b - 0x187e];
    unsigned char messageFlags_195b_;
    char unknown_195c_[0x19b1 - 0x195c];
    unsigned char isFrameVisible_19b1_;
    char unknown_19b2_[0x19b8 - 0x19b2];
    unsigned char unknown_19b8_;
    unsigned char unknown_19b9_;
    char unknown_19ba_[0x19c5 - 0x19ba];
    unsigned char isFastText_19c5_;
    char unknown_19c6_[0x19cb - 0x19c6];
    unsigned char unknown_19cb_;
    unsigned char unknown_19cc_;
    char unknown_19cd_;
    unsigned char unknown_19ce_;
    char unknown_19cf_[0x19dc - 0x19cf];
    unsigned char font_19dc_;
    char unknown_19dd_[3];
    char windowFrame_19e0_[0x1e28 - 0x19e0];
    void* pTextureArena_1e28_;
};

struct Struct_02066cf0_4 {
    char unknown_0_[0x195b];
    unsigned char messageFlags_195b_;
};

// USA: DrawMessageWindowContents_02066cf0
extern "C" ARM void DrawMessageWindowContents_02066cf0(Struct_02066cf0_3* window, int isTextWindowPass) {
    Struct_02066cf0_2* glyphSlot;
    int glyphX;
    int glyphY;
    unsigned int codeIndex;
    unsigned char glyphIndex;

    if (window->unknown_19cc_) return;

    int shakeX, shakeY;
    GetMessageWindowShakeOffset_0206b804((char*)window, &shakeX, &shakeY);

    if ((window->isOpen_998_ && window->isFrameVisible_19b1_) || window->unknown_19cb_) {
        if (window->unknown_19cb_) {
            if (func_0205ce28((Struct_0205ce28_2*)window->windowFrame_19e0_)) {
                OpenWindowFrame_0202f6a4((Struct_0202f6a4*)window->windowFrame_19e0_);
                UpdateWindowFrame_0202f380(window->windowFrame_19e0_, 1);
            }
        }

        if (window->isOpen_998_ && window->isFrameVisible_19b1_) {
            func_02066a6c(window, isTextWindowPass);
        }

        short x, y;
        GetWindowFramePosition_02066cc0((Struct_02066a6c_2*)window->windowFrame_19e0_, &x, &y);
        SetWindowFramePosition_02042c24((Struct_02042b98_3*)window->windowFrame_19e0_, (short)(x + shakeX), (short)(y + shakeY));

        if (isTextWindowPass == 0) {
            if (window->pCanvasWindow_38_) {
                DrawCanvasFrame_020e2110(window->pCanvasWindow_38_);
            } else {
                DrawWindowFrame_0202f404(window->windowFrame_19e0_, 1, 1);
            }
        }

        SetWindowFramePosition_02042c24((Struct_02042b98_3*)window->windowFrame_19e0_, x, y);
    }

    if (!window->isOpen_998_) return;
    func_020675fc(window);

    void* textBounds = 0;
    if (window->unknown_19b9_ == 1) {
        textBounds = window->textBounds_1848_;
    }

    if (!window->unknown_54_ || !window->unknown_58_) return;
    if (!window->glyphCodeCount_6c_) return;

    DrawMessageWindowChoiceList_02044530((char*)window, isTextWindowPass);

    int lineXs[16];
    int lineYs[16];
    int lineIndex = 0;
    __clear(lineXs, sizeof(lineXs));
    __clear(lineYs, sizeof(lineYs));

    int windowBlend = 0x1f;
    int textAlpha = 0x1f;
    if (window->messageFlags_195b_ & 4) {
        textAlpha = window->textAlpha_9b0_ >> 16;
        if (isTextWindowPass != 0) {
            textAlpha &= 0x1f;
            if (textAlpha != 0) {
                windowBlend = 0xf - (textAlpha >> 1);
            }
            ColorEffect_ConfigureAlphaBlend((unsigned int*)0x04000050, 8, 1, textAlpha, windowBlend);
        }
    }

    unsigned short code;
    if (window->isFastText_19c5_) {
        code = window->pGlyphCodes_4c_[window->typingPosition_78_];
        if (!func_02067a9c(window, &code)) return;
    }

    if (window->messageFlags_195b_ & 0x40) {
        func_0206b6b8((unsigned char*)window);
    }

    if (window->unknown_19b8_) {
        func_02044830(window, lineXs, lineYs);
        for (int i = 0; i < 0x10; i++) {
            lineYs[i] = window->textY_185c_;
        }
    } else {
        for (int i = 0; i < 0x10; i++) {
            lineXs[i] = window->textX_1858_ + 0xc;
            lineYs[i] = window->textY_185c_;
        }
    }

    unsigned char previousGlyphIndex;
    unsigned int typingPosition = window->typingPosition_78_;
    codeIndex = window->firstShownCodeIndex_74_;
    unsigned int minCodeIndex = window->unknown_88_;
    previousGlyphIndex = 0xff;
    if (codeIndex < minCodeIndex) codeIndex = minCodeIndex;

    unsigned char defaultWidth = GetFontDefaultWidth_02042648(window->font_19dc_);
    glyphY = lineYs[0] - window->scrollOffset_1868_;
    glyphX = lineXs[0];

    for (; codeIndex < typingPosition; codeIndex++) {
        code = window->pGlyphCodes_4c_[codeIndex];

        if (IsControlCode_02044494(window, &code)) {
            if (func_02067a9c(window, &code)) {
                break;
            }
            if (code == 0xff18) {
                int lineHeight = window->lineHeight_1864_;
                glyphX = lineXs[lineIndex + 1];
                lineIndex++;
                glyphY += lineHeight;
                previousGlyphIndex = 0xff;
            } else if (code == 0xff19) {
                glyphX += defaultWidth + 1;
                previousGlyphIndex = 0xff;
            }
            continue;
        }

        glyphSlot = &window->glyphSlots_9b8_[code];
        glyphIndex = glyphSlot->glyphIndex_17_;
        glyphX += GetFontKerning_020425e4(previousGlyphIndex, glyphIndex, window->font_19dc_);
        previousGlyphIndex = glyphIndex;

        if (isTextWindowPass != 0) {
            if (window->drawnCodeCount_40_ <= codeIndex) {
                func_020654b8(window, window->pTextWindow_34_, glyphSlot, (short)glyphX, (short)(glyphY + 2), 0xf);
            }
        } else if (window->unknown_19ce_) {
            if (window->unknown_44_ != window->typingPosition_78_) {
                void* stagingBuffer = AllocateVRAMStagingMemory(0x3000);
                if (stagingBuffer != 0) {
                    unsigned char i;
                    int vramOffset = (int)(((unsigned int)*(int*)((char*)window->pTextureArena_1e28_ + 0x50) << 16) >> 13);
                    unsigned char font = window->font_19dc_;
                    Struct_02066cf0* glyph = glyphSlot->pGlyph_18_;

                    if (glyph) {
                        unsigned char messageFlags = ((Struct_02066cf0_4*)GetMessageWindow_020421a0())->messageFlags_195b_;
                        if (messageFlags & 0x80) {
                            for (i = 0; i < 4; i++) {
                                DrawGlyphToBuffer_02045864(data_020e7e54[i] + (short)glyphX, data_020e7e3c[i] + (short)(glyphY - 0x74),
                                              glyph, stagingBuffer, 0x100, 0x60, 0xf, font);
                            }
                            DrawGlyphToBuffer_02045864((short)glyphX + 1, (short)(glyphY - 0x74) + 1, glyph, stagingBuffer, 0x100, 0x60, 0xf, font);
                        } else if (messageFlags & 2) {
                            short y = glyphY - 0x74;
                            short x = glyphX;
                            DrawGlyphToBuffer_02045864(x + 1, y + 1, glyph, stagingBuffer, 0x100, 0x60, 0xf, font);
                            DrawGlyphToBuffer_02045864(x, y, glyph, stagingBuffer, 0x100, 0x60, 0xf, font);
                        } else {
                            DrawGlyphToBuffer_02045864((short)glyphX, (short)(glyphY - 0x74), glyph, stagingBuffer, 0x100, 0x60, 0xf, font);
                        }
                    }

                    StageMemoryToVRAM(VRAMSubregion_TextureImage, stagingBuffer, vramOffset, 0x3000, true, false);
                    FreeVRAMStagingMemory(stagingBuffer);
                }
            }
        } else if (window->pCanvasWindow_38_) {
            int glyphBitmap = func_020416cc((Struct_020416cc_2*)glyphSlot);
            func_020e2310((char*)window->pCanvasWindow_38_, 0, glyphX, glyphY - 0x74, glyphBitmap, 0xf, window->font_19dc_);
        } else {
            func_02066ce0((Struct_02066a6c_4*)glyphSlot, glyphX, glyphY, 0);
            DrawGlyphQuad_020417b0(glyphSlot, window->textColor_187c_, textBounds, textAlpha);
        }

        if (glyphSlot->pGlyph_18_) {
            glyphX += glyphSlot->pGlyph_18_->width_4_ + 1;
        }
    }

    func_0204459c(window, isTextWindowPass);
    window->drawnCodeCount_40_ = typingPosition;

    if (!window->unknown_19ce_) return;
    void* textureArena = window->pTextureArena_1e28_;
    if (!textureArena) return;

    unsigned int textureAddress = *(int*)((char*)textureArena + 0x50) << 16;

    *(volatile unsigned int*)0x04000444 = 0;
    *(volatile unsigned int*)0x04000470 = 0;
    *(volatile unsigned int*)0x04000470 = 0x74000;
    *(volatile unsigned int*)0x04000470 = 0x400000;
    *(volatile unsigned int*)0x0400046c = 0x1000;
    *(volatile unsigned int*)0x0400046c = 0x1000;
    *(volatile unsigned int*)0x0400046c = 0x1000;

    *(volatile unsigned int*)0x04000444 = 0;
    *(volatile unsigned int*)0x04000470 = 0;
    *(volatile unsigned int*)0x04000470 = 0x80000;
    *(volatile unsigned int*)0x04000470 = 0;
    *(volatile unsigned int*)0x0400046c = 0x1000;
    *(volatile unsigned int*)0x0400046c = 0xfffff000;
    *(volatile unsigned int*)0x0400046c = 0x1000;

    *(volatile unsigned int*)0x04000444 = 0;
    *(volatile unsigned int*)0x040004c0 = 0x7fffffff;
    *(volatile unsigned int*)0x040004c4 = 0x4210;
    *(volatile unsigned int*)0x040004a8 = 0x6e500000u | (textureAddress >> 16);
    *(volatile unsigned int*)0x040004ac = (unsigned int)gMessageGlyphPaletteAddress_021077fc >> 4;
    *(volatile unsigned int*)0x040004a4 = 0x3e1f00c0;

    *(volatile unsigned int*)0x0400046c = 0x100000;
    *(volatile unsigned int*)0x0400046c = 0x80000;
    *(volatile unsigned int*)0x0400046c = 0x1000;

    *(volatile unsigned int*)0x04000500 = 1;
    *(volatile unsigned int*)0x04000480 = 0x7fff;

    int textureHeight = 0x80;
    float topFraction = 0.0f;
    int textureTop = (int)(textureHeight * topFraction);
    float heightFraction = 1.0f - topFraction;
    textureTop = textureTop << 12;
    func_020653e4(0, textureTop);

    unsigned int upperLeftVertexXY = ((unsigned int)(unsigned short)(int)(4096.0f * heightFraction)) << 16;
    *(volatile unsigned int*)0x0400048c = upperLeftVertexXY;
    *(volatile unsigned int*)0x0400048c = 0;
    func_020653e4(0x100000, textureTop);

    unsigned int upperRightVertexXY = ((unsigned int)(unsigned short)(int)(4096.0f * heightFraction)) << 16;
    upperRightVertexXY |= 0x1000;
    *(volatile unsigned int*)0x0400048c = upperRightVertexXY;
    *(volatile unsigned int*)0x0400048c = 0;
    func_020653e4(0x100000, 0x80000);

    *(volatile unsigned int*)0x0400048c = 0x1000;
    *(volatile unsigned int*)0x0400048c = 0;
    func_020653e4(0, 0x80000);

    *(volatile unsigned int*)0x0400048c = 0;
    *(volatile unsigned int*)0x0400048c = 0;
    *(volatile unsigned int*)0x04000504 = 0;
    *(volatile unsigned int*)0x04000448 = 1;
    *(volatile unsigned int*)0x04000448 = 1;
    *(volatile unsigned int*)0x04000448 = 1;
}
#endif
