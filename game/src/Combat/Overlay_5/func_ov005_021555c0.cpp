#define R(j,u) (u)
#include <globaldefs.h>
#include <GameState/GameState.h>

extern "C" void* GetParty_02010828(GameState* gameState);
extern "C" short* GetEquipmentBagItemIds_0207c5f8(unsigned char* bag, unsigned int category);
extern "C" signed char* GetEquipmentBagCounts_0207c60c(void* bag, unsigned int category);

extern "C" unsigned char gEquipMenuItemCategories_ov005_0215cd60[8];

struct Struct_ov005_02153ba4 {
    short itemId_0_;
    signed char unknown_2_;
    unsigned char unknown_3_;
    void* unknown_4_;
    void* pItemSprite_8_;
    int unknown_c_;
    int unknown_10_;
    int unknown_14_;
    short unknown_18_;
};

struct Struct_ov005_02153954 {
    char unknown_0_[R(0x2d08, 0x2d90)];
    Struct_ov005_02153ba4 itemSlots_2d90_[24];
    char unknown_3030_[0x3dbc - 0x3030];
    unsigned char unknown_3dbc_;
    signed char unknown_3dbd_;
};

// USA: FillEquipMenuItemGrid_ov005_021555c0
extern "C" ARM void FillEquipMenuItemGrid_ov005_021555c0(Struct_ov005_02153954* equipMenuUI) {
    char* party = (char*)GetParty_02010828(GameState::GetInstance());
    short* itemIds = GetEquipmentBagItemIds_0207c5f8((unsigned char*)(party + 0x1d4), gEquipMenuItemCategories_ov005_0215cd60[equipMenuUI->unknown_3dbc_]);
    signed char* counts = GetEquipmentBagCounts_0207c60c(party + 0x1d4, gEquipMenuItemCategories_ov005_0215cd60[equipMenuUI->unknown_3dbc_]);
    signed char page = equipMenuUI->unknown_3dbd_;
    for (int i = 0; i < 16; i++) {
        Struct_ov005_02153ba4* cell = &equipMenuUI->itemSlots_2d90_[i + 8];
        int slot = i + page * 16;
        short itemId = itemIds[slot];
        signed char count = counts[slot];
        if (itemId == cell->unknown_18_)
            cell->unknown_3_ = 1;
        else
            cell->unknown_3_ = 0;
        cell->itemId_0_ = itemId;
        cell->unknown_2_ = count;
    }
}
