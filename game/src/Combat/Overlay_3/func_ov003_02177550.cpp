#include <globaldefs.h>
#if defined(jpn)
enum {
    Enum_ov003_02177550_2204 = 0x818
};
enum {
    Enum_ov003_02177550_4163 = 0xfbf
};
#else
enum {
    Enum_ov003_02177550_2204 = 0x89c
};
enum {
    Enum_ov003_02177550_4163 = 0x1043
};
#endif
#include "GameState/GameState.h"

struct MenuLayout_0207fdcc_2;
extern "C" void ShowMenuLayoutWindow_02080c20(struct MenuLayout_0207fdcc_2 *menuLayout, int windowId);
extern "C" void SetMenuLayoutWindowPalette_02080c68(void *menuLayout, int windowId, int palette);
extern "C" void ShowMenuLayoutWindowTexts_02080bac(void *menuLayout, int windowId);
struct MenuLayout_02080f8c;
extern "C" void SetMenuLayoutTextString_02080f8c(struct MenuLayout_02080f8c *menuLayout, int textId, int text);
extern "C" void CapitalizeMenuLayoutText_020805f4(void *menuLayout, int textId);
extern "C" void SetMenuLayoutTextStringId_0208103c(void *menuLayout, int textId, int stringId);
struct MenuLayout_02080cc0;
extern "C" void SetMenuLayoutTextColor_02080cc0(struct MenuLayout_02080cc0 *menuLayout, int textId, int color);
extern "C" int HideMenuLayoutText_02080b2c(void *menuLayout, int textId);
struct Struct_02052df8;
extern "C" int GetEquippedItem_02052df8(Struct_02052df8 *gameObject, int slot);
struct MenuLayout_02080fa8;
extern "C" void SetMenuLayoutTextValue_02080fa8(struct MenuLayout_02080fa8 *menuLayout, int textId, int value);
struct MenuLayout_02080fc4;
extern "C" void SetMenuLayoutTextValue_02080fc4(struct MenuLayout_02080fc4 *menuLayout, int textId, int value);
extern "C" int GetEquipRestrictions_020dd4c4(int memberIndex, void *item);
extern "C" int func_ov003_021753a0(void *arg0, int arg1, void *arg2, void *arg3);
extern "C" void OpenMenuLayoutWindow_020813ec(void *menuLayout, int windowId);

#if defined(jpn)
extern int data_ov003_0217e3ac[];
#else
extern int gItemCategoryEquipmentSlots_ov003_0217fb3c[];
#endif

struct Struct_ov003_02177550 {
    char unknown_0_[4];
    int pName_4_;
    unsigned int category_8_0_ : 4;
    unsigned int unknown_8_4_ : 28;
    unsigned int unknown_c_0_ : 7;
    unsigned int comparedStat_c_7_ : 4;
    unsigned int unknown_d_3_ : 21;
    char unknown_10_[0x18 - 0x10];
    short itemId_18_;
};

struct Struct_ov003_02177550_2 {
    char unknown_0_[8];
    Struct_ov003_02177550 *pSelectedItem_8_;
    char unknown_c_[Enum_ov003_02177550_2204 - 0xc];
    struct MenuLayout_0207fdcc_2 *pMenuLayout_89c_;
    char unknown_8a0_[Enum_ov003_02177550_4163 - Enum_ov003_02177550_2204 - 4];
    signed char memberIndex_1043_;
};

// JPN: ShowShopMemberEquipComparison_ov003_02177550 (0217650c)
// USA: ShowShopMemberEquipComparison_ov003_02177550
extern "C" ARM void ShowShopMemberEquipComparison_ov003_02177550(Struct_ov003_02177550_2 *shop) {
    GameState *gameState     = GameState::GetInstance();
    GameObject *partyMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, shop->memberIndex_1043_);
    if (partyMember == NULL) {
        return;
    }
    struct MenuLayout_0207fdcc_2 *menuLayout;
    Struct_ov003_02177550 *item = shop->pSelectedItem_8_;
    menuLayout            = shop->pMenuLayout_89c_;
    if (item == NULL) {
        return;
    }

    ShowMenuLayoutWindow_02080c20(menuLayout, 0xf);
    SetMenuLayoutWindowPalette_02080c68(menuLayout, 0xf, 0);
    ShowMenuLayoutWindowTexts_02080bac(menuLayout, 0xf);
    SetMenuLayoutTextString_02080f8c((struct MenuLayout_02080f8c *) menuLayout, 0x70, item->pName_4_);
#if !defined(jpn)
    CapitalizeMenuLayoutText_020805f4(menuLayout, 0x70);
#endif
    int restrictions         = GetEquipRestrictions_020dd4c4(shop->memberIndex_1043_, item);
    unsigned int comparedStat = item->comparedStat_c_7_;
    if (comparedStat != 0) {
        SetMenuLayoutTextStringId_0208103c(menuLayout, 0x71, (short) (comparedStat + 0x2f));
    }

    if (restrictions != 0) {
        SetMenuLayoutTextStringId_0208103c(menuLayout, 0x75, 0xb);
        SetMenuLayoutTextColor_02080cc0((struct MenuLayout_02080cc0 *) menuLayout, 0x75, 3);
        HideMenuLayoutText_02080b2c(menuLayout, 0x72);
        HideMenuLayoutText_02080b2c(menuLayout, 0x73);
        HideMenuLayoutText_02080b2c(menuLayout, 0x74);
        HideMenuLayoutText_02080b2c(menuLayout, 0x159);
        HideMenuLayoutText_02080b2c(menuLayout, 0x15a);
    } else {
        SetMenuLayoutTextColor_02080cc0((struct MenuLayout_02080cc0 *) menuLayout, 0x75, 0xf);
#if defined(jpn)
        int slot = data_ov003_0217e3ac[item->category_8_0_];
#else
        int slot = gItemCategoryEquipmentSlots_ov003_0217fb3c[item->category_8_0_];
#endif
        if (slot < 0) {
            return;
        }
        int equippedItemId = GetEquippedItem_02052df8((Struct_02052df8 *) partyMember, slot);
        if (equippedItemId == item->itemId_18_) {
            SetMenuLayoutTextStringId_0208103c(menuLayout, 0x75, 0x22);
            HideMenuLayoutText_02080b2c(menuLayout, 0x72);
            HideMenuLayoutText_02080b2c(menuLayout, 0x73);
            HideMenuLayoutText_02080b2c(menuLayout, 0x74);
            HideMenuLayoutText_02080b2c(menuLayout, 0x159);
            HideMenuLayoutText_02080b2c(menuLayout, 0x15a);
        } else {
            HideMenuLayoutText_02080b2c(menuLayout, 0x75);
            unsigned short currentStat;
            unsigned short newStat;
            if (func_ov003_021753a0(shop, shop->memberIndex_1043_, &currentStat, &newStat) != 0) {
                SetMenuLayoutTextValue_02080fa8((struct MenuLayout_02080fa8 *) menuLayout, 0x72, currentStat);
                int statColor = 0xf;
                if (currentStat > newStat) {
                    statColor = 9;
                } else if (currentStat < newStat) {
                    statColor = 5;
                }
                SetMenuLayoutTextColor_02080cc0((struct MenuLayout_02080cc0 *) menuLayout, 0x73, statColor);
                SetMenuLayoutTextValue_02080fa8((struct MenuLayout_02080fa8 *) menuLayout, 0x73, newStat);
                HideMenuLayoutText_02080b2c(menuLayout, 0x159);
                HideMenuLayoutText_02080b2c(menuLayout, 0x15a);
            } else {
                float currentChance;
                float newChance;
                func_ov003_021753a0(shop, shop->memberIndex_1043_, &currentChance, &newChance);
                SetMenuLayoutTextValue_02080fc4((struct MenuLayout_02080fc4 *) menuLayout, 0x159, *(int *) &currentChance);
                int chanceColor = 0xf;
                if (currentChance > newChance) {
                    chanceColor = 3;
                } else if (currentChance < newChance) {
                    chanceColor = 5;
                }
                SetMenuLayoutTextColor_02080cc0((struct MenuLayout_02080cc0 *) menuLayout, 0x15a, chanceColor);
                SetMenuLayoutTextValue_02080fc4((struct MenuLayout_02080fc4 *) menuLayout, 0x15a, *(int *) &newChance);
                HideMenuLayoutText_02080b2c(menuLayout, 0x72);
                HideMenuLayoutText_02080b2c(menuLayout, 0x73);
            }
        }
    }

    OpenMenuLayoutWindow_020813ec(menuLayout, 0xf);
}
