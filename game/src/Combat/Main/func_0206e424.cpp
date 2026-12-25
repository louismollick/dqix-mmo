#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif


struct Struct_0206e424 {
    unsigned int unknown_0_;
    unsigned int unknown_4_;
    unsigned int unknown_8_0_ : 4;
    unsigned int unknown_8_4_ : 28;
    unsigned int unknown_c_0_ : 12;
    unsigned int obtainedFlagNumber_d_4_ : 11;
    unsigned int unknown_e_7_ : 9;
    unsigned int unknown_10_[4];
};
struct Struct_0206e424_2 {
    unsigned char unknown_0_[0x194];
    Struct_0206e424 equipment_194_[9];
};
struct Struct_0206e424_3 {
    unsigned char unknown_0_[0x8c];
    unsigned char flags_8c_[1];
};
struct Struct_020e87b4 {
    signed char equipmentSlots_0_[9];
};
struct Struct_0206e424_4 {
    unsigned char unknown_0_[0x14];
    unsigned int unknown_14_0_ : 18;
    unsigned int wardrobeCount_16_2_ : 11;
    unsigned int unknown_17_5_ : 3;
    unsigned char unknown_18_[0xb0 - 0x18];
};
extern Struct_020e87b4 gWardrobeEquipmentSlots_020e87b4;
extern "C" int func_02053c6c(unsigned char*);
extern "C" int func_0206dfb0(int, unsigned char*, int);
extern "C" void SetFlag_0206df6c(void*, unsigned char*, int, int);
extern "C" void GetBattleRecords_020ac4c0(void*);
extern "C" void AddWardrobeCount_020a04c8(Struct_0206e424_4*, unsigned int);
extern "C" void SetBattleRecords_020ac494(void*);

static inline int inline_0206e424(Struct_0206e424* arg0) {
    return arg0->unknown_8_0_ <= 7;
}

// USA: RecordEquippedWardrobeItems_0206e424
extern "C" ARM void RecordEquippedWardrobeItems_0206e424(Struct_0206e424_3* flagManager, int memberIndex) {
    int isMemberIndexValid;
    if (memberIndex >= 0 && memberIndex <= 3) isMemberIndexValid = 1;
    else isMemberIndexValid = 0;
    if (!isMemberIndexValid) return;
    GameObject* partyMember = GameState::GetInstance()->GetPartyMemberByIndex(memberIndex);
    if (!partyMember) return;
    Struct_0206e424_2* memberData = (Struct_0206e424_2*)func_02053c6c((unsigned char*)partyMember);
    if (!memberData) return;
    Struct_020e87b4 wardrobeSlots = gWardrobeEquipmentSlots_020e87b4;
    Struct_0206e424* equipment = memberData->equipment_194_;
    unsigned char newItemCount = 0;
    unsigned char wardrobeSlotIndex = 0;
    while (wardrobeSlots.equipmentSlots_0_[wardrobeSlotIndex] >= 0) {
        Struct_0206e424* item = &equipment[wardrobeSlots.equipmentSlots_0_[wardrobeSlotIndex]];
        if (inline_0206e424(item)) {
            unsigned short obtainedFlagNumber = item->obtainedFlagNumber_d_4_;
            if (obtainedFlagNumber) {
                if (!func_0206dfb0((int)flagManager, flagManager->flags_8c_, obtainedFlagNumber + 0xc76)) {
                    SetFlag_0206df6c(flagManager, flagManager->flags_8c_, obtainedFlagNumber + 0xc76, 1);
                    newItemCount++;
                }
            }
        }
        wardrobeSlotIndex++;
    }
    Struct_0206e424_4 records;
    GetBattleRecords_020ac4c0(&records);
    AddWardrobeCount_020a04c8(&records, newItemCount);
    SetBattleRecords_020ac494(&records);
}
