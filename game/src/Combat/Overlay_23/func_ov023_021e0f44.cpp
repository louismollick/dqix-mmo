#include <globaldefs.h>
#include "Resource/StringList.h"

struct Struct_ov023_021e0f44_2 {
    char unknown_0_[0xe0];
};

struct Struct_ov023_021e0f44_4 {
    char unknown_0_[0x16];
    unsigned char flags_16_;
    unsigned char unknown_17_;
};

struct Struct_ov023_021e0f44 {
    int unknown_0_;
    Struct_ov023_021e0f44_2* pTextWindow_4_;
    char unknown_8_[0x12 - 8];
    short unknown_12_;
    char unknown_14_[0x4c - 0x14];
};

struct Struct_ov023_021e0f44_3 {
    char unknown_0_[0xbc];
    short monsterIds_bc_[3];
    short monsterCount_c2_;
    char unknown_c4_[0xcc - 0xc4];
    Struct_ov023_021e0f44 layout_cc_;
#if defined(jpn)
    char unknown_118_[0x6d8 - 0x118];
#else
    char unknown1_118_[0x75c - 0x118];
#endif

    unsigned int characterDataOffset_75c_;
    char unknown_760_[0x774 - 0x760];
    unsigned short flags_774_;
};

struct Struct_0201099c_3;
struct Struct_ov023_021db45c;

struct Struct_ov023_021ff9e0_15 {
#if defined(jpn)
    struct Struct_0201099c_3* pStringList_14_;
    char unknown1_4_[8];
    int paletteIndex_c_;
    int unknown1_10_;
    void* pCharacterData_4_;
    int unknown1_18_;
    Struct_ov023_021e0f44_3* pItemInfoPanel_20_;
    char unknown1_20_[8];
    struct Struct_0201099c_3* pMonsterNameList_28_;

#else
    void* unknown_0_;
    void* pCharacterData_4_;
    void* unknown_8_;
    int paletteIndex_c_;
    int unknown_10_;
    struct Struct_0201099c_3* pStringList_14_;
    int unknown_18_;
    int unknown_1c_;
    Struct_ov023_021e0f44_3* pItemInfoPanel_20_;
    void* unknown_24_;
    struct Struct_0201099c_3* pMonsterNameList_28_;

#endif
};
extern "C" Struct_ov023_021ff9e0_15 data_ov023_021ff9e0;
extern "C" const short data_ov023_021fd5a8[2] __attribute__((aligned(4)));

extern "C" void InitTextWindow_0204c684(Struct_ov023_021e0f44_2* textWindow);
extern "C" int func_ov023_021ddc34(void* arg0, short arg1, short arg2, short arg3, short arg4);
extern "C" void __clear(void* arg0, unsigned long arg1);
extern "C" Struct_ov023_021e0f44_4* FindLayoutGroup_ov023_021db4e4(Struct_ov023_021e0f44* layout, int groupId);
extern "C" void SetLayoutGroupText_ov023_021e23d0(void* layout, int groupId, int text, unsigned char fontSize, unsigned char colorIndex);
extern "C" void CopyCapitalizedText_0206819c(const char* text, char* outText, int font);
extern "C" void MoveTextWindowToLayoutGroup_ov023_021db45c(void* layout, struct Struct_ov023_021db45c* textWindow, int groupId, short* outGroupX, short* outGroupY);
extern "C" void DrawLayoutElements_ov023_021e257c(Struct_ov023_021e0f44* layout);
extern "C" void SetLayoutGroupPosition_ov023_021db544(void* layout, void* groupId, int x, int y);
extern "C" unsigned int LoadTextWindowToItemInfoPanelBG_ov023_021ddc98(Struct_ov023_021e0f44_2* textWindow, unsigned int characterDataOffset, unsigned short paletteIndex, int isMainBG1);

#define SHOW_ELEMENT(layout, id)                                         \
    {                                                                    \
        Struct_ov023_021e0f44_4* element = FindLayoutGroup_ov023_021db4e4(layout, id); \
        if (element != NULL)                                             \
            element->flags_16_ |= 1;                                        \
    }

#define HIDE_ELEMENT(layout, id)                                         \
    {                                                                    \
        Struct_ov023_021e0f44_4* element = FindLayoutGroup_ov023_021db4e4(layout, id); \
        if (element != NULL)                                             \
            element->flags_16_ &= ~1;                                       \
    }

// USA: DrawItemInfoPanelMonsters_ov023_021e0f44
extern "C" ARM void DrawItemInfoPanelMonsters_ov023_021e0f44(Struct_ov023_021e0f44_3* panel)
{
    Struct_ov023_021e0f44_2 textWindow;
    InitTextWindow_0204c684(&textWindow);
    if (!func_ov023_021ddc34(&textWindow, 0, 0, 0x1c, 3))
        return;
    if (!(panel->flags_774_ & 0x400))
    {
#if defined(jpn)

#else
        char capitalizedNames[2][0x80] = {0};
#endif

        const char* emptyText = ((StringList*)(data_ov023_021ff9e0.pStringList_14_))->GetString(0x1f);
        const char* overflowText = ((StringList*)(data_ov023_021ff9e0.pStringList_14_))->GetString(0x1e);
        SHOW_ELEMENT(&panel->layout_cc_, 0xe);
        SHOW_ELEMENT(&panel->layout_cc_, 0xd);
        SetLayoutGroupText_ov023_021e23d0(&panel->layout_cc_, 0xb, (int)emptyText, 10, 15);
        SetLayoutGroupText_ov023_021e23d0(&panel->layout_cc_, 0xc, (int)emptyText, 10, 15);
        SetLayoutGroupText_ov023_021e23d0(&panel->layout_cc_, 0xd, (int)overflowText, 10, 15);
        int i = 0;
        short monsterCount = data_ov023_021ff9e0.pItemInfoPanel_20_->monsterCount_c2_;
        for (; i < monsterCount; i++)
        {
            if (i >= 2)
                break;
            const char* monsterName = ((StringList*)(data_ov023_021ff9e0.pMonsterNameList_28_))->GetString(data_ov023_021ff9e0.pItemInfoPanel_20_->monsterIds_bc_[i]);
            if (monsterName != NULL)
            {
#if defined(jpn)
                SetLayoutGroupText_ov023_021e23d0(&panel->layout_cc_, data_ov023_021fd5a8[i], (int)monsterName, 10, 15);
#else
                CopyCapitalizedText_0206819c(monsterName, capitalizedNames[i], 0);
                SetLayoutGroupText_ov023_021e23d0(&panel->layout_cc_, data_ov023_021fd5a8[i], (int)capitalizedNames[i], 10, 15);
#endif

            }
        }
        if (monsterCount != 3)
            HIDE_ELEMENT(&panel->layout_cc_, 0xd);
        short groupY;
        short groupX;
        MoveTextWindowToLayoutGroup_ov023_021db45c(&panel->layout_cc_, (Struct_ov023_021db45c*)&textWindow, 0xe, &groupX, &groupY);
        if (data_ov023_021ff9e0.pCharacterData_4_ != NULL)
        {
            panel->layout_cc_.pTextWindow_4_ = &textWindow;
            panel->layout_cc_.unknown_12_ = 1;
            DrawLayoutElements_ov023_021e257c(&panel->layout_cc_);
        }
        SetLayoutGroupPosition_ov023_021db544(&panel->layout_cc_, (void*)0xe, groupX, groupY);
        HIDE_ELEMENT(&panel->layout_cc_, 0xe);
    }
    panel->characterDataOffset_75c_ += LoadTextWindowToItemInfoPanelBG_ov023_021ddc98(&textWindow, panel->characterDataOffset_75c_, data_ov023_021ff9e0.paletteIndex_c_, 0);
}
