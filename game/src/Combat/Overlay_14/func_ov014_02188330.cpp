#if defined(jpn)
#define LOW_REGION(j, u) (j)
#else
#define LOW_REGION(j, u) (u)
#endif
#include <globaldefs.h>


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

struct MenuLayout_02080fa8;
struct MenuLayout_02081164;

extern "C" void ShowMenuLayoutWindowTexts_02080bac(void* menuLayout, int windowId);
extern "C" void SetMenuLayoutTextStringId_0208103c(void* menuLayout, int textId, int stringId);
extern "C" void SetMenuLayoutTextValue_02080fa8(MenuLayout_02080fa8* menuLayout, int textId, int value);
extern "C" int HideMenuLayoutText_02080b2c(void* menuLayout, int textId);
extern "C" void SetMenuLayoutWindowFrameless_02081164(MenuLayout_02081164* menuLayout, int windowId, int isFrameless);

extern "C" {
#if !defined(jpn)
void func_020806d8(Struct_ov000_0217ab8c* arg0, int, int, int, int);
#endif
void OpenMenuLayoutWindow_020813ec(Struct_ov000_0217ab8c* menuLayout, short windowId);
}

extern const short data_ov014_021894cc[3][11];

// USA: OpenDefeatedMonsterListHeaderWindow_ov014_02188330
extern "C" ARM void OpenDefeatedMonsterListHeaderWindow_ov014_02188330(Struct_ov014_02186bc8* defeatedMonsterList)
{
    int hiddenTextRow = 0;
    if (defeatedMonsterList->state_17a_ == 4)
        hiddenTextRow = 1;
    if (defeatedMonsterList->state_17a_ == 3)
        hiddenTextRow = 2;
#if !defined(jpn)
    func_020806d8(defeatedMonsterList->pMenuLayout_c0_, 0, 2, 1, 4);
#endif
    ShowMenuLayoutWindowTexts_02080bac(defeatedMonsterList->pMenuLayout_c0_, 0);
    if (defeatedMonsterList->family_17d_ >= 0)
        SetMenuLayoutTextStringId_0208103c(defeatedMonsterList->pMenuLayout_c0_, 0x2f, (short)(defeatedMonsterList->family_17d_ + 0x1e));

    short defeatedCount = 0;
    Struct_ov014_02184f78* monsterListItem = defeatedMonsterList->pFirstListItem_b8_;
    if (monsterListItem != NULL)
    {
        for (; monsterListItem != NULL; monsterListItem = monsterListItem->pNextItem_0_)
            defeatedCount += monsterListItem->isDefeated_13_1_;
    }

    short totalCount = defeatedMonsterList->totalMonsterCount_180_;
    short completionPercent = 0;
    if (totalCount != 0)
    {
        float completionRate = (float)defeatedCount / (float)totalCount;
        completionRate *= 10000.0f;
        if (completionRate < 100.0f)
            completionRate = 100.0f;
        if (defeatedCount == 0)
            completionRate = 0.0f;
        short percentHundredths = completionRate;
        completionPercent = percentHundredths / 100;
    }
    SetMenuLayoutTextValue_02080fa8((MenuLayout_02080fa8*)defeatedMonsterList->pMenuLayout_c0_, 4, completionPercent);
    SetMenuLayoutTextValue_02080fa8((MenuLayout_02080fa8*)defeatedMonsterList->pMenuLayout_c0_, 5, defeatedCount);
    for (unsigned char i = 0;; i++)
    {
        short hiddenTextId = data_ov014_021894cc[hiddenTextRow][i];
        if (hiddenTextId < 0)
            break;
        HideMenuLayoutText_02080b2c(defeatedMonsterList->pMenuLayout_c0_, hiddenTextId);
    }
    SetMenuLayoutWindowFrameless_02081164((MenuLayout_02081164*)defeatedMonsterList->pMenuLayout_c0_, 0, 1);
    OpenMenuLayoutWindow_020813ec(defeatedMonsterList->pMenuLayout_c0_, 0);
}
