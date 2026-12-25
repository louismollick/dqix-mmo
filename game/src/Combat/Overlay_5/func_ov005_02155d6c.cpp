#include <globaldefs.h>

#if defined(jpn)
#define func_ov005_02155d6c func_ov005_0215735c
#endif

#if defined(jpn)
#define LOW_REGION(j, u) (j)
#else
#define LOW_REGION(j, u) (u)
#endif
#include "World/ZoneLootableRecord.h"
#include <Memory/SafeAllocator.h>
#include <std_library_functions.h>
#include "Graphics/SPRSprite.h"
#include "Graphics/TextureArena.h"

struct Struct_02012fa4;
struct TextureVRAMArea_0203d028;
struct SPRSprite_0203a46c;
struct Struct_ov005_021556e4_2;

struct Struct_ov005_02155d6c_2 {
    char unknown_0_[0x80];
    short unknown_80_;
    short unknown_82_;
    char unknown_84_[4];
};

struct Struct_ov005_02155d6c {
    char unknown_0_[0x70];
};

extern "C" void SetSPRSpritePosition_0203a46c(SPRSprite_0203a46c* sprite, int x, int y, int z);
extern "C" void ReleaseEquipMenuCellSprite_ov005_02155d38(Struct_ov005_021556e4_2* cell);

struct Struct_ov005_02153ba4 {
    short itemId_0_;
    signed char unknown_2_;
    unsigned char unknown_3_;
    Struct_ov005_02155d6c* unknown_4_;
    Struct_ov005_02155d6c_2* pItemSprite_8_;
    int unknown_c_;
    int unknown_10_;
    int unknown_14_;
    short unknown_18_;
};

struct Struct_ov005_02153954 {
    SafeAllocator unknown_0_;
    SafeAllocator unknown_14_;
    SafeAllocator unknown_28_[8];
    SafeAllocator unknown_c8_[16];
    SafeAllocator unknown_208_;
    char unknown_21c_[0xd84 - 0x21c];
    Struct_ov005_02155d6c draggedItemTextureArena_d84_;
    char unknown_df4_[LOW_REGION(0x2d08 - 0xdf4, 0x2d90 - 0xdf4)];
    Struct_ov005_02153ba4 itemSlots_2d90_[24];
    Struct_ov005_02155d6c_2 unknown_3030_[24];
    Struct_ov005_02155d6c_2 unknown_3cf0_;
    short unknown_3d78_;
    char unknown_3d7a_[0x3d88 - 0x3d7a];
    char* unknown_3d88_;
    char* unknown_3d8c_;
    char* unknown_3d90_;
    char* unknown_3d94_;
    short unknown_3d98_[8];
    unsigned char unknown_3da8_;
    unsigned char unknown_3da9_;
    unsigned char unknown_3daa_;
    unsigned char unknown_3dab_;
    unsigned short unknown_3dac_;
    unsigned short unknown_3dae_;
    unsigned short unknown_3db0_;
    unsigned short unknown_3db2_;
    unsigned short unknown_3db4_;
    char unknown_3db6_;
    unsigned char unknown_3db7_;
    char unknown_3db8_[0x3dcc - 0x3db8];
    unsigned int flags_3dcc_;
};

// USA: func_ov005_02155d6c
extern "C" ARM void func_ov005_02155d6c(Struct_ov005_02153954* arg0) {
    unsigned char var0 = arg0->unknown_3db7_;
    if (var0 != 0) {
        if (arg0->unknown_3dab_ == 1) {
            Struct_ov005_02153ba4* var1 = &arg0->itemSlots_2d90_[arg0->unknown_3d78_];
            if (var1->unknown_14_ == 0) {
                ((SPRSprite*)((Struct_02012fa4*)&arg0->unknown_3cf0_))->Release();
                ((TextureArena*)((TextureVRAMArea_0203d028*)&arg0->draggedItemTextureArena_d84_))->Reset();
                ((TextureArena*)((char*)&arg0->draggedItemTextureArena_d84_))->Restore();
                arg0->unknown_208_.Reset();
                ((SPRSprite*)(&arg0->unknown_3cf0_))->LoadFromSPR((const void*)(arg0->unknown_3d8c_), (SafeAllocator*)(&arg0->unknown_208_));
                ((TextureArena*)((char*)&arg0->draggedItemTextureArena_d84_))->Save();
            }
            var1->unknown_14_ = -1;
            var1->unknown_3_ = 0;
            memset(arg0->unknown_3d8c_, 0, 0x200);
            arg0->unknown_3db7_--;
            arg0->unknown_3dab_ = 0;
        } else if (arg0->unknown_3da8_ == 1) {
            Struct_ov005_02153ba4* var2 = &arg0->itemSlots_2d90_[arg0->unknown_3dac_];
            Struct_ov005_02155d6c* var3 = var2->unknown_4_;
            Struct_ov005_02155d6c_2* var4 = var2->pItemSprite_8_;
            if (var2->unknown_14_ == 0) {
                ReleaseEquipMenuCellSprite_ov005_02155d38((Struct_ov005_021556e4_2*)var2);
                ((TextureArena*)((char*)var3))->Restore();
                arg0->unknown_28_[arg0->unknown_3dac_].Reset();
                ((SPRSprite*)(var4))->LoadFromSPR((const void*)(arg0->unknown_3d94_), (SafeAllocator*)(&arg0->unknown_28_[arg0->unknown_3dac_]));
                var2->unknown_18_ = var2->itemId_0_;
                ((TextureArena*)((char*)var3))->Save();
            }
            var4->unknown_82_ = 0x1f;
            var4->unknown_80_ = 0x7fff;
            SetSPRSpritePosition_0203a46c((SPRSprite_0203a46c*)var4, var2->unknown_c_, var2->unknown_10_, 0);
            var2->unknown_14_ = -1;
            var2->unknown_3_ = 0;
            memset(arg0->unknown_3d94_, 0, 0x200);
            arg0->unknown_3db7_--;
            arg0->unknown_3da8_ = 0;
        } else if (arg0->unknown_3da9_ == 1) {
            for (int var5 = 0; var5 < 8; var5++)
                arg0->unknown_28_[var5].Reset();
            arg0->unknown_3da9_++;
        } else if (arg0->unknown_3da9_ == 2) {
            signed char var6 = 0;
            int var7 = arg0->unknown_3dae_;
            for (; var7 < arg0->unknown_3db0_; var7++) {
                if (var6 == 4)
                    break;
                Struct_ov005_02153ba4* var8 = &arg0->itemSlots_2d90_[var7];
                Struct_ov005_02155d6c* var9 = var8->unknown_4_;
                int var10 = var8->unknown_14_;
                Struct_ov005_02155d6c_2* var11 = var8->pItemSprite_8_;
                if (var10 >= 0) {
                    ReleaseEquipMenuCellSprite_ov005_02155d38((Struct_ov005_021556e4_2*)var8);
                    ((TextureArena*)((char*)var9))->Restore();
                    arg0->unknown_28_[var7].Reset();
                    ((SPRSprite*)(var11))->LoadFromSPR((const void*)(arg0->unknown_3d90_ + var10), (SafeAllocator*)(&arg0->unknown_28_[var7]));
                    var8->unknown_18_ = var8->itemId_0_;
                    ((TextureArena*)((char*)var9))->Save();
                }
                var11->unknown_82_ = 0x1f;
                var11->unknown_80_ = 0x7fff;
                SetSPRSpritePosition_0203a46c((SPRSprite_0203a46c*)var11, var8->unknown_c_, var8->unknown_10_, 0);
                var8->unknown_14_ = -1;
                var8->unknown_3_ = 0;
                var6++;
            }
            memset(arg0->unknown_3d90_, 0, 0x800);
            arg0->unknown_3dae_ += var6;
        } else if (arg0->unknown_3da9_ == 3) {
            arg0->unknown_3db7_ = var0 - 1;
            arg0->unknown_3da9_ = 0;
        } else if (arg0->unknown_3daa_ == 1) {
            for (int var12 = 0; var12 < 16; var12++) {
                if (arg0->itemSlots_2d90_[var12 + 8].unknown_3_ == 0)
                    arg0->unknown_c8_[var12].Reset();
            }
            arg0->unknown_3daa_++;
        } else if (arg0->unknown_3daa_ == 3) {
            signed char var13 = 0;
            int var14 = arg0->unknown_3db2_;
            for (; var14 < arg0->unknown_3db4_; var14++) {
                if (var13 == 4)
                    break;
                Struct_ov005_02153ba4* var15 = &arg0->itemSlots_2d90_[var14];
                Struct_ov005_02155d6c* var16 = var15->unknown_4_;
                Struct_ov005_02155d6c_2* var17 = var15->pItemSprite_8_;
                if (var15->unknown_3_ != 0) {
                    var13++;
                    continue;
                }
                int var18 = var15->unknown_14_;
                if (var18 >= 0) {
                    ReleaseEquipMenuCellSprite_ov005_02155d38((Struct_ov005_021556e4_2*)var15);
                    ((TextureArena*)((char*)var16))->Restore();
                    arg0->unknown_c8_[var14 - 8].Reset();
                    ((SPRSprite*)(var17))->LoadFromSPR((const void*)(arg0->unknown_3d88_ + var18), (SafeAllocator*)(&arg0->unknown_c8_[var14 - 8]));
                    var15->unknown_18_ = var15->itemId_0_;
                    ((TextureArena*)((char*)var16))->Save();
                }
                var17->unknown_82_ = 0x1f;
                var17->unknown_80_ = 0x7fff;
                SetSPRSpritePosition_0203a46c((SPRSprite_0203a46c*)var17, var15->unknown_c_, var15->unknown_10_, 0);
                var15->unknown_14_ = -1;
                var15->unknown_3_ = 0;
                var13++;
            }
            memset(arg0->unknown_3d88_, 0, 0x800);
            arg0->unknown_3db2_ += var13;
            arg0->unknown_3daa_ = 2;
        } else if (arg0->unknown_3daa_ == 4) {
            arg0->unknown_3db7_ = var0 - 1;
            arg0->unknown_3daa_ = 0;
        }
        arg0->flags_3dcc_ |= 2;
        return;
    }
    arg0->flags_3dcc_ &= ~2;
}
