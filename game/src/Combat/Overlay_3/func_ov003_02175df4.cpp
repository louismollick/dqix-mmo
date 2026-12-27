#include <globaldefs.h>
#include "GameState/GameState.h"


enum { Enum_ov003_02175df4_2204 = 0x89c };
enum { Enum_ov003_02175df4_4108 = 0x100c };
enum { Enum_ov003_02175df4_2208 = 0x8a0 };
enum { Enum_ov003_02175df4_4124 = 0x101c };
enum { Enum_ov003_02175df4_4114 = 0x1012 };
enum { Enum_ov003_02175df4_4154 = 0x103a };
enum { Enum_ov003_02175df4_4148 = 0x1034 };

struct EquipmentBag_0207c484;
struct ItemBag_02061c04_23;
struct PartyMemberData_02061c04_22;

extern "C" int RemoveEquipmentFromBag_0207c484(struct EquipmentBag_0207c484* bag, int itemId, int count, int category);
extern "C" short GetMenuLayoutWindowFirstSelectableTextId_02080468(void* menuLayout, int windowId);
extern "C" struct PartyMemberData_02061c04_22* func_02053c6c(unsigned char* gameObject);
extern "C" void RemoveHeldItemByIndex_0208386c(struct PartyMemberData_02061c04_22* memberData, int index);
extern "C" int RemoveItemFromBag_020a0a08(struct ItemBag_02061c04_23* bag, int itemId, int count);

struct Struct_ov003_02175df4 {
    char unknown_0_[0x8];
    unsigned int unknown_8_0_ : 4;
};

struct Struct_ov003_02175df4_2 {
    char unknown_0_[0x8];
    Struct_ov003_02175df4* unknown_8_;
    char unknown_c_[Enum_ov003_02175df4_2204 - 0xc];
    void* unknown_89c_;
    char unknown_8a0_[Enum_ov003_02175df4_4108 - Enum_ov003_02175df4_2208];
    short unknown_100c_;
    short unknown_100e_;
    short unknown_1010_;
    char unknown_1012_[Enum_ov003_02175df4_4124 - Enum_ov003_02175df4_4114];
    int unknown_101c_[5];
    int unknown_1030_;
    char unknown_1034_[Enum_ov003_02175df4_4154 - Enum_ov003_02175df4_4148];
    short unknown_103a_;
    signed char unknown_103c_;
};

// Negative owner denotes the party bag. Equipment has its own inventory.
int RemoveShopSale(int category, int item, int count, int owner, int index) {
    auto* state = GameState::GetInstance();
    auto* party = (char*)GetParty_02010828(state);
    if (category < 8) {
        return RemoveEquipmentFromBag_0207c484((EquipmentBag_0207c484*)(party + 0x1d4), item, count, category);
    } else if (owner < 0) {
        RemoveItemFromBag_020a0a08((ItemBag_02061c04_23*)party, item, count);
    } else {
        auto* member = state->GetPartyMemberByIndex(owner);
        if (!member) return 0;
        RemoveHeldItemByIndex_0208386c(func_02053c6c((unsigned char*)member), index);
    }
    return 1;
}

// USA: func_ov003_02175df4
extern "C" ARM int func_ov003_02175df4(Struct_ov003_02175df4_2* arg0) {
    int owner = -1;
    int index = 0;
    int category = arg0->unknown_100c_ == 0x77 ? arg0->unknown_8_->unknown_8_0_ : 8;
    if (arg0->unknown_100c_ != 0x77) {
        int window = 0x10 + arg0->unknown_1030_;
        short row = arg0->unknown_1010_ - GetMenuLayoutWindowFirstSelectableTextId_02080468(arg0->unknown_89c_, window);
        if (row < arg0->unknown_1030_) {
            owner = arg0->unknown_101c_[row];
            index = arg0->unknown_100e_ - GetMenuLayoutWindowFirstSelectableTextId_02080468(arg0->unknown_89c_, 0x15);
        }
    }
    return RemoveShopSale(category, arg0->unknown_103a_, arg0->unknown_103c_, owner, index);
}
