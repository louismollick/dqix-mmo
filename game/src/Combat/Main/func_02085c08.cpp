#include <globaldefs.h>
#if defined(jpn)
enum { Enum_02085c08_2301 = 0x865 };
enum { Enum_02085c08_2293 = 0x85d };
#else
enum { Enum_02085c08_2301 = 0x8fd };
enum { Enum_02085c08_2293 = 0x8f5 };
#endif

#include "GameState/GameState.h"

extern "C" int GetSkillEntryBonus_0201137c(char* gameState, int skillEntryId);

// USA: GetSkillWeaponEvasionBonus_02085c08
extern "C" ARM int GetSkillWeaponEvasionBonus_02085c08(unsigned char* memberData) {
    short weaponItemId = *(short*)(memberData + 0x2ac);
    int weaponType = 0x21;
    GameState* gameState;
    int bonus;
    if (weaponItemId > 0) {
        int weaponTypeBits = *(int*)(memberData + 0x29c);
        weaponType = (unsigned int)(weaponTypeBits << 23) >> 27;
    }
    gameState = GameState::GetInstance();
    bonus = 0;
    if (weaponType != 5) {
        if (weaponType == 0x21) {
            if (memberData[Enum_02085c08_2301] & 1) {
                bonus += GetSkillEntryBonus_0201137c((char*)gameState, 0x88);
            }
        }
    } else {
        if (memberData[Enum_02085c08_2293] & 1) {
            bonus += GetSkillEntryBonus_0201137c((char*)gameState, 0x48);
        }
    }
    return bonus;
}
