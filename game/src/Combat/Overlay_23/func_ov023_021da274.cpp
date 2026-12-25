#include "Graphics/BGLayer.h"

#if defined(jpn)
#include <globaldefs.h>
#include "Resource/CharacterCreationUI.h"
#include <std_library_functions.h>

struct BGLayer_0204b010;
struct BGLayer_0204b8d0;
struct Struct_0204b9b8;
enum Enum_ov023_021da274 {
    Enum_ov023_021da274_0 = 0,
    Enum_ov023_021da274_1 = 1,
    Enum_ov023_021da274_255 = 0xff
};

extern "C" ARM void func_ov023_021da274(CompanionCreationMenu_ov009_021842a0* arg0) {
    if (arg0->flags_d9c_ & 0x1000) {
        ((BGLayer*)((BGLayer_0204b010*)&arg0->bgLayers_158_[0]))->PrepareIndexBuffer((void*)(NULL));
        int var0 = arg0->step_c58_;
        if (var0 >= 1 && var0 <= 8) {
            short var1 = (short)((var0 - 1) * 2);
            short var2 = var1 + 5;
            ((BGLayer*)((BGLayer_0204b8d0*)&arg0->bgLayers_158_[0]))->BlitSpriteByIndex(0, 0, var1, 15, var2, 10, 2, 0xffff);
        }
        ((BGLayer*)(&arg0->bgLayers_158_[0]))->CleanIndexBufferCache((const void*)(NULL));
    }
    if (arg0->flags_d9c_ & 0x2000) {
        ((BGLayer*)((BGLayer_0204b010*)&arg0->bgLayers_158_[3]))->PrepareIndexBuffer((void*)(NULL));
        int var3 = arg0->step_c58_;
        if (var3 == 1) {
            unsigned int var4 = 0;
            short var5, var6;
            if (arg0->gender_da3_ == Enum_ov023_021da274_0) {
                var5 = 7;
                var6 = 5;
            } else if (arg0->gender_da3_ == Enum_ov023_021da274_1) {
                var4 = 1;
                var5 = 7;
                var6 = 11;
            }
            ((BGLayer*)((BGLayer_0204b8d0*)&arg0->bgLayers_158_[3]))->BlitSpriteByIndex(var4, 0, 0, var5, var6, 18, 6, 0xffff);
        } else if (var3 == 2) {
            unsigned int var7 = ((unsigned char*)((int)arg0 + (int)offsetof(CompanionCreationMenu_ov009_021842a0, bodyTypes_da4_)))[arg0->gender_da3_];
            ((BGLayer*)((BGLayer_0204b8d0*)&arg0->bgLayers_158_[3]))->BlitSpriteByIndex(var7, 0, 0, (short)(var7 * 5 + 4), 5, 4, 9, 0xffff);
        } else if (var3 == 5) {
            ((BGLayer*)((BGLayer_0204b8d0*)&arg0->bgLayers_158_[3]))->BlitSpriteByIndex(0, 0, 0, 4, 5, 24, 9, 0xffff);
            int var8 = ((unsigned char*)((int)arg0 + (int)offsetof(CompanionCreationMenu_ov009_021842a0, faces_da6_)))[arg0->gender_da3_];
            ((BGLayer*)((Struct_0204b9b8*)&arg0->bgLayers_158_[3]))->SetPaletteInRegion((short)(var8 % 5 * 5 + 4), (short)((var8 / 5 + 1) * 5), 4, 4, 2);
        } else if (var3 == 3) {
            ((BGLayer*)((BGLayer_0204b8d0*)&arg0->bgLayers_158_[3]))->BlitSpriteByIndex(0, 0, 0, 4, 5, 24, 9, 0xffff);
            Enum_ov023_021da274 var9 = (Enum_ov023_021da274)arg0->gender_da3_;
            int var10 = ((unsigned char*)((int)arg0 + (int)offsetof(CompanionCreationMenu_ov009_021842a0, hairstyles_dac_)))[var9];
            ((BGLayer*)((Struct_0204b9b8*)&arg0->bgLayers_158_[3]))->SetPaletteInRegion((short)(var10 % 5 * 5 + 4), (short)((var10 / 5 + 1) * 5), 4, 4, 2);
        } else if (var3 == 8) {
            if (arg0->flags_d9c_ & 0x400000) {
                ((BGLayer*)((BGLayer_0204b8d0*)&arg0->bgLayers_158_[3]))->BlitSpriteByIndex(3, 0, 0, 0, 14, 32, 10, 0xffff);
            } else {
                if (arg0->drawnKeyboardPage_d8e_ != arg0->keyboardPage_d8d_) {
                    ((BGLayer*)((BGLayer_0204b8d0*)&arg0->bgLayers_158_[2]))->BlitSpriteByIndex((unsigned char)arg0->keyboardPage_d8d_, 0, 0, 0, 0, 32, 24, 0xffff);
                }
                arg0->drawnKeyboardPage_d8e_ = arg0->keyboardPage_d8d_;
                ((BGLayer*)((Struct_0204b9b8*)&arg0->bgLayers_158_[2]))->SetPaletteInRegion(2, 7, 28, 12, 1);
                if (arg0->keyCursor_bec_.unknown_c_ != 1) {
                    short var11 = arg0->nameKeyIndex_d8c_ / 11;
                    short var12 = arg0->nameKeyIndex_d8c_ % 11;
                    short var13 = var12 * 2 + 3;
                    if (var12 >= 5) var13 += 1;
                    if (var12 == 10) var13 += 2;
                    short var14 = var11 * 2 + 7;
                    if (var12 == 10) {
                        bool var15 = true;
                        if (arg0->unknown_d95_ == 0 && var11 == 4) var15 = false;
                        if (var15) {
                            short var16 = 3;
                            if (var11 == 5) var16 = 4;
                            ((BGLayer*)((Struct_0204b9b8*)&arg0->bgLayers_158_[2]))->SetPaletteInRegion(var13, var14, var16, 2, 0);
                        }
                    } else {
                        ((BGLayer*)((Struct_0204b9b8*)&arg0->bgLayers_158_[2]))->SetPaletteInRegion(var13, var14, 2, 2, 0);
                    }
                }
            }
            ((BGLayer*)(&arg0->bgLayers_158_[2]))->CleanIndexBufferCache((const void*)(NULL));
        } else if (var3 == 9) {
            unsigned int var17 = 0;
            if (arg0->unknown_d95_ == 0) var17 = 1;
            ((BGLayer*)((BGLayer_0204b8d0*)&arg0->bgLayers_158_[3]))->BlitSpriteByIndex(var17, 0, 0, 0, 14, 32, 10, 0xffff);
            ((BGLayer*)((BGLayer_0204b8d0*)&arg0->bgLayers_158_[3]))->BlitSpriteByIndex(2, 0, 0, 24, 9, 8, 7, 0xffff);
            ((BGLayer*)((Struct_0204b9b8*)&arg0->bgLayers_158_[2]))->SetPaletteInRegion(2, 7, 28, 12, 1);
            ((BGLayer*)(&arg0->bgLayers_158_[2]))->CleanIndexBufferCache((const void*)(NULL));
        }
        ((BGLayer*)(&arg0->bgLayers_158_[3]))->CleanIndexBufferCache((const void*)(NULL));
    }
}
#else
#include <globaldefs.h>
#include "GameState/GameState.h"

struct BGLayer_0204b010;
struct BGLayer_0204b8d0;
struct Struct_02000c9c_8;
struct Struct_0204b9b8;

extern "C" unsigned char func_0200fb08(struct Struct_02000c9c_8*);
extern "C" void GetButtonSize_ov003_0215ec68(int sizeType, short* width, short* height);

extern const unsigned char gKeyboardSpriteIndices_ov023_021fd530[];
extern unsigned char data_ov023_021fd532[];

struct Struct_ov023_021da274 {
    short unknown_0_;
    short unknown_2_;
    char unknown_4_[0xe - 4];
    unsigned char unknown_e_;
};

struct Struct_ov023_021da274_2 {
    Struct_ov023_021da274* unknown_0_;
    char unknown_4_[0x1e - 4];
    unsigned char unknown_1e_;
    char unknown_1f_;
    unsigned char unknown_20_;
};

struct Struct_02000c9c_65 {
    char unknown_0_[0x20];
};

struct Struct_ov023_021da274_3 {
    char unknown_0_[0xc0];
    Struct_ov023_021da274_2* unknown_c0_;
    char unknown_c4_[0x158 - 0xc4];
    Struct_02000c9c_65 unknown_158_;
    char unknown_178_[0x198 - 0x178];
    Struct_02000c9c_65 unknown_198_;
    Struct_02000c9c_65 unknown_1b8_;
    char unknown_1d8_[0xc58 - 0x1d8];
    signed char unknown_c58_;
    char unknown_c59_[0xd95 - 0xc59];
    unsigned char unknown_d95_;
    char unknown_d96_[0xd9c - 0xd96];
    unsigned int unknown_d9c_;
    char unknown_da0_[3];
    unsigned char unknown_da3_;
    unsigned char unknown_da4_[2];
    unsigned char unknown_da6_[6];
    unsigned char unknown_dac_[8];
};

#define WIN(w) ((struct BGLayer_0204b8d0*)&(w))

// USA: func_ov023_021da274
extern "C" ARM void func_ov023_021da274(Struct_ov023_021da274_3* arg0) {
    if (arg0->unknown_d9c_ & 0x1000) {
        ((BGLayer*)((struct BGLayer_0204b010*)&arg0->unknown_158_))->PrepareIndexBuffer((void*)(NULL));
        int var18 = arg0->unknown_c58_;
        if (var18 >= 1 && var18 <= 8) {
            short var19 = (var18 - 1) * 2 + 1;
            short var20 = 0xf;
            short var21 = var19 + 5;
            short var22 = 0xa;
            if (func_0200fb08((struct Struct_02000c9c_8*)GameState::GetInstance()) == 4) {
                var20 = 0xe;
                var22 = 0xd;
            }
            ((BGLayer*)(WIN(arg0->unknown_158_)))->BlitSpriteByIndex(0, 0, var19, var20, var21, var22, 2, 0xffff);
        }
        ((BGLayer*)(&arg0->unknown_158_))->CleanIndexBufferCache((const void*)(NULL));
    }

    if (arg0->unknown_d9c_ & 0x2000) {
        ((BGLayer*)((struct BGLayer_0204b010*)&arg0->unknown_1b8_))->PrepareIndexBuffer((void*)(NULL));
        int var23 = arg0->unknown_c58_;
        if (var23 == 1) {
            unsigned int var24 = 0;
            short var25;
            short var26;
            if (arg0->unknown_da3_ == 0) {
                var25 = 7;
                var26 = 5;
            } else if (arg0->unknown_da3_ == 1) {
                var24 = 1;
                var25 = 7;
                var26 = 0xb;
            }
            ((BGLayer*)(WIN(arg0->unknown_1b8_)))->BlitSpriteByIndex(var24, 0, 0, var25, var26, 0x12, 6, 0xffff);
        } else if (var23 == 2) {
            unsigned int var27 = ((unsigned char*)((int)arg0 + 0xda4))[arg0->unknown_da3_];
            ((BGLayer*)(WIN(arg0->unknown_1b8_)))->BlitSpriteByIndex(var27, 0, 0, (short)(var27 * 5 + 4), 5, 4, 9, 0xffff);
        } else if (var23 == 5) {
            ((BGLayer*)(WIN(arg0->unknown_1b8_)))->BlitSpriteByIndex(0, 0, 0, 4, 5, 0x18, 9, 0xffff);
            int var28 = ((unsigned char*)((int)arg0 + 0xda6))[arg0->unknown_da3_];
            ((BGLayer*)((Struct_0204b9b8*)&arg0->unknown_1b8_))->SetPaletteInRegion((short)(var28 % 5 * 5 + 4), (short)((var28 / 5 + 1) * 5), 4, 4, 2);
        } else if (var23 == 3) {
            ((BGLayer*)(WIN(arg0->unknown_1b8_)))->BlitSpriteByIndex(0, 0, 0, 4, 5, 0x18, 9, 0xffff);
            int var29 = ((unsigned char*)((int)arg0 + 0xdac))[arg0->unknown_da3_];
            ((BGLayer*)((Struct_0204b9b8*)&arg0->unknown_1b8_))->SetPaletteInRegion((short)(var29 % 5 * 5 + 4), (short)((var29 / 5 + 1) * 5), 4, 4, 2);
        } else if (var23 == 8) {
            int var30;
            if (arg0->unknown_d9c_ & 0x400000) {
                ((BGLayer*)(WIN(arg0->unknown_1b8_)))->BlitSpriteByIndex(3, 0, 0, 0, 0xe, 0x20, 0xa, 0xffff);
            } else {
                var30 = 0;
                unsigned char var31 = arg0->unknown_c0_->unknown_1e_;
                unsigned char var32 = arg0->unknown_c0_->unknown_20_;
                while (1) {
                    unsigned char var33 = data_ov023_021fd532[var30 * 3];
                    if (var33 == 0) break;
                    if (var31 & var33) {
                        ((BGLayer*)(WIN(arg0->unknown_198_)))->BlitSpriteByIndex((&gKeyboardSpriteIndices_ov023_021fd530[var30 * 3])[var32], 0, 0, 0, 0, 0x20, 0x18, 0xffff);
                        break;
                    }
                    var30++;
                }
                ((BGLayer*)((Struct_0204b9b8*)&arg0->unknown_198_))->SetPaletteInRegion(2, 7, 0x1c, 0xc, 1);
                Struct_ov023_021da274* var34 = arg0->unknown_c0_->unknown_0_;
                if (var34 != NULL) {
                    short var35 = var34->unknown_0_;
                    short var36 = var34->unknown_2_;
                    short var37;
                    short var38;
                    GetButtonSize_ov003_0215ec68(var34->unknown_e_, &var38, &var37);
                    ((BGLayer*)((Struct_0204b9b8*)&arg0->unknown_198_))->SetPaletteInRegion(var35 >> 3, var36 >> 3, var38 >> 3, var37 >> 3, 0);
                }
            }
            ((BGLayer*)(&arg0->unknown_198_))->CleanIndexBufferCache((const void*)(NULL));
        } else if (var23 == 9) {
            unsigned int var39 = 0;
            if (arg0->unknown_d95_ == 0) var39 = 1;
            ((BGLayer*)(WIN(arg0->unknown_1b8_)))->BlitSpriteByIndex(var39, 0, 0, 0, 0xe, 0x20, 0xa, 0xffff);
            ((BGLayer*)(WIN(arg0->unknown_1b8_)))->BlitSpriteByIndex(2, 0, 0, 0x18, 9, 8, 7, 0xffff);
            ((BGLayer*)((Struct_0204b9b8*)&arg0->unknown_198_))->SetPaletteInRegion(2, 7, 0x1c, 0xc, 1);
            ((BGLayer*)(&arg0->unknown_198_))->CleanIndexBufferCache((const void*)(NULL));
        }
        ((BGLayer*)(&arg0->unknown_1b8_))->CleanIndexBufferCache((const void*)(NULL));
    }
}

#endif
