#if defined(jpn)
#define R(j,u) (j)
#define data_ov015_02193d14 data_ov015_02194844
#define data_ov015_02193d2c data_ov015_0219485c
#define data_ov015_02193d38 data_ov015_02194868
#define data_ov027_021dd8e0 data_ov027_021de1a0
#define func_ov014_0218854c func_ov014_0218942c
#define func_ov014_021885bc func_ov014_0218948c
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "Input/Input.h"

struct Struct_ov014_02184f78 {
    Struct_ov014_02184f78* pNextItem_0_;
    const char* pModelName_4_;
    const char* pName_8_;
    short monsterId_c_;
    char unknown_e_[4];
    signed char unknown_12_;
    unsigned char unknown_13_0_ : 1;
    unsigned char isDefeated_13_1_ : 1;
    unsigned char unknown_13_2_ : 6;
    char unknown_14_[6];
    short monsterListId_1a_;
    char unknown_1c_[4];
};

struct Struct_ov006_02158478 {
    Struct_ov006_02158478* unknown_0_;
    void* pBGLayer_4_;
    char unknown_8_[0xa0];
    short unknown_a8_;
    short unknown_aa_;
    short tileX_ac_;
    short tileY_ae_;
    char unknown_b0_[0x30];
};

struct Struct_020974b0 {
    char unknown_0_[0x10];
};

struct Struct_ov014_02186bc8 {
    char unknown_0_[0xa4];
    Struct_020974b0 monsterList_a4_;
    void* pAllocators_b4_;
    Struct_ov014_02184f78* pFirstListItem_b8_;
    Struct_ov014_02184f78* pPageFirstItem_bc_;
    void* pMenuLayout_c0_;
    void* pBGLayers_c4_;
    Struct_ov006_02158478* pTextWindows_c8_;
    void* pCharacterData_cc_;
    short* pCursorTextId_d0_;
    void* pMetatiles_d4_;
    void* pSpriteList_d8_;
    void* pMonsterListEntries_dc_;
    char stringList_e0_[0x18];
    char spriteSet_f8_[0x54];
    char keyRepeat_14c_[0xc];
    unsigned short unknown_158_;
    unsigned char unknown_15a_;
    char unknown_15b_;
    int unknown_15c_;
    int cursorResult_160_;
    int unknown_164_;
    int loadTaskId_168_;
    int bgLoadTaskId_16c_;
    short activeWindowId_170_;
    short unknown_172_;
    short unknown_174_;
    short nameCursorTextId_176_;
    short previousCursorTextId_178_;
    unsigned char state_17a_;
    unsigned char stateStep_17b_;
    unsigned char bgLoadStep_17c_;
    signed char family_17d_;
    unsigned char flags_17e_;
    bool unknown_17f_;
    short totalMonsterCount_180_;
    short unknown_182_[8];
};

struct MenuLayout_0207fdcc_2;
struct SoundEffectManager_02108760;

extern "C" Struct_ov006_02158478* FindMenuLayoutWindow_02081da8(MenuLayout_0207fdcc_2*, int);
extern "C" bool IsTextWindowOpen_0204c7e0(unsigned char*);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760*, int, int);
extern "C" void ClearMenuLayoutWindowHighlights_020804fc(void*, int);

extern "C" {
Struct_ov014_02184f78* func_ov014_021873a0(Struct_ov014_02186bc8* arg0);
Struct_ov014_02184f78* FilterAndSortMonsterList_020974b0(Struct_020974b0* monsterList, int family, int, bool isSortedByName, int, short* outItemCount);
void func_ov014_02187228(Struct_ov014_02186bc8* arg0, Struct_ov014_02184f78* arg1);
void func_ov014_0218854c(Struct_ov014_02186bc8* arg0);
void func_ov014_021885bc(Struct_ov014_02186bc8* arg0);
}

extern char gSoundEffectManager_02108760[];

inline short inline_ov014_02187074(short arg0)
{
    return arg0 * 8;
}

// USA: func_ov014_02187074
extern "C" ARM bool func_ov014_02187074(Struct_ov014_02186bc8* arg0)
{
    bool var0 = false;
    Struct_ov006_02158478* var1 = FindMenuLayoutWindow_02081da8((MenuLayout_0207fdcc_2*)arg0->pMenuLayout_c0_, 4);
    if (var1 != NULL && IsTextWindowOpen_0204c7e0((unsigned char*)var1))
    {
        short var2 = var1->tileY_ae_;
        short var3 = var1->unknown_aa_;
        var2--;
        var3++;
        short var4 = inline_ov014_02187074(var1->tileX_ac_);
        short var5 = inline_ov014_02187074(var2);
        short var6 = var4 + inline_ov014_02187074(var1->unknown_a8_);
        short var7 = var5 + inline_ov014_02187074(var3);
        if (g_touchInput.pressed_)
        {
            int var8;
            int var9;
            g_touchInput.GetTouchPoint(&var8, &var9);
            if (var4 <= var8 && var8 < var6 && var5 <= var9 && var9 < var7)
                var0 = true;
        }
    }
    if (g_keyManager.TestKeysPressed(4))
        var0 = true;
    if (var0)
    {
        Struct_ov014_02184f78* var10 = func_ov014_021873a0(arg0);
        if (var10 == NULL)
            return false;
        if (!var10->isDefeated_13_1_)
        {
            arg0->nameCursorTextId_176_ = -1;
            arg0->previousCursorTextId_178_ = -1;
            var10 = NULL;
        }
        if (arg0->flags_17e_ & 8)
            arg0->flags_17e_ &= ~8;
        else
            arg0->flags_17e_ |= 8;
        short var11 = 0;
        arg0->pFirstListItem_b8_ = FilterAndSortMonsterList_020974b0(&arg0->monsterList_a4_, arg0->family_17d_, -1, (arg0->flags_17e_ & 8) != 0, 0x10, &var11);
        func_ov014_02187228(arg0, var10);
        PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 1, 0);
        ClearMenuLayoutWindowHighlights_020804fc(arg0->pMenuLayout_c0_, 5);
        func_ov014_0218854c(arg0);
        func_ov014_021885bc(arg0);
    }
    return var0;
}
