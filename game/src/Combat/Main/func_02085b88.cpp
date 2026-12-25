#include <globaldefs.h>
#if defined(jpn)
enum { Enum_02085b88_2288 = 0x858 };
#else
enum { Enum_02085b88_2288 = 0x8f0 };
#endif

#include "GameState/GameState.h"

extern "C" int GetSkillEntryBonus_0201137c(char* gameState, int skillEntryId);

// USA: GetSkillShieldBlockBonus_02085b88
extern "C" ARM int GetSkillShieldBlockBonus_02085b88(unsigned char* memberData) {
    GameState* gameState;
    int bonus;
    if (*(short*)(memberData + 0x2cc) <= 0) {
        return 0;
    }
    gameState = GameState::GetInstance();
    bonus = 0;
    if (memberData[Enum_02085b88_2288] & 4) {
        bonus += GetSkillEntryBonus_0201137c((char*)gameState, 0x22);
    }
    if (memberData[Enum_02085b88_2288] & 0x10) {
        bonus += GetSkillEntryBonus_0201137c((char*)gameState, 0x24);
    }
    if (memberData[Enum_02085b88_2288] & 0x40) {
        bonus += GetSkillEntryBonus_0201137c((char*)gameState, 0x26);
    }
    return bonus;
}
