#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Input/Input.h"
#include "Graphics/OBJSpriteSet.h"

#if defined(jpn)
#define func_0203be40 func_0203b898
#endif

#if defined(jpn)
#define func_0203bd08 func_0203b760
#endif

extern "C" int GetMessageWindow_020421a0(void);
extern "C" void* GetMenuObjectList_ov011_021849c8(void* menu);
extern "C" void* FindMenuObjectById_ov023_021f6880(void** objectList, int id);
extern "C" void* GetMenuObjectSpriteSet_ov023_021fad18(void* object);

struct Struct_ov023_021faed0;
extern "C" ARM void* GetSpriteSetMetatile_ov023_021fa854(char* spriteSet, unsigned int metatileIndex);


struct SoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern struct SoundEffectManager_02108760 gSoundEffectManager_02108760;

extern "C" void StartMenuCallback_ov011_02184a40(void* menu, int callbackIndex);

#if defined(jpn)
extern "C" void* func_0203bd08(void);
extern "C" void* func_0203be40(void);
#endif

struct Struct_ov023_021faed0 {
    unsigned short unknown_0_;
    char unknown_2_[0x14 - 0x2];
    int unknown_14_;
    int unknown_18_;
    char unknown_1c_[0x22 - 0x1c];
    unsigned char unknown_22_;
    char unknown_23_[0x25 - 0x23];
    signed char unknown_25_;
    signed char unknown_26_;
};

struct Struct_ov023_021faed0_2 {
    char unknown_0_[0xc];
    unsigned char flags_c_;
    char unknown_d_[0x20 - 0xd];
    unsigned short spriteSetObjectId_20_;
    unsigned short metatileIndex_22_;
    unsigned short firstObjIndex_24_;
    char unknown_26_[0x28 - 0x26];
    int positionX_28_;
    int positionY_2c_;
    signed short touchOffsetX_30_;
    signed short touchOffsetY_32_;
    signed short touchWidth_34_;
    signed short touchHeight_36_;
    signed char paletteIndex_38_;
    signed char priority_39_;
#if defined(jpn)
    unsigned short pressCallbackIndex_3c_;
    unsigned short holdCallbackIndex_3e_;
    unsigned short releaseCallbackIndex_40_;
    unsigned short longHoldCallbackIndex_42_;
    char unknown_42_[2];
    int unknown_44_;
    int unknown_48_;
    signed short unknown1_48_;
    unsigned char unknown_4e_;

#else
    unsigned char unknown_3a_;
    char unknown_3b_[0x3c - 0x3b];
    unsigned short pressCallbackIndex_3c_;
    unsigned short holdCallbackIndex_3e_;
    unsigned short releaseCallbackIndex_40_;
    unsigned short longHoldCallbackIndex_42_;
    unsigned short objCountOverride_44_;
    unsigned short unknown_46_;
    signed short unknown1_48_;
    unsigned char unknown_4a_;
    unsigned char unknown_4b_;

#endif
};

// USA: func_ov023_021faed0
extern "C" ARM void func_ov023_021faed0(struct Struct_ov023_021faed0_2* arg0, void* arg1) {
    if ((arg0->flags_c_ & 8) == 0) {
        void** var0 = (void**)GetMenuObjectList_ov011_021849c8(arg1);
        void* var1 = FindMenuObjectById_ov023_021f6880(var0, arg0->spriteSetObjectId_20_);
        void* var2 = GetMenuObjectSpriteSet_ov023_021fad18(var1);
        struct Struct_ov023_021faed0* var3 = (struct Struct_ov023_021faed0*)GetSpriteSetMetatile_ov023_021fa854((char*)var2, arg0->metatileIndex_22_);
        int* var4 = (int*)GetMessageWindow_020421a0();

        if (var3 != 0) {
#if defined(jpn)
            int var5 = 0;
            signed char var6 = var3->unknown_25_;
            signed char var7 = var3->unknown_26_;
            if (arg0->unknown_4e_ != 0) var5 = 0x1000;
            var3->unknown_22_ = (unsigned char)arg0->firstObjIndex_24_;
            var3->unknown_14_ = arg0->positionX_28_ + var5;
            var3->unknown_18_ = arg0->positionY_2c_ + var5;
            signed char var8 = arg0->paletteIndex_38_;
            if (var8 >= 0) var3->unknown_25_ = var8 & 0xf;
            signed char var9 = arg0->priority_39_;
            if (var9 >= 0) var3->unknown_26_ = var9 & 3;
            ((OBJSpriteSet*)(var2))->DrawMetatile((OBJSpriteSet::Metatile*)(var3));
            var3->unknown_14_ = arg0->positionX_28_;
            var3->unknown_18_ = arg0->positionY_2c_;
            arg0->unknown_4e_ = 0;
            var3->unknown_25_ = var6;
            var3->unknown_26_ = var7;
            int var10 = arg0->unknown_44_;
            if (arg0->unknown_48_ != -1) {
                int var11 = *(int*)((char*)var4 + 0x10c) >= 2;
                if (var11) var10 = arg0->unknown_48_;
            }
            if (var10 >= 0) {
                func_0203bd08();
                struct Struct_ov000_021700dc { unsigned int unknown_0_; unsigned int unknown_4_; };
                Struct_ov000_021700dc* var12 = (Struct_ov000_021700dc*)func_0203be40();
                unsigned int var13 = var12[arg0->firstObjIndex_24_].unknown_0_ & 0x3fff3fff;
                var13 |= var10;
                var12[arg0->firstObjIndex_24_].unknown_0_ = var13;
            }

#else
            int var14 = 0, var15 = 0;
            if (arg0->unknown_4a_ != 0) {
                var14 = 0x1000;
                var15 = 0x1000;
            } else if (arg0->unknown_4b_ != 0) {
                var14 = -0x1000;
                var15 = 0x1000;
            }

            signed char var16 = var3->unknown_25_;
            signed char var17 = var3->unknown_26_;
            var3->unknown_22_ = (unsigned char)arg0->firstObjIndex_24_;
            var3->unknown_14_ = arg0->positionX_28_ + var14;
            var3->unknown_18_ = arg0->positionY_2c_ + var15;
            signed char var18 = arg0->paletteIndex_38_;
            if (var18 >= 0) var3->unknown_25_ = var18 & 0xf;
            signed char var19 = arg0->priority_39_;
            if (var19 >= 0) var3->unknown_26_ = var19 & 3;

            unsigned short var20 = arg0->objCountOverride_44_;
            if (arg0->unknown_46_ != 0) {
                int var21 = *(int*)((char*)var4 + 0x14c) >= 2;
                if (var21) var20 = arg0->unknown_46_;
            }
            if (var20 != 0) var3->unknown_0_ = var20;

            int var22 = *(int*)((char*)var4 + 0x14c) >= 2;
            if (var22 && arg0->unknown_3a_ != 0) {
                unsigned short var23 = var3->unknown_0_;
                if (var23 > 2) {
                    var3->unknown_0_ = var23 - 2;
                    ((OBJSpriteSet*)(var2))->DrawMetatile((OBJSpriteSet::Metatile*)(var3));
                    var3->unknown_0_ = var23;
                }
            } else {
                ((OBJSpriteSet*)(var2))->DrawMetatile((OBJSpriteSet::Metatile*)(var3));
            }

            var3->unknown_14_ = arg0->positionX_28_;
            var3->unknown_18_ = arg0->positionY_2c_;
            arg0->unknown_4a_ = 0;
            arg0->unknown_4b_ = 0;
            var3->unknown_25_ = var16;
            var3->unknown_26_ = var17;
#endif

        }
    }

    if ((arg0->flags_c_ & 0x10) == 0) {
        unsigned char var24 = g_touchInput.pressed_;
        int var25 = 0;
        if (g_touchInput.isRepeatValid_ != 0 &&
            g_touchInput.currentReading_.isHeld != 0) {
            var25 = 1;
        }
        unsigned char var26 = g_touchInput.released_;
        GameState* var27 = GameState::GetInstance();
        int var28 = var27->GetEffectiveDeltaTime();
        int var29 = 0;

        if (var24 != 0 && (arg0->flags_c_ & 0x20) == 0) {
            var29 = arg0->pressCallbackIndex_3c_;
            arg0->flags_c_ |= 0x20;
            arg0->unknown1_48_ = 0x1f4;
            goto DONE;
        }
        if (var25 != 0 && (arg0->flags_c_ & 0x20) != 0) {
            signed short var30 = arg0->unknown1_48_;
            var29 = arg0->holdCallbackIndex_3e_;
            if (var30 > 0) {
                arg0->unknown1_48_ = var30 - var28;
                goto DONE;
            }
            unsigned short var31 = arg0->longHoldCallbackIndex_42_;
            if (var31 != 0) var29 = var31;
            goto DONE;
        }
        if (var26 != 0 && (arg0->flags_c_ & 0x20) != 0) {
            var29 = arg0->releaseCallbackIndex_40_;
            goto DONE;
        }
        arg0->flags_c_ &= ~0x20;

DONE:
        if (var29 == 0) return;

        int var32, var33;
        g_touchInput.GetTouchPoint(&var32, &var33);
        int var34 = (arg0->positionX_28_ >> 12) + arg0->touchOffsetX_30_;
        int var35 = (arg0->positionY_2c_ >> 12) + arg0->touchOffsetY_32_;
        int var36 = var34 + arg0->touchWidth_34_;
        int var37 = var35 + arg0->touchHeight_36_;
        int var38 = var33;
        int var39 = 0;
        if (var34 <= var32 && var32 < var36 && var35 <= var38 && var38 < var37) var39 = 1;

        if (var39 != 0) {
            if (var29 == 0) return;
            if (arg0->flags_c_ & 0x40) {
                PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
            }
            StartMenuCallback_ov011_02184a40(arg1, var29);
        } else {
            arg0->flags_c_ &= ~0x20;
        }
    }
}
