#include <globaldefs.h>

#if defined(jpn)
enum { Enum_02085f1c_2290 = 0x85a, Enum_02085f1c_2291 = 0x85b };
#else
enum { Enum_02085f1c_2290 = 0x8f2, Enum_02085f1c_2291 = 0x8f3 };
#endif

#include "GameState/GameState.h"

extern "C" int GetSkillEntryBonus_0201137c(char* gameState, int skillEntryId);

// USA: GetSkillWeaponMaxMPBonus_02085f1c
extern "C" ARM int GetSkillWeaponMaxMPBonus_02085f1c(unsigned char* memberData, int weaponType) {
    GameState* gameState;
    int bonus;
    if (weaponType < 0) {
        short weaponItemId = *(short*)(memberData + 0x2ac);
        if (weaponItemId > 0) {
            int weaponTypeBits = *(int*)(memberData + 0x29c);
            weaponType = (unsigned int)(weaponTypeBits << 23) >> 27;
        } else {
            weaponType = 0x21;
        }
    }
    gameState = GameState::GetInstance();
    bonus = 0;
    if (weaponType == 3) {
        if (memberData[Enum_02085f1c_2290] & 0x80) {
            bonus += GetSkillEntryBonus_0201137c((char*)gameState, 0x37);
        }
        if (memberData[Enum_02085f1c_2291] & 0x8) {
            bonus += GetSkillEntryBonus_0201137c((char*)gameState, 0x3b);
        }
        if (memberData[Enum_02085f1c_2291] & 0x40) {
            bonus += GetSkillEntryBonus_0201137c((char*)gameState, 0x3e);
        }
    }
    return bonus;
}
