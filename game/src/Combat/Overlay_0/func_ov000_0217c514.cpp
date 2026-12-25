#include <globaldefs.h>
#include "GameState/GameState.h"

struct PartyMember_02054000;
extern "C" void* GetEquippedWeaponItemData_02054000(struct PartyMember_02054000* gameObject);

struct Struct_ov000_0217c514 {
    unsigned int category_0_0_ : 4;
    unsigned int subcategory_0_4_ : 5;
    unsigned int unknown_1_1_ : 23;
};

struct Struct_ov000_0217c514_2 {
    char unknown_0_[8];
    struct Struct_ov000_0217c514 category_8_;
    char unknown_c_[0x18 - 0xc];
    short itemId_18_;
};

// USA: AddEquippedWeaponTypeBit_ov000_0217c514
extern "C" ARM int AddEquippedWeaponTypeBit_ov000_0217c514(int memberIndex, int weaponTypeMask) {
    GameState* gameState = GameState::GetInstance();
    GameObject* partyMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, memberIndex);
    if (!partyMember) return weaponTypeMask;
    struct Struct_ov000_0217c514_2* weaponItemData = (struct Struct_ov000_0217c514_2*)GetEquippedWeaponItemData_02054000((struct PartyMember_02054000*)partyMember);
    if (!weaponItemData) return weaponTypeMask;
    if (weaponItemData->itemId_18_ > 0) {
        int isEquipment = (weaponItemData->category_8_.category_0_0_ <= 7);
        if (isEquipment) {
            if (weaponItemData->category_8_.subcategory_0_4_ <= 11) {
                weaponTypeMask |= 1 << weaponItemData->category_8_.subcategory_0_4_;
            }
        }
    }
    return weaponTypeMask;
}
