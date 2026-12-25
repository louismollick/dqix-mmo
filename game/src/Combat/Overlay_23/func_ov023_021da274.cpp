#include "Graphics/BGLayer.h"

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
            short var25 = 0;
            short var26 = 0;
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

