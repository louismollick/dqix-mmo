#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" int HasLearnedSkillEntry_02083b00(unsigned char* memberData, int skillEntryId);
extern "C" int GetSkillEntryBonus_0201137c(char* gameState, int skillEntryId);

struct Struct_02085ab8 {
    unsigned char unknown_0_[0x18];
    unsigned int unknown_18_0_ : 12;
    unsigned int unknown_19_4_ : 4;
    unsigned int unknown_1a_0_ : 16;
};

struct Struct_02085ab8_2 {
    unsigned int unknown_0_0_ : 4;
    unsigned int weaponType_0_4_ : 5;
    unsigned int unknown_1_1_ : 23;
};

struct Struct_020e8c00 {
    int weaponType_0_;
    int skillEntryId_4_;
};
extern struct Struct_020e8c00 data_020e8c00[];

#if defined(jpn)
enum { Enum_02085ab8_2296 = 0x860 };
#else
enum { Enum_02085ab8_2296 = 0x8f8 };
#endif

// USA: GetSkillCritRateBonus_02085ab8
extern "C" ARM int GetSkillCritRateBonus_02085ab8(unsigned char* memberData, struct Struct_02085ab8* actionData) {
    GameState* gameState = GameState::GetInstance();
    unsigned int actionType = actionData->unknown_19_4_;
    if (actionType == 2) {
        if ((memberData[Enum_02085ab8_2296] & 0x80) == 0) {
            return 0;
        }
        return GetSkillEntryBonus_0201137c((char*)gameState, 0x67);
    }

    int weaponType = 0x21;
    if (*(short*)(memberData + 0x2ac) > 0) {
        weaponType = ((struct Struct_02085ab8_2*)(memberData + 0x29c))->weaponType_0_4_;
    }

    int skillEntryId = -1;
    struct Struct_020e8c00* entry = data_020e8c00;
    while (entry->weaponType_0_ != skillEntryId) {
        if (entry->weaponType_0_ == weaponType) {
            skillEntryId = (short)entry->skillEntryId_4_;
            break;
        }
        entry++;
    }

    int bonus = 0;
    if (skillEntryId != -1) {
        if (HasLearnedSkillEntry_02083b00(memberData, skillEntryId)) {
            bonus += GetSkillEntryBonus_0201137c((char*)gameState, skillEntryId);
        }
    }
    return bonus;
}
