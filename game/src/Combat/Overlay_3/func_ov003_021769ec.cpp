#include <globaldefs.h>
enum { Enum_ov003_021769ec_2204 = 0x89c };
enum { Enum_ov003_021769ec_2164 = 0x874 };
enum { Enum_ov003_021769ec_4096 = 0x1000 };
#include "GameState/GameState.h"

extern "C" void* GetParty_02010828(GameState* gameState);
struct MenuLayout_0207fdcc_2;
extern "C" void ShowMenuLayoutWindow_02080c20(MenuLayout_0207fdcc_2*, int);
extern "C" void HideMenuLayoutWindow_02080c04(struct MenuLayout_0207fdcc_2* menuLayout, short windowId);
extern "C" void SetMenuLayoutWindowPalette_02080c68(void*, int, int);
extern "C" void HideMenuLayoutWindowTexts_02080b54(void*, int);
struct ItemTable_0201099c_10 {
    char unknown_0_;
};
struct Struct_ov003_021769ec;
extern "C" struct Struct_ov003_021769ec* FindItemData_020dedd0(struct ItemTable_0201099c_10* itemTable, int itemId);
struct MenuLayout_02080f8c;
extern "C" void SetMenuLayoutTextString_02080f8c(struct MenuLayout_02080f8c* menuLayout, int textId, int text);
struct MenuLayout_02080cc0;
extern "C" void SetMenuLayoutTextColor_02080cc0(struct MenuLayout_02080cc0* menuLayout, int textId, int color);
extern "C" void ShowMenuLayoutText_02080b40(void* menuLayout, int textId);
extern "C" void SetMenuLayoutTextStringId_0208103c(void* menuLayout, int textId, int stringId);
struct Struct_02052df8;
extern "C" short GetEquippedItem_02052df8(Struct_02052df8* gameObject, int slot);
struct MenuLayout_02080fa8;
extern "C" void SetMenuLayoutTextValue_02080fa8(struct MenuLayout_02080fa8* menuLayout, int textId, int value);
struct MenuLayout_02080fc4;
extern "C" void SetMenuLayoutTextValue_02080fc4(struct MenuLayout_02080fc4* menuLayout, int textId, int value);
extern "C" int GetEquipRestrictions_020dd4c4(int memberIndex, void* item);
extern "C" int GetPartyMemberHPColor_020dcc98(int partyMemberIndex);
extern "C" int func_ov003_021753a0(void* arg0, int arg1, void* arg2, void* arg3);
extern "C" int OpenMenuLayoutWindow_020813ec(void* menuLayout, short windowId);

extern int gItemCategoryEquipmentSlots_ov003_0217fb18[];

struct Struct_ov003_021769ec {
    char unknown_0_[8];
    unsigned int category_8_0_ : 4;
    unsigned int unknown_8_4_ : 28;
    unsigned int unknown_c_0_ : 7;
    unsigned int comparedStat_c_7_ : 4;
    unsigned int unknown_d_3_ : 21;
    char unknown_10_[0x18 - 0x10];
    short itemId_18_;
};

struct Struct_ov003_021769ec_2 {
    char unknown_0_[0x1c];
    int memberIndices_1c_[5];
    unsigned int memberCount_30_;
    char unknown_34_[0x3a - 0x34];
    short itemId_3a_;
};

struct Struct_ov003_021769ec_3 {
    char unknown_0_[Enum_ov003_021769ec_2164];
    struct ItemTable_0201099c_10 itemTable_874_;
    char unknown_875_[Enum_ov003_021769ec_2204 - Enum_ov003_021769ec_2164 - 1];
    struct MenuLayout_0207fdcc_2* pMenuLayout_89c_;
    char unknown_8a0_[Enum_ov003_021769ec_4096 - Enum_ov003_021769ec_2204 - 4];
    Struct_ov003_021769ec_2 unknown_1000_;
};

static inline int inline_ov003_021769ec(Struct_ov003_021769ec* arg0) { return arg0->category_8_0_ <= 7; }

// USA: ShowShopEquipComparison_ov003_021769ec
extern "C" ARM void ShowShopEquipComparison_ov003_021769ec(Struct_ov003_021769ec_3* shop) {
    short windowId;
    short nameTextId = 0x1c;
    windowId = 4;
    short currentStatTextId = 0x1d;
    short newStatTextId = 0x1e;
    short arrowTextId = 0x1f;
    short statusTextId = 0x20;
    short statNameTextId = 0x21;
    short currentChanceTextId = 0x145;
    short newChanceTextId = 0x146;
    struct MenuLayout_0207fdcc_2* menuLayout = shop->pMenuLayout_89c_;
    GameState* gameState = GameState::GetInstance();
    GetParty_02010828(gameState);
    unsigned char memberCount = shop->unknown_1000_.memberCount_30_;

    switch (memberCount) {
    case 2:
        windowId = 5;
        nameTextId = 0x22;
        currentStatTextId = 0x24;
        newStatTextId = 0x26;
        arrowTextId = 0x28;
        statusTextId = 0x2a;
        statNameTextId = 0x2c;
        currentChanceTextId = 0x147;
        newChanceTextId = 0x149;
        break;
    case 3:
        windowId = 6;
        nameTextId = 0x2d;
        currentStatTextId = 0x30;
        newStatTextId = 0x33;
        arrowTextId = 0x36;
        statusTextId = 0x39;
        statNameTextId = 0x3c;
        currentChanceTextId = 0x14b;
        newChanceTextId = 0x14e;
        break;
    case 4:
        windowId = 7;
        nameTextId = 0x3d;
        currentStatTextId = 0x41;
        newStatTextId = 0x45;
        arrowTextId = 0x49;
        statusTextId = 0x4d;
        statNameTextId = 0x51;
        currentChanceTextId = 0x151;
        newChanceTextId = 0x155;
        break;
    }

    ShowMenuLayoutWindow_02080c20(menuLayout, windowId);
    SetMenuLayoutWindowPalette_02080c68(menuLayout, windowId, 0);
    HideMenuLayoutWindowTexts_02080b54(menuLayout, windowId);

    Struct_ov003_021769ec* item = FindItemData_020dedd0(&shop->itemTable_874_, shop->unknown_1000_.itemId_3a_);
    bool isEquipment = false;
    if (item != NULL) {
        isEquipment = inline_ov003_021769ec(item);
    }
    if (isEquipment) {
        for (unsigned char i = 0; i < memberCount; i++) {
            int restrictions = GetEquipRestrictions_020dd4c4((signed char)shop->unknown_1000_.memberIndices_1c_[i], item);
            int memberIndex = (signed char)shop->unknown_1000_.memberIndices_1c_[i];
            int name = 0;
            GameObject* partyMember = gameState->GetPartyMemberByIndex(memberIndex);
            if (partyMember != NULL) {
                name = *(int*)((char*)partyMember + 0x134);
            }
            SetMenuLayoutTextString_02080f8c((struct MenuLayout_02080f8c*)menuLayout, nameTextId, name);
            SetMenuLayoutTextColor_02080cc0((struct MenuLayout_02080cc0*)menuLayout, nameTextId, GetPartyMemberHPColor_020dcc98(memberIndex));
            ShowMenuLayoutText_02080b40(menuLayout, nameTextId);

            if (restrictions != 0) {
                SetMenuLayoutTextColor_02080cc0((struct MenuLayout_02080cc0*)menuLayout, statusTextId, 3);
                SetMenuLayoutTextStringId_0208103c(menuLayout, statusTextId, 0xb);
                ShowMenuLayoutText_02080b40(menuLayout, statusTextId);
            } else {
                SetMenuLayoutTextColor_02080cc0((struct MenuLayout_02080cc0*)menuLayout, statusTextId, 0xf);
                int slot = gItemCategoryEquipmentSlots_ov003_0217fb18[item->category_8_0_];
                if (slot < 0) {
                    return;
                }
                short equippedItemId = GetEquippedItem_02052df8((Struct_02052df8*)partyMember, slot);
                if (equippedItemId == item->itemId_18_) {
                    SetMenuLayoutTextStringId_0208103c(menuLayout, statusTextId, 0x22);
                    ShowMenuLayoutText_02080b40(menuLayout, statusTextId);
                } else {
                    // Room for a chance, which is written here before it is read again below.
                    union { unsigned short stat; float chance; } current, candidate;
                    unsigned short& currentStat = current.stat;
                    unsigned short& newStat = candidate.stat;
                    if (func_ov003_021753a0(shop, memberIndex, &currentStat, &newStat) != 0) {
                        int color = 0xf;
                        if (currentStat < newStat) {
                            color = 5;
                        }
                        if (currentStat > newStat) {
                            color = 9;
                        }
                        SetMenuLayoutTextColor_02080cc0((struct MenuLayout_02080cc0*)menuLayout, newStatTextId, color);
                        SetMenuLayoutTextValue_02080fa8((struct MenuLayout_02080fa8*)menuLayout, currentStatTextId, currentStat);
                        SetMenuLayoutTextValue_02080fa8((struct MenuLayout_02080fa8*)menuLayout, newStatTextId, newStat);
                        ShowMenuLayoutText_02080b40(menuLayout, currentStatTextId);
                        ShowMenuLayoutText_02080b40(menuLayout, newStatTextId);
                        ShowMenuLayoutText_02080b40(menuLayout, arrowTextId);
                    } else {
                        float currentChance;
                        float newChance;
                        func_ov003_021753a0(shop, memberIndex, &currentChance, &newChance);
                        int color = 0xf;
                        if (currentChance < newChance) {
                            color = 5;
                        }
                        if (currentChance > newChance) {
                            color = 9;
                        }
                        SetMenuLayoutTextColor_02080cc0((struct MenuLayout_02080cc0*)menuLayout, newChanceTextId, color);
                        SetMenuLayoutTextValue_02080fc4((struct MenuLayout_02080fc4*)menuLayout, currentChanceTextId, *(int*)&currentChance);
                        SetMenuLayoutTextValue_02080fc4((struct MenuLayout_02080fc4*)menuLayout, newChanceTextId, *(int*)&newChance);
                        ShowMenuLayoutText_02080b40(menuLayout, currentChanceTextId);
                        ShowMenuLayoutText_02080b40(menuLayout, newChanceTextId);
                        ShowMenuLayoutText_02080b40(menuLayout, arrowTextId);
                    }
                }
            }
            nameTextId++;
            currentStatTextId++;
            newStatTextId++;
            arrowTextId++;
            statusTextId++;
            currentChanceTextId++;
            newChanceTextId++;
        }

        if (item->comparedStat_c_7_ != 0) {
            ShowMenuLayoutText_02080b40(menuLayout, statNameTextId);
            SetMenuLayoutTextStringId_0208103c(menuLayout, statNameTextId, (short)(item->comparedStat_c_7_ + 0x2f));
        }
    } else {
        HideMenuLayoutWindow_02080c04(menuLayout, windowId);
    }

    OpenMenuLayoutWindow_020813ec(menuLayout, windowId);
}
