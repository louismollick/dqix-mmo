#include <globaldefs.h>

struct Struct_ov023_021df558_2 {
    char unknown_0_[0xe0];
};

struct Struct_ov023_021df558_5 {
    char unknown_0_[0x16];
    unsigned char flags_16_;
    unsigned char unknown_17_;
};

struct Struct_ov023_021df558 {
    int unknown_0_;
    Struct_ov023_021df558_2* pTextWindow_4_;
    char unknown_8_[0x12 - 8];
    short unknown_12_;
    char unknown_14_[0x48 - 0x14];
    short lineHeight_48_;
    short unknown_4a_;
};

struct Struct_ov023_021df558_3 {
    void* unknown_0_;
    int unknown_4_;
    unsigned int category_8_0_ : 4;
    unsigned int unknown_8_4_ : 5;
    unsigned int unknown_9_1_ : 3;
    unsigned int unknown_9_4_ : 6;
    unsigned int unknown_a_2_ : 1;
    unsigned int unknown_a_3_ : 13;
    unsigned int unknown_c_;
    unsigned int unknown_10_;
    int unknown_14_;
    short unknown_18_;
    unsigned short sellPrice_1a_;
    char unknown_1c_[0x20 - 0x1c];
};

struct Struct_ov023_021df558_4 {
    char unknown_0_[0x4c];
    Struct_ov023_021df558_3* pItemData_4c_;
    char unknown_50_[0xcc - 0x50];
    Struct_ov023_021df558 layout_cc_;
#if defined(jpn)
    char unknown1_118_[0x62c - 0x118];
    char descriptionText_62c_[0x6d8 - 0x62c];
#else
    char unknown_118_[0x630 - 0x118];
    char descriptionText_630_[0x75c - 0x630];
#endif

    unsigned int characterDataOffset_75c_;
};

struct Struct_ov023_021db45c;

struct Struct_ov023_021ff9e0_13 {
#if defined(jpn)
    void* unknown_0_;
    int unknown_4_;
    int descriptionPaletteIndex_18_;
    int unknown_c_;
    void* unknown_10_;
    void* pCharacterData_4_;
    void* unknown_18_;
#else
    void* unknown1_0_;
    void* pCharacterData_4_;
    void* unknown_8_;
    int unknown1_c_;
    int unknown1_10_;
    void* unknown_14_;
    int descriptionPaletteIndex_18_;
#endif

};
extern "C" Struct_ov023_021ff9e0_13 data_ov023_021ff9e0;

extern "C" void InitTextWindow_0204c684(Struct_ov023_021df558_2* textWindow);
extern "C" int func_ov023_021ddc34(void* arg0, short arg1, short arg2, short arg3, short arg4);
extern "C" void __clear(void* arg0, unsigned long arg1);
extern "C" void* GetMessageWindow_020421a0();
extern "C" void func_02046608(void* arg0, int, const char* arg2, char* arg3, int, int, unsigned char);
extern "C" Struct_ov023_021df558_5* FindLayoutGroup_ov023_021db4e4(Struct_ov023_021df558* layout, int groupId);
extern "C" void SetLayoutGroupText_ov023_021e23d0(void* layout, int groupId, int text, unsigned char fontSize, unsigned char colorIndex);
extern "C" void MoveTextWindowToLayoutGroup_ov023_021db45c(void* layout, struct Struct_ov023_021db45c* textWindow, int groupId, short* outGroupX, short* outGroupY);
extern "C" void DrawLayoutElements_ov023_021e257c(Struct_ov023_021df558* layout);
extern "C" void SetLayoutGroupPosition_ov023_021db544(void* layout, void* groupId, int x, int y);
extern "C" unsigned int LoadTextWindowToItemInfoPanelBG_ov023_021ddc98(Struct_ov023_021df558_2* textWindow, unsigned int characterDataOffset, unsigned short paletteIndex, int isMainBG1);
extern "C" unsigned short GetItemBuyPrice_020de194(void* item);
extern "C" void SetLayoutGroupNumber_ov023_021e24b0(void* layout, int groupId, int number, unsigned char fontSize, unsigned char colorIndex,
                              unsigned char isRightAligned, unsigned char digitCount, unsigned char hasPlusSign, unsigned char isZeroPadded);

#define SHOW_ELEMENT(layout, id)                                           \
    {                                                                      \
        Struct_ov023_021df558_5* element = FindLayoutGroup_ov023_021db4e4(layout, id); \
        if (element != NULL)                                               \
            element->flags_16_ |= 1;                                          \
    }

#define HIDE_ELEMENT(layout, id)                                           \
    {                                                                      \
        Struct_ov023_021df558_5* element = FindLayoutGroup_ov023_021db4e4(layout, id); \
        if (element != NULL)                                               \
            element->flags_16_ &= ~1;                                         \
    }

static inline int inline_ov023_021df558(const Struct_ov023_021df558_3* arg0)
{
    return arg0->category_8_0_ <= 7 ? 1 : 0;
}

// USA: DrawItemInfoPanelDescriptionAndPrices_ov023_021df558
extern "C" ARM void DrawItemInfoPanelDescriptionAndPrices_ov023_021df558(Struct_ov023_021df558_4* panel)
{
    Struct_ov023_021df558_2 textWindow;
    InitTextWindow_0204c684(&textWindow);
    if (func_ov023_021ddc34(&textWindow, 0, 0, 0xe, 8))
    {
        Struct_ov023_021df558_3* itemData = panel->pItemData_4c_;
        if (itemData != NULL)
        {
            short rowGroupId = 0x14;
            short textGroupId = 4;
            if (inline_ov023_021df558(itemData))
            {
                rowGroupId = 0x1c;
                textGroupId = 7;
            }
#if defined(jpn)
            SetLayoutGroupText_ov023_021e23d0(&panel->layout_cc_, textGroupId, (int)panel->descriptionText_62c_, 12, 15);
#else
            char formattedDescription[0x100] = {0};
            func_02046608(GetMessageWindow_020421a0(), 10, panel->descriptionText_630_, formattedDescription, 0x68, 0, 0);
            SetLayoutGroupText_ov023_021e23d0(&panel->layout_cc_, textGroupId, (int)formattedDescription, 10, 15);
#endif

            SHOW_ELEMENT(&panel->layout_cc_, rowGroupId);
            short descriptionY;
            short descriptionX;
            MoveTextWindowToLayoutGroup_ov023_021db45c(&panel->layout_cc_, (Struct_ov023_021db45c*)&textWindow, rowGroupId, &descriptionX, &descriptionY);
            if (data_ov023_021ff9e0.pCharacterData_4_ != NULL)
            {
                panel->layout_cc_.pTextWindow_4_ = &textWindow;
                panel->layout_cc_.unknown_12_ = 1;
#if defined(jpn)

#else
                panel->layout_cc_.lineHeight_48_ = 0xe;
#endif

                DrawLayoutElements_ov023_021e257c(&panel->layout_cc_);
            }
            SetLayoutGroupPosition_ov023_021db544(&panel->layout_cc_, (void*)rowGroupId, descriptionX, descriptionY);
            HIDE_ELEMENT(&panel->layout_cc_, rowGroupId);
        }
        panel->characterDataOffset_75c_ += LoadTextWindowToItemInfoPanelBG_ov023_021ddc98(&textWindow, panel->characterDataOffset_75c_, data_ov023_021ff9e0.descriptionPaletteIndex_18_, 0);
    }
    if (inline_ov023_021df558(panel->pItemData_4c_))
        return;
    if (func_ov023_021ddc34(&textWindow, 0, 0, 8, 2))
    {
        Struct_ov023_021df558_3* buyItemData = panel->pItemData_4c_;
        SHOW_ELEMENT(&panel->layout_cc_, 0x10);
        if (buyItemData->category_8_0_ == 9 || GetItemBuyPrice_020de194(buyItemData) == 0)
        {
            HIDE_ELEMENT(&panel->layout_cc_, 5);
            HIDE_ELEMENT(&panel->layout_cc_, 0x17);
            SHOW_ELEMENT(&panel->layout_cc_, 0x19);
        }
        else
        {
            SetLayoutGroupNumber_ov023_021e24b0(&panel->layout_cc_, 5, GetItemBuyPrice_020de194(buyItemData), 8, 15, 1, 6, 0, 0);
            SHOW_ELEMENT(&panel->layout_cc_, 5);
            SHOW_ELEMENT(&panel->layout_cc_, 0x17);
            HIDE_ELEMENT(&panel->layout_cc_, 0x19);
        }
        short buyPriceY;
        short buyPriceX;
        MoveTextWindowToLayoutGroup_ov023_021db45c(&panel->layout_cc_, (Struct_ov023_021db45c*)&textWindow, 0x10, &buyPriceX, &buyPriceY);
        if (data_ov023_021ff9e0.pCharacterData_4_ != NULL)
        {
            panel->layout_cc_.pTextWindow_4_ = &textWindow;
            panel->layout_cc_.unknown_12_ = 1;
            DrawLayoutElements_ov023_021e257c(&panel->layout_cc_);
        }
        SetLayoutGroupPosition_ov023_021db544(&panel->layout_cc_, (void*)0x10, buyPriceX, buyPriceY);
        HIDE_ELEMENT(&panel->layout_cc_, 0x10);
        panel->characterDataOffset_75c_ += LoadTextWindowToItemInfoPanelBG_ov023_021ddc98(&textWindow, panel->characterDataOffset_75c_, data_ov023_021ff9e0.descriptionPaletteIndex_18_, 0);
    }
    if (func_ov023_021ddc34(&textWindow, 0, 0, 8, 2))
    {
        Struct_ov023_021df558_3* sellItemData = panel->pItemData_4c_;
        SHOW_ELEMENT(&panel->layout_cc_, 0x12);
        unsigned short sellPrice;
        if (sellItemData->category_8_0_ == 9 || (sellPrice = sellItemData->sellPrice_1a_) == 0)
        {
            HIDE_ELEMENT(&panel->layout_cc_, 6);
            HIDE_ELEMENT(&panel->layout_cc_, 0x18);
            SHOW_ELEMENT(&panel->layout_cc_, 0x1a);
        }
        else
        {
            SetLayoutGroupNumber_ov023_021e24b0(&panel->layout_cc_, 6, sellPrice, 8, 15, 1, 6, 0, 0);
            SHOW_ELEMENT(&panel->layout_cc_, 6);
            SHOW_ELEMENT(&panel->layout_cc_, 0x18);
            HIDE_ELEMENT(&panel->layout_cc_, 0x1a);
        }
        short sellPriceY;
        short sellPriceX;
        MoveTextWindowToLayoutGroup_ov023_021db45c(&panel->layout_cc_, (Struct_ov023_021db45c*)&textWindow, 0x12, &sellPriceX, &sellPriceY);
        if (data_ov023_021ff9e0.pCharacterData_4_ != NULL)
        {
            panel->layout_cc_.pTextWindow_4_ = &textWindow;
            panel->layout_cc_.unknown_12_ = 1;
            DrawLayoutElements_ov023_021e257c(&panel->layout_cc_);
        }
        SetLayoutGroupPosition_ov023_021db544(&panel->layout_cc_, (void*)0x12, sellPriceX, sellPriceY);
        HIDE_ELEMENT(&panel->layout_cc_, 0x12);
        panel->characterDataOffset_75c_ += LoadTextWindowToItemInfoPanelBG_ov023_021ddc98(&textWindow, panel->characterDataOffset_75c_, data_ov023_021ff9e0.descriptionPaletteIndex_18_, 0);
    }
}
