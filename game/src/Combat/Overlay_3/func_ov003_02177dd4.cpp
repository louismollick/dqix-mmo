#include <globaldefs.h>
#if defined(jpn)
enum {
    Enum_ov003_02177dd4_2048 = 0x77c
};
enum {
    Enum_ov003_02177dd4_2204 = 0x818
};
enum {
    Enum_ov003_02177dd4_2208 = 0x81c
};
enum {
    Enum_ov003_02177dd4_4108 = 0xf88
};
#else
enum {
    Enum_ov003_02177dd4_2048 = 0x800
};
enum {
    Enum_ov003_02177dd4_2204 = 0x89c
};
enum {
    Enum_ov003_02177dd4_2208 = 0x8a0
};
enum {
    Enum_ov003_02177dd4_4108 = 0x100c
};
#endif
#include "GameState/GameState.h"

extern "C" unsigned char GetEquipmentMenuBagCategory_0207ca94(int categoryIndex);
extern "C" int func_ov003_02175f90(void *arg0);
struct ItemBag_020a0b8c {
    short* unknown_0_;
    signed char* pCounts_4_;
    short slotCount_8_;
};
struct Struct_0207c258 {
    char unknown_0_[0xbd0];
    short* unknown_bd0_[8];
    unsigned char* unknown_bf0_[8];
    short unknown_c10_[8];
    unsigned char unknown_c20_[8];
    unsigned char unknown_c28_[8];
};
struct Struct_ov003_02177dd4_2 {
    ItemBag_020a0b8c itemBag_0_;
    short itemIds_c_[152];
    signed char itemCounts_13c_[152];
    Struct_0207c258 equipmentBag_1d4_;
};
extern "C" int CountUsedBagSlots_020a0b8c(struct ItemBag_020a0b8c *bag);
struct MenuLayout_0207fdcc_2;
extern "C" void ShowMenuLayoutWindow_02080c20(struct MenuLayout_0207fdcc_2 *menuLayout, int windowId);
extern "C" void SetMenuLayoutWindowPalette_02080c68(void *menuLayout, int windowId, int palette);
extern "C" void ShowMenuLayoutWindowTexts_02080bac(void *menuLayout, int windowId);
extern "C" void SetMenuLayoutWindowTextsSelectable_0208065c(void *layout, int windowId);
extern "C" void SetMenuLayoutWindowPageArrows_02081130(void *menuLayout, int windowId, int hasPageArrows);
extern "C" void SetMenuLayoutTextUnselectable_020806b0(void *layout, int textId);
extern "C" int HideMenuLayoutText_02080b2c(void *menuLayout, int textId);
extern "C" int GetNthEquipmentBagItemId_0207c6b8(unsigned char *bag, unsigned int category, int itemIndex);
struct ItemData_0201099c_9;
struct ItemTable_0201099c_10 {
    unsigned short unknown_0_;
    unsigned char unknown_2_[10];
    struct ItemData_0201099c_9* pItems_c_;
    unsigned char unknown_10_[4];
    unsigned char isSorted_14_;
};
struct ItemData_0201099c_9 {
    char unknown_0_[4];
    int pName_4_;
    char unknown_8_[0x1a - 8];
    unsigned short sellPrice_1a_;
};
extern "C" struct ItemData_0201099c_9 *FindItemData_020dedd0(struct ItemTable_0201099c_10 *itemTable, int itemId);
extern "C" short func_0207c72c(void *arg0, unsigned int arg1, short arg2);
extern "C" void func_ov003_0217818c(void *arg0, struct ItemData_0201099c_9 *arg1, int arg2, int arg3);
extern "C" void CapitalizeMenuLayoutText_020805f4(void *menuLayout, int textId);
struct MenuLayout_02080f8c;
extern "C" void SetMenuLayoutTextString_02080f8c(struct MenuLayout_02080f8c *menuLayout, int textId, int text);
struct MenuLayout_02080fa8;
extern "C" void SetMenuLayoutTextValue_02080fa8(struct MenuLayout_02080fa8 *menuLayout, int textId, int value);
extern "C" int FindMenuLayoutTextStringIdString_02081010(void *menuLayout, int textId);
extern "C" void OpenMenuLayoutWindow_020813ec(void *menuLayout, int windowId);

struct Struct_ov003_02177dd4 {
    unsigned char unknown_0_[Enum_ov003_02177dd4_2048 + 0x74];
    struct ItemTable_0201099c_10 itemTable_874_;
    unsigned char unknown_88c_[Enum_ov003_02177dd4_2204 - Enum_ov003_02177dd4_2048 - 0x74 - sizeof(ItemTable_0201099c_10)];
    struct MenuLayout_0207fdcc_2 *pMenuLayout_89c_;
    unsigned char unknown_8a0_[Enum_ov003_02177dd4_4108 - Enum_ov003_02177dd4_2208];
    short sellKindCursorTextId_100c_;
    short unknown_100e_;
    short unknown_1010_;
    short categoryCursorTextId_1012_;
    short page_1014_;
    short pageCount_1016_;
};

// JPN: ShowShopSellList_ov003_02177dd4 (02176d60)
// USA: ShowShopSellList_ov003_02177dd4
extern "C" ARM void ShowShopSellList_ov003_02177dd4(Struct_ov003_02177dd4 *shop) {
    Struct_ov003_02177dd4_2* party = static_cast<Struct_ov003_02177dd4_2*>(GetParty_02010828(GameState::GetInstance()));
    unsigned int category  = 0;
    short titleTextId;
    short countMarkTextId;
    short pageTextId;
    short pageCountTextId;
    short titleSourceTextId;
    int itemCount;
    short *itemIds             = 0;
    signed char *itemCounts       = 0;
    struct MenuLayout_0207fdcc_2 *menuLayout = shop->pMenuLayout_89c_;
    int windowId               = 0x16;
    titleTextId                     = 0xa6;
    short nameTextId               = 0xa7;
    short priceTextId               = 0xaf;
    short priceSuffixTextId               = 0xb7;
    countMarkTextId                     = 0xbf;
    short countTextId               = 0xc7;
    pageTextId                  = 0xcf;
    pageCountTextId             = 0xd0;
    short rowCount           = 8;

    if (shop->sellKindCursorTextId_100c_ == 0x77) {
        short categoryIndex = shop->categoryCursorTextId_1012_ - 0x11e;
        category            = GetEquipmentMenuBagCategory_0207ca94(categoryIndex);
        itemCount            = func_ov003_02175f90(shop);
        shop->pageCount_1016_  = (itemCount + 4) / 5;
        if (shop->pageCount_1016_ == 0) {
            shop->pageCount_1016_ = 1;
        }
        nameTextId         = 0x127;
        titleSourceTextId         = categoryIndex + 0x11e;
        windowId       = 0x1e;
        titleTextId         = 0x126;
        priceTextId         = 0x12c;
        priceSuffixTextId         = 0x131;
        countMarkTextId         = 0x136;
        countTextId         = 0x13b;
        pageTextId      = 0x140;
        pageCountTextId = 0x141;
        rowCount     = 5;
    } else {
        itemCount = CountUsedBagSlots_020a0b8c(&party->itemBag_0_);
        itemIds  = party->itemIds_c_;
        itemCounts  = party->itemCounts_13c_;
        titleSourceTextId   = 0x7a;
    }

    ShowMenuLayoutWindow_02080c20(menuLayout, windowId);
    SetMenuLayoutWindowPalette_02080c68(menuLayout, windowId, 0);
    ShowMenuLayoutWindowTexts_02080bac(menuLayout, windowId);
    SetMenuLayoutWindowTextsSelectable_0208065c(menuLayout, windowId);
    SetMenuLayoutWindowPageArrows_02081130(menuLayout, windowId, rowCount < itemCount);

    short itemIndex              = shop->page_1014_ * rowCount;
    short endIndex            = itemIndex + rowCount;
    for (; itemIndex < endIndex; itemIndex++) {
        if (itemCount <= itemIndex) {
            SetMenuLayoutTextUnselectable_020806b0(menuLayout, nameTextId);
            HideMenuLayoutText_02080b2c(menuLayout, nameTextId);
            HideMenuLayoutText_02080b2c(menuLayout, priceTextId);
            HideMenuLayoutText_02080b2c(menuLayout, priceSuffixTextId);
            HideMenuLayoutText_02080b2c(menuLayout, countMarkTextId);
            HideMenuLayoutText_02080b2c(menuLayout, countTextId);
        } else {
            int name = 0;
            int price   = 0;
            int itemId;
            if (itemIds != 0) {
                itemId = itemIds[itemIndex];
            } else {
                itemId = GetNthEquipmentBagItemId_0207c6b8(((unsigned char*)(&party->equipmentBag_1d4_)), category, itemIndex);
            }
            struct ItemData_0201099c_9 *item = FindItemData_020dedd0(&shop->itemTable_874_, itemId);
            if (item != NULL) {
                name = item->pName_4_;
                price   = item->sellPrice_1a_;
            }
            int count;
            if (itemCounts != 0) {
                count = itemCounts[itemIndex];
            } else {
                count = func_0207c72c(&party->equipmentBag_1d4_, category, itemIndex);
            }
            func_ov003_0217818c(shop, item, priceTextId, priceSuffixTextId);
#if !defined(jpn)
            CapitalizeMenuLayoutText_020805f4(menuLayout, nameTextId);
#endif
            SetMenuLayoutTextString_02080f8c((struct MenuLayout_02080f8c *) menuLayout, nameTextId, name);
            SetMenuLayoutTextValue_02080fa8((struct MenuLayout_02080fa8 *) menuLayout, priceTextId, price);
            SetMenuLayoutTextValue_02080fa8((struct MenuLayout_02080fa8 *) menuLayout, countTextId, count);
        }
        nameTextId++;
        priceTextId++;
        priceSuffixTextId++;
        countMarkTextId++;
        countTextId++;
    }

    SetMenuLayoutTextString_02080f8c((struct MenuLayout_02080f8c *) menuLayout, titleTextId, FindMenuLayoutTextStringIdString_02081010(menuLayout, titleSourceTextId));
    SetMenuLayoutTextValue_02080fa8((struct MenuLayout_02080fa8 *) menuLayout, pageTextId, shop->page_1014_ + 1);
    SetMenuLayoutTextValue_02080fa8((struct MenuLayout_02080fa8 *) menuLayout, pageCountTextId, shop->pageCount_1016_);
    OpenMenuLayoutWindow_020813ec(menuLayout, windowId);
}
