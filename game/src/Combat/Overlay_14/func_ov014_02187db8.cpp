#if defined(jpn)
#define R(j,u) (j)
#define data_ov001_02164ca4 data_ov001_02166270
#define data_ov028_021d9aa0 data_ov028_021da400
#define func_ov014_0218854c func_ov014_0218942c
#define func_ov014_021885bc func_ov014_0218948c
#define func_ov015_02191f04 func_ov015_02192a48
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "Input/Input.h"

struct Struct_ov014_02184f78 {
    Struct_ov014_02184f78* pNextItem_0_;
};

struct Struct_ov000_0217ab8c {
    char unknown_0_[0x2c];
    void* unknown_2c_;
    char unknown_30_[6];
    short cursorTextId_36_;
    unsigned char unknown_38_;
    char unknown_39_;
    unsigned char unknown_3a_;
    char unknown_3b_[5];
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
    Struct_ov000_0217ab8c* pMenuLayout_c0_;
    void* pBGLayers_c4_;
    void* pTextWindows_c8_;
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
struct KeyRepeat_02081f20_2;
struct Struct_ov014_02186bc8_3;

extern "C" short GetMenuLayoutWindowFirstSelectableTextId_02080468(void* menuLayout, int windowId);
extern "C" void ResetKeyRepeat_0208203c(KeyRepeat_02081f20_2*);
extern "C" void CloseMenuLayoutWindow_0207fdcc(MenuLayout_0207fdcc_2*, int);
extern "C" int IsDefeatedMonsterListCancelPressed_ov014_02186ff0(char*);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760*, int, int);
extern "C" short CountDefeatedMonsterListItems_ov014_021874f8(Struct_ov014_02186bc8_3*);

extern "C" {
Struct_ov014_02184f78* FilterAndSortMonsterList_020974b0(Struct_020974b0* monsterList, int family, int, bool isSortedByName, int, short* outItemCount);
void OpenDefeatedMonsterListHeaderWindow_ov014_02188330(Struct_ov014_02186bc8* defeatedMonsterList);
void OpenMenuLayoutWindow_020813ec(Struct_ov000_0217ab8c* menuLayout, short windowId);
bool IsDefeatedMonsterListConfirmPressed_ov014_02186f10(Struct_ov014_02186bc8* defeatedMonsterList);
}

extern char gSoundEffectManager_02108760[];

// USA: func_ov014_02187db8
extern "C" ARM void func_ov014_02187db8(Struct_ov014_02186bc8* arg0)
{
    if (arg0->stateStep_17b_ == 0)
    {
        if (!(arg0->flags_17e_ & 0x10))
        {
            arg0->activeWindowId_170_ = 2;
            if (arg0->unknown_174_ < 0)
                arg0->unknown_174_ = GetMenuLayoutWindowFirstSelectableTextId_02080468(arg0->pMenuLayout_c0_, arg0->activeWindowId_170_);
            OpenMenuLayoutWindow_020813ec(arg0->pMenuLayout_c0_, arg0->activeWindowId_170_);
            arg0->family_17d_ = arg0->unknown_174_ - 0xb;
            short var0 = 0;
            arg0->pFirstListItem_b8_ = FilterAndSortMonsterList_020974b0(&arg0->monsterList_a4_, arg0->family_17d_, -1, (arg0->flags_17e_ & 8) != 0, 0x10, &var0);
            arg0->pPageFirstItem_bc_ = arg0->pFirstListItem_b8_;
            OpenDefeatedMonsterListHeaderWindow_ov014_02188330(arg0);
            arg0->stateStep_17b_++;
        }
    }
    else if (arg0->stateStep_17b_ == 1)
    {
        arg0->pCursorTextId_d0_ = &arg0->unknown_174_;
        arg0->family_17d_ = arg0->unknown_174_ - 0xb;
        if (arg0->cursorResult_160_ != 0 || arg0->previousCursorTextId_178_ != *arg0->pCursorTextId_d0_)
        {
            short var1 = 0;
            arg0->pFirstListItem_b8_ = FilterAndSortMonsterList_020974b0(&arg0->monsterList_a4_, arg0->family_17d_, -1, (arg0->flags_17e_ & 8) != 0, 0x10, &var1);
            arg0->pPageFirstItem_bc_ = arg0->pFirstListItem_b8_;
            OpenDefeatedMonsterListHeaderWindow_ov014_02188330(arg0);
        }
        if (IsDefeatedMonsterListConfirmPressed_ov014_02186f10(arg0))
        {
            PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 1, 0);
            ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2*)arg0->keyRepeat_14c_);
            if (CountDefeatedMonsterListItems_ov014_021874f8((Struct_ov014_02186bc8_3*)arg0) != 0)
            {
                CloseMenuLayoutWindow_0207fdcc((MenuLayout_0207fdcc_2*)arg0->pMenuLayout_c0_, arg0->activeWindowId_170_);
                arg0->pCursorTextId_d0_ = NULL;
                arg0->state_17a_ = 4;
                arg0->stateStep_17b_ = 0;
                arg0->flags_17e_ |= 0x10;
            }
        }
        else if (IsDefeatedMonsterListCancelPressed_ov014_02186ff0((char*)arg0))
        {
            CloseMenuLayoutWindow_0207fdcc((MenuLayout_0207fdcc_2*)arg0->pMenuLayout_c0_, arg0->activeWindowId_170_);
            arg0->unknown_174_ = -1;
            arg0->family_17d_ = -1;
            arg0->state_17a_ = 2;
            arg0->stateStep_17b_ = 0;
        }
        else if (g_keyManager.TestKeysPressed(0x800))
        {
            CloseMenuLayoutWindow_0207fdcc((MenuLayout_0207fdcc_2*)arg0->pMenuLayout_c0_, arg0->activeWindowId_170_);
            arg0->unknown_174_ = -1;
            arg0->family_17d_ = -1;
            arg0->state_17a_ = 5;
            arg0->stateStep_17b_ = 0;
        }
    }
}
