#include <globaldefs.h>
#if defined(jpn)
enum {
    Enum_ov003_02177938_2048 = 0x77c
};
enum {
    Enum_ov003_02177938_2204 = 0x818
};
enum {
    Enum_ov003_02177938_2208 = 0x81c
};
enum {
    Enum_ov003_02177938_4108 = 0xf88
};
enum {
    Enum_ov003_02177938_4120 = 0xf94
};
enum {
    Enum_ov003_02177938_4163 = 0xfbf
};
#else
enum {
    Enum_ov003_02177938_2048 = 0x800
};
enum {
    Enum_ov003_02177938_2204 = 0x89c
};
enum {
    Enum_ov003_02177938_2208 = 0x8a0
};
enum {
    Enum_ov003_02177938_4108 = 0x100c
};
enum {
    Enum_ov003_02177938_4120 = 0x1018
};
enum {
    Enum_ov003_02177938_4163 = 0x1043
};
#endif
#include "GameState/GameState.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

extern "C" void *memset(void *arg0, int arg1, unsigned int arg2);
extern "C" int func_ov003_02179e44(void *arg0);
struct MenuLayout_0207fdcc_2;
extern "C" void ShowMenuLayoutWindow_02080c20(struct MenuLayout_0207fdcc_2 *menuLayout, int windowId);
extern "C" void SetMenuLayoutWindowPalette_02080c68(void *menuLayout, int windowId, int palette);
extern "C" void HideMenuLayoutWindowTexts_02080b54(void *menuLayout, int windowId);
extern "C" void SetMenuLayoutWindowTextsUnselectable_02080608(void *menuLayout, int windowId);
extern "C" unsigned char GetEquipmentMenuBagCategory_0207ca94(int categoryIndex);
extern "C" int CountUsedEquipmentBagSlots_0207c638(void *bag, unsigned int category);
extern "C" int GetNthEquipmentBagItemId_0207c6b8(unsigned char *bag, unsigned int category, int itemIndex);
extern "C" int ShowMenuLayoutText_02080b40(void *menuLayout, int textId);
extern "C" int FindMenuLayoutTextStringIdString_02081010(void *menuLayout, int textId);
struct MenuLayout_02080f8c;
extern "C" void SetMenuLayoutTextString_02080f8c(struct MenuLayout_02080f8c *menuLayout, int textId, int text);
struct MenuLayout_02080cc0;
extern "C" void SetMenuLayoutTextColor_02080cc0(struct MenuLayout_02080cc0 *menuLayout, int textId, int color);
extern "C" unsigned char *func_02053c6c(unsigned char *arg0);
struct PartyMemberData_0207d300;
extern "C" int CountHeldItems_02083960(struct PartyMemberData_0207d300 *memberData);
extern "C" int GetPartyMemberHPColor_020dcc98(int partyMemberIndex);
struct ItemBag_020a0b8c;
extern "C" int CountUsedBagSlots_020a0b8c(struct ItemBag_020a0b8c *bag);
struct MenuLayout_02080fa8;
extern "C" void SetMenuLayoutTextValue_02080fa8(struct MenuLayout_02080fa8 *menuLayout, int textId, int value);
struct ItemTable_0201099c_10;
struct ItemData_0201099c_9 {
    char unknown_0_[4];
    int pName_4_;
    char unknown_8_[0x1a - 8];
    unsigned short sellPrice_1a_;
};
extern "C" struct ItemData_0201099c_9 *FindItemData_020dedd0(struct ItemTable_0201099c_10 *itemTable, int itemId);
extern "C" void CapitalizeMenuLayoutText_020805f4(void *menuLayout, int textId);
extern "C" void SetMenuLayoutTextSelectable_020806c4(void *menuLayout, int textId);
extern "C" void func_ov003_0217818c(void *arg0, struct ItemData_0201099c_9 *arg1, int arg2, int arg3);
extern "C" void SetMenuLayoutTextStringId_0208103c(void *menuLayout, int textId, int stringId);
extern "C" void CenterMenuLayoutText_0208108c(void *menuLayout, int textId);
extern "C" void OpenMenuLayoutWindow_020813ec(void *menuLayout, int windowId);

struct Struct_ov003_02177938 {
    unsigned char unknown_0_[Enum_ov003_02177938_2204];
    struct MenuLayout_0207fdcc_2 *pMenuLayout_89c_;
    unsigned char unknown_8a0_[Enum_ov003_02177938_4108 - Enum_ov003_02177938_2208];
    short sellKindCursorTextId_100c_;
    short unknown_100e_;
    short unknown_1010_;
    short categoryCursorTextId_1012_;
    short page_1014_;
    short pageCount_1016_;
    unsigned char unknown_1018_[Enum_ov003_02177938_4163 - Enum_ov003_02177938_4120];
    signed char memberIndex_1043_;
};

// USA: ShowShopSellFirstItems_ov003_02177938
extern "C" ARM void ShowShopSellFirstItems_ov003_02177938(Struct_ov003_02177938 *shop) {
    func_ov003_02179e44(shop);
    GameState *gameState       = GameState::GetInstance();
    unsigned char *party     = (unsigned char *) GetParty_02010828(gameState);
    struct MenuLayout_0207fdcc_2 *menuLayout = shop->pMenuLayout_89c_;
    int hasItems              = 1;
    short nameTextId               = 0x8b;
    short priceTextId               = 0x93;
    short priceSuffixTextId               = 0x9b;
    short emptyStringId               = 0x3c;
    int hasPageNumber;
    short itemIds[8];

    ShowMenuLayoutWindow_02080c20(menuLayout, 0x15);
    SetMenuLayoutWindowPalette_02080c68(menuLayout, 0x15, 0);
    HideMenuLayoutWindowTexts_02080b54(menuLayout, 0x15);
    SetMenuLayoutWindowTextsUnselectable_02080608(menuLayout, 0x15);
    hasPageNumber = 0;
    memset(itemIds, 0xff, sizeof(itemIds));

    if (shop->sellKindCursorTextId_100c_ == 0x77) {
        short categoryIndex   = shop->categoryCursorTextId_1012_ - 0x11e;
        unsigned int category = GetEquipmentMenuBagCategory_0207ca94(categoryIndex);
        emptyStringId += categoryIndex + 1;
        int equipmentCount       = CountUsedEquipmentBagSlots_0207c638(party + 0x1d4, category);
        shop->pageCount_1016_ = (equipmentCount + 7) / 8;
        if (shop->pageCount_1016_ == 0) {
            shop->pageCount_1016_ = 1;
        }
        if (equipmentCount > 8) {
            equipmentCount = 8;
        }
        for (short i = 0; i < equipmentCount; i++) {
            itemIds[i] = GetNthEquipmentBagItemId_0207c6b8(party + 0x1d4, category, i);
        }
        ShowMenuLayoutText_02080b40(menuLayout, 0x8a);
        SetMenuLayoutTextString_02080f8c((struct MenuLayout_02080f8c *) menuLayout, 0x8a,
                                   FindMenuLayoutTextStringIdString_02081010(menuLayout, shop->categoryCursorTextId_1012_));
        SetMenuLayoutTextColor_02080cc0((struct MenuLayout_02080cc0 *) menuLayout, 0x8a, 0xf);
        hasPageNumber = 1;
        hasItems    = equipmentCount != 0;
    } else {
        int isMemberChosen = 0;
        if (shop->memberIndex_1043_ >= 0 && shop->memberIndex_1043_ <= 3) {
            isMemberChosen = 1;
        }
        if (isMemberChosen) {
            GameObject *partyMember = gameState->GetPartyMemberByIndex(shop->memberIndex_1043_);
            if (partyMember != NULL) {
                unsigned char *memberData = func_02053c6c((unsigned char *) partyMember);
                int heldCount              = CountHeldItems_02083960((struct PartyMemberData_0207d300 *) memberData);
                for (int i = 0; i < heldCount; i++) {
                    itemIds[i] = ((short *) (memberData + 0x454))[i];
                }
                ShowMenuLayoutText_02080b40(menuLayout, 0x8a);
                SetMenuLayoutTextString_02080f8c((struct MenuLayout_02080f8c *) menuLayout, 0x8a, *(int *) ((char *) partyMember + 0x134));
                SetMenuLayoutTextColor_02080cc0((struct MenuLayout_02080cc0 *) menuLayout, 0x8a, GetPartyMemberHPColor_020dcc98(shop->memberIndex_1043_));
                hasItems = heldCount != 0;
            } else {
                HideMenuLayoutWindowTexts_02080b54(menuLayout, 0x15);
            }
        } else {
            int bagItemCount = CountUsedBagSlots_020a0b8c((struct ItemBag_020a0b8c *) party);
            if (bagItemCount > 8) {
                bagItemCount = 8;
            }
            for (short i = 0; i < bagItemCount; i++) {
                itemIds[i] = ((short *) (party + 0xc))[i];
            }
            ShowMenuLayoutText_02080b40(menuLayout, 0x8a);
            SetMenuLayoutTextString_02080f8c((struct MenuLayout_02080f8c *) menuLayout, 0x8a,
                                       FindMenuLayoutTextStringIdString_02081010(menuLayout, 0x7a));
            SetMenuLayoutTextColor_02080cc0((struct MenuLayout_02080cc0 *) menuLayout, 0x8a, 0xf);
            hasPageNumber = 1;
            hasItems    = bagItemCount != 0;
        }
    }

    if (hasPageNumber != 0) {
        SetMenuLayoutTextValue_02080fa8((struct MenuLayout_02080fa8 *) menuLayout, 0xa3, shop->page_1014_ + 1);
        SetMenuLayoutTextValue_02080fa8((struct MenuLayout_02080fa8 *) menuLayout, 0xa4, shop->pageCount_1016_);
        ShowMenuLayoutText_02080b40(menuLayout, 0xa3);
        ShowMenuLayoutText_02080b40(menuLayout, 0xa4);
        ShowMenuLayoutText_02080b40(menuLayout, 0xa5);
    }

    for (unsigned char i = 0; i < 8; i++) {
        int name = 0;
        int price = 0;
        if (itemIds[i] > 0) {
            struct ItemData_0201099c_9 *item = FindItemData_020dedd0((struct ItemTable_0201099c_10 *) ((unsigned char *) shop + Enum_ov003_02177938_2048 + 0x74), itemIds[i]);
            if (item != NULL) {
                price = item->sellPrice_1a_;
                name = item->pName_4_;
            }
#if !defined(jpn)
            CapitalizeMenuLayoutText_020805f4(menuLayout, nameTextId);
#endif
            SetMenuLayoutTextSelectable_020806c4(menuLayout, nameTextId);
            SetMenuLayoutTextString_02080f8c((struct MenuLayout_02080f8c *) menuLayout, nameTextId, name);
            SetMenuLayoutTextValue_02080fa8((struct MenuLayout_02080fa8 *) menuLayout, priceTextId, price);
            ShowMenuLayoutText_02080b40(menuLayout, nameTextId);
            ShowMenuLayoutText_02080b40(menuLayout, priceTextId);
            ShowMenuLayoutText_02080b40(menuLayout, priceSuffixTextId);
            func_ov003_0217818c(shop, item, priceTextId, priceSuffixTextId);
        }
        nameTextId = nameTextId + 1;
        priceTextId = priceTextId + 1;
        priceSuffixTextId = priceSuffixTextId + 1;
    }

    if (hasItems == 0) {
        SetMenuLayoutTextStringId_0208103c(menuLayout, 0x143, emptyStringId);
        ShowMenuLayoutText_02080b40(menuLayout, 0x143);
        ShowMenuLayoutText_02080b40(menuLayout, 0x144);
        CenterMenuLayoutText_0208108c(menuLayout, 0x143);
        CenterMenuLayoutText_0208108c(menuLayout, 0x144);
    }
    OpenMenuLayoutWindow_020813ec(menuLayout, 0x15);
}
