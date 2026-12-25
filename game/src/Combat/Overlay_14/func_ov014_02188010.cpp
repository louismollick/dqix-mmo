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

struct Struct_020a95a4_5;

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
    char unknown_0_[0x48];
    Struct_ov014_02184f78* pMonsterListItem_48_;
    Struct_ov014_02184f78* pPreviousMonsterListItem_4c_;
    char unknown_50_[0x31];
    unsigned char flags_81_;
    unsigned char unknown_82_0_ : 1;
    unsigned char unknown_82_1_ : 1;
    unsigned char unknown_82_2_ : 1;
    unsigned char isFirstMonsterLoading_82_3_ : 1;
    unsigned char unknown_82_4_ : 4;
    char unknown_83_[0x21];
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
struct KeyRepeat_02081f20_2;
struct Struct_ov014_02187450;
struct Struct_ov014_02187450_2;
struct Struct_ov014_02184f10;

extern "C" short GetMenuLayoutWindowFirstSelectableTextId_02080468(void* menuLayout, int windowId);
extern "C" void ResetKeyRepeat_0208203c(KeyRepeat_02081f20_2*);
extern "C" void CloseMenuLayoutWindow_0207fdcc(MenuLayout_0207fdcc_2*, int);
extern "C" int IsDefeatedMonsterListCancelPressed_ov014_02186ff0(char*);
extern "C" Struct_020a95a4_5* func_ov014_02187450(Struct_ov014_02187450*, Struct_ov014_02187450_2*);
extern "C" void func_ov014_02184f10(Struct_ov014_02184f10*, int, int);
extern "C" void func_ov014_02184e3c(unsigned char*);

extern "C" {
void OpenDefeatedMonsterListHeaderWindow_ov014_02188330(Struct_ov014_02186bc8* defeatedMonsterList);
void func_ov014_021884cc(Struct_ov014_02186bc8* arg0);
void func_ov014_0218854c(Struct_ov014_02186bc8* arg0);
void func_ov014_021885bc(Struct_ov014_02186bc8* arg0);
Struct_ov014_02184f78* func_ov014_021873a0(Struct_ov014_02186bc8* arg0);
void func_ov014_02184f78(Struct_ov014_02186bc8* arg0, Struct_ov014_02184f78* arg1, Struct_020a95a4_5* arg2, bool arg3);
bool func_ov014_02187074(Struct_ov014_02186bc8* arg0);
void func_ov014_021872dc(Struct_ov014_02186bc8* arg0, int arg1);
bool IsDefeatedMonsterListConfirmPressed_ov014_02186f10(Struct_ov014_02186bc8* defeatedMonsterList);
void func_ov014_02184dcc(Struct_ov014_02186bc8* arg0);
void func_ov014_02184d08(Struct_ov014_02186bc8* arg0);
}

static inline Struct_020a95a4_5* inline_ov014_02188010(Struct_ov014_02186bc8* arg0, Struct_ov014_02184f78* arg1)
{
    return func_ov014_02187450((Struct_ov014_02187450*)arg0, (Struct_ov014_02187450_2*)arg1);
}

static inline void inline_ov014_02188010_2(Struct_ov014_02186bc8* arg0, Struct_ov014_02184f78* arg1, Struct_020a95a4_5* arg2)
{
    func_ov014_02184f10((Struct_ov014_02184f10*)arg0, (int)arg1, (int)arg2);
}

// USA: UpdateDefeatedMonsterNameList_ov014_02188010
extern "C" ARM void UpdateDefeatedMonsterNameList_ov014_02188010(Struct_ov014_02186bc8* defeatedMonsterList)
{
    if (defeatedMonsterList->stateStep_17b_ == 0)
    {
        if (defeatedMonsterList->flags_17e_ & 0x10)
            return;
        defeatedMonsterList->pPageFirstItem_bc_ = defeatedMonsterList->pFirstListItem_b8_;
        OpenDefeatedMonsterListHeaderWindow_ov014_02188330(defeatedMonsterList);
        func_ov014_021884cc(defeatedMonsterList);
        func_ov014_0218854c(defeatedMonsterList);
        defeatedMonsterList->activeWindowId_170_ = 5;
        defeatedMonsterList->nameCursorTextId_176_ = GetMenuLayoutWindowFirstSelectableTextId_02080468(defeatedMonsterList->pMenuLayout_c0_, defeatedMonsterList->activeWindowId_170_);
        func_ov014_021885bc(defeatedMonsterList);
        ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2*)defeatedMonsterList->keyRepeat_14c_);
        defeatedMonsterList->pCursorTextId_d0_ = NULL;
        defeatedMonsterList->stateStep_17b_++;
        defeatedMonsterList->pMonsterListItem_48_ = NULL;
        defeatedMonsterList->pPreviousMonsterListItem_4c_ = NULL;
        Struct_ov014_02184f78* firstMonsterListItem = func_ov014_021873a0(defeatedMonsterList);
        func_ov014_02184f78(defeatedMonsterList, firstMonsterListItem, inline_ov014_02188010(defeatedMonsterList, firstMonsterListItem), true);
        defeatedMonsterList->isFirstMonsterLoading_82_3_ = true;
    }
    else if (defeatedMonsterList->stateStep_17b_ == 1)
    {
        defeatedMonsterList->pCursorTextId_d0_ = &defeatedMonsterList->nameCursorTextId_176_;
        if (func_ov014_02187074(defeatedMonsterList))
        {
            if (defeatedMonsterList->previousCursorTextId_178_ < 0)
            {
                Struct_ov014_02184f78* sortedMonsterListItem = func_ov014_021873a0(defeatedMonsterList);
                if (sortedMonsterListItem->isDefeated_13_1_)
                    inline_ov014_02188010_2(defeatedMonsterList, sortedMonsterListItem, inline_ov014_02188010(defeatedMonsterList, sortedMonsterListItem));
                defeatedMonsterList->previousCursorTextId_178_ = *defeatedMonsterList->pCursorTextId_d0_;
            }
            return;
        }
        if (defeatedMonsterList->cursorResult_160_ != 0 || defeatedMonsterList->previousCursorTextId_178_ != *defeatedMonsterList->pCursorTextId_d0_)
        {
            if (defeatedMonsterList->cursorResult_160_ & 0x10)
                func_ov014_021872dc(defeatedMonsterList, 1);
            else if (defeatedMonsterList->cursorResult_160_ & 0x20)
                func_ov014_021872dc(defeatedMonsterList, -1);
            func_ov014_021885bc(defeatedMonsterList);
            Struct_ov014_02184f78* newMonsterListItem = func_ov014_021873a0(defeatedMonsterList);
            inline_ov014_02188010_2(defeatedMonsterList, newMonsterListItem, inline_ov014_02188010(defeatedMonsterList, newMonsterListItem));
        }
        if (IsDefeatedMonsterListConfirmPressed_ov014_02186f10(defeatedMonsterList))
        {
            if (defeatedMonsterList->flags_17e_ & 0x40)
            {
                Struct_ov014_02184f78* confirmedMonsterListItem = func_ov014_021873a0(defeatedMonsterList);
                inline_ov014_02188010_2(defeatedMonsterList, confirmedMonsterListItem, inline_ov014_02188010(defeatedMonsterList, confirmedMonsterListItem));
            }
            else
                func_ov014_02184e3c((unsigned char*)defeatedMonsterList);
        }
        else if (g_keyManager.TestKeysPressed(0x800))
            func_ov014_02184dcc(defeatedMonsterList);
        else if (IsDefeatedMonsterListCancelPressed_ov014_02186ff0((char*)defeatedMonsterList))
        {
            defeatedMonsterList->flags_81_ &= ~4;
            if (defeatedMonsterList->family_17d_ >= 0)
                defeatedMonsterList->state_17a_ = 3;
            if (defeatedMonsterList->family_17d_ < 0)
                defeatedMonsterList->state_17a_ = 2;
            defeatedMonsterList->pMonsterListItem_48_ = NULL;
            defeatedMonsterList->pPreviousMonsterListItem_4c_ = NULL;
            defeatedMonsterList->flags_17e_ |= 0x10;
            CloseMenuLayoutWindow_0207fdcc((MenuLayout_0207fdcc_2*)defeatedMonsterList->pMenuLayout_c0_, defeatedMonsterList->activeWindowId_170_);
            defeatedMonsterList->stateStep_17b_ = 0;
            defeatedMonsterList->pCursorTextId_d0_ = NULL;
            CloseMenuLayoutWindow_0207fdcc((MenuLayout_0207fdcc_2*)defeatedMonsterList->pMenuLayout_c0_, 4);
            CloseMenuLayoutWindow_0207fdcc((MenuLayout_0207fdcc_2*)defeatedMonsterList->pMenuLayout_c0_, 3);
            func_ov014_02184d08(defeatedMonsterList);
        }
    }
}
