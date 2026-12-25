// USA: ShowShopMemberHeldCounts_ov003_02176f94
#include <globaldefs.h>
#if defined(jpn)
enum {
    Enum_ov003_02176f94_2204 = 0x818
};
enum {
    Enum_ov003_02176f94_2164 = 0x7f0
};
enum {
    Enum_ov003_02176f94_4124 = 0xf98
};
enum {
    Enum_ov003_02176f94_4144 = 0xfac
};
enum {
    Enum_ov003_02176f94_4154 = 0xfb6
};
#else
enum {
    Enum_ov003_02176f94_2204 = 0x89c
};
enum {
    Enum_ov003_02176f94_2164 = 0x874
};
enum {
    Enum_ov003_02176f94_4124 = 0x101c
};
enum {
    Enum_ov003_02176f94_4144 = 0x1030
};
enum {
    Enum_ov003_02176f94_4154 = 0x103a
};
#endif

#include "GameState/GameState.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct MenuLayout_0207fdcc_2;
extern "C" void ShowMenuLayoutWindow_02080c20(struct MenuLayout_0207fdcc_2 *menuLayout, int windowId);
extern "C" void SetMenuLayoutWindowPalette_02080c68(void *menuLayout, int windowId, int palette);
extern "C" void ShowMenuLayoutWindowTexts_02080bac(void *menuLayout, int windowId);
struct ItemTable_0201099c_10;
struct Struct_ov003_02176f94;
extern "C" struct Struct_ov003_02176f94 *FindItemData_020dedd0(struct ItemTable_0201099c_10 *itemTable, int itemId);
extern "C" void *func_02053c6c(unsigned char *arg0);
struct PartyMemberData_02083994;
extern "C" int GetHeldItemCount_02083994(struct PartyMemberData_02083994 *memberData, int itemId);
struct MenuLayout_02080f8c;
extern "C" void SetMenuLayoutTextString_02080f8c(struct MenuLayout_02080f8c *menuLayout, int textId, int text);
extern "C" int GetPartyMemberHPColor_020dcc98(int partyMemberIndex);
struct MenuLayout_02080cc0;
extern "C" void SetMenuLayoutTextColor_02080cc0(struct MenuLayout_02080cc0 *menuLayout, int textId, int color);
struct MenuLayout_02080fa8;
extern "C" void SetMenuLayoutTextValue_02080fa8(struct MenuLayout_02080fa8 *menuLayout, int textId, int value);
extern "C" int HideMenuLayoutText_02080b2c(void *menuLayout, int textId);
extern "C" void HideMenuLayoutWindowTexts_02080b54(void *menuLayout, int windowId);
extern "C" void HideMenuLayoutWindow_02080c04(struct MenuLayout_0207fdcc_2 *menuLayout, int windowId);
extern "C" short CountItemInBags_02086bf4(char *party, int itemId);
extern "C" void OpenMenuLayoutWindow_020813ec(void *menuLayout, int windowId);
extern "C" void *GetParty_02010828(GameState *gameState);

struct Struct_ov003_02176f94 {
    char unknown_0_[8];
    unsigned int category_8_0_ : 4;
    unsigned int unknown_8_4_ : 28;
};

struct Struct_ov003_02176f94_2 {
    unsigned char unknown_0_[Enum_ov003_02176f94_2204];
    MenuLayout_0207fdcc_2* pMenuLayout_89c_;
    unsigned char unknown_8a0_[Enum_ov003_02176f94_4124 - Enum_ov003_02176f94_2204 - 4];
    int memberIndices_101c_[4];
    unsigned char unknown_102c_[Enum_ov003_02176f94_4144 - Enum_ov003_02176f94_4124 - 16];
    int memberCount_1030_;
    unsigned char unknown_1034_[Enum_ov003_02176f94_4154 - Enum_ov003_02176f94_4144 - 4];
    short itemId_103a_;
};

static inline int inline_ov003_02176f94(unsigned int arg0) {
    return arg0 <= 7;
}

extern "C" ARM void ShowShopMemberHeldCounts_ov003_02176f94(Struct_ov003_02176f94_2* shop) {
    struct MenuLayout_0207fdcc_2 *menuLayout = shop->pMenuLayout_89c_;
    GameState *gameState    = GameState::GetInstance();
    char *party            = (char *) GetParty_02010828(gameState);

    int windowId    = 0x19;
    short nameTextId    = 0xe9;
    short heldCountTextId = 0xeb;
    short nonzeroCountTextId = 0xed;
    short noneHeldTextId = 0xef;
    switch (shop->memberCount_1030_) {
        case 2:
            windowId  = 0x1a;
            nameTextId    = 0xf0;
            heldCountTextId = 0xf3;
            nonzeroCountTextId = 0xf6;
            noneHeldTextId = 0xf9;
            break;
        case 3:
            heldCountTextId = 0xff;
            nonzeroCountTextId = 0x103;
            noneHeldTextId = 0x107;
            windowId  = 0x1b;
            nameTextId    = 0xfb;
            break;
        case 4:
            windowId  = 0x1c;
            nameTextId    = 0x10a;
            heldCountTextId = 0x10f;
            nonzeroCountTextId = 0x114;
            noneHeldTextId = 0x119;
            break;
    }

    ShowMenuLayoutWindow_02080c20(menuLayout, windowId);
    SetMenuLayoutWindowPalette_02080c68(menuLayout, windowId, 0);
    ShowMenuLayoutWindowTexts_02080bac(menuLayout, windowId);

    bool isEquipment                 = true;
    struct Struct_ov003_02176f94 *item = FindItemData_020dedd0(
        (struct ItemTable_0201099c_10 *) ((char*)shop + Enum_ov003_02176f94_2164), shop->itemId_103a_);
    if (item != NULL) isEquipment = inline_ov003_02176f94(item->category_8_0_);
    if (!isEquipment) {
        for (unsigned char i = 0; i < shop->memberCount_1030_; i++) {
            int name;
            short heldCount;
            int memberIndex;
            memberIndex                = (signed char) shop->memberIndices_101c_[i];
            name         = 0;
            heldCount              = 0;
            GameObject *partyMember = gameState->GetPartyMemberByIndex(memberIndex);
            if (partyMember != NULL) {
                name = (int)partyMember->baseStats_;
                heldCount = GetHeldItemCount_02083994(
                    (struct PartyMemberData_02083994 *) func_02053c6c((unsigned char *) partyMember), shop->itemId_103a_);
            }
            SetMenuLayoutTextString_02080f8c((struct MenuLayout_02080f8c *) menuLayout, nameTextId, name);
            SetMenuLayoutTextColor_02080cc0((struct MenuLayout_02080cc0 *) menuLayout, nameTextId, GetPartyMemberHPColor_020dcc98(memberIndex));
            SetMenuLayoutTextValue_02080fa8((struct MenuLayout_02080fa8 *) menuLayout, heldCountTextId, heldCount);
            if (heldCount != 0) {
                HideMenuLayoutText_02080b2c(menuLayout, noneHeldTextId);
            } else {
                HideMenuLayoutText_02080b2c(menuLayout, heldCountTextId);
                HideMenuLayoutText_02080b2c(menuLayout, nonzeroCountTextId);
            }
            nameTextId++;
            heldCountTextId++;
            nonzeroCountTextId = nonzeroCountTextId + 1;
            noneHeldTextId = noneHeldTextId + 1;
        }
    } else {
        HideMenuLayoutWindowTexts_02080b54(menuLayout, windowId);
        HideMenuLayoutWindow_02080c04(menuLayout, windowId);
    }
    SetMenuLayoutTextValue_02080fa8((struct MenuLayout_02080fa8 *) menuLayout, heldCountTextId,
                                                         CountItemInBags_02086bf4(party, shop->itemId_103a_));
    OpenMenuLayoutWindow_020813ec(menuLayout, windowId);
}
