#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
extern unsigned short __attribute__((aligned(2))) gInitialWeaponAttackBonusSkillEntryIds_020e8a8c[];
#else
extern unsigned short __attribute__((aligned(4))) gInitialWeaponAttackBonusSkillEntryIds_020e8a8c[];
#endif

extern "C" int HasLearnedSkillEntry_02083b00(unsigned char* memberData, int skillEntryId);
extern "C" int GetSkillEntryBonus_0201137c(char* gameState, int skillEntryId);

// USA: GetSkillWeaponAttackBonus_02085cd0
extern "C" ARM int GetSkillWeaponAttackBonus_02085cd0(unsigned char* memberData, int weaponType) {
    if (weaponType < 0) {
        short weaponItemId = *(short*)(memberData + 0x2ac);
        if (weaponItemId > 0) {
            int weaponTypeBits = *(int*)(memberData + 0x29c);
            weaponType = (unsigned int)(weaponTypeBits << 23) >> 27;
        } else {
            weaponType = 0x21;
        }
    }
    GameState* gameState = GameState::GetInstance();
    short skillEntryIds[4];
    {
        const unsigned short* source = gInitialWeaponAttackBonusSkillEntryIds_020e8a8c;
        short* destination = skillEntryIds;
        int count = 4;
        do {
            *destination++ = *source++;
        } while (--count);
    }
    switch (weaponType) {
    case 0x21:
        skillEntryIds[0] = 0x84;
        skillEntryIds[1] = 0x8a;
        skillEntryIds[2] = 0x8d;
        break;
    case 0:
        skillEntryIds[0] = 1;
        skillEntryIds[1] = 5;
        skillEntryIds[2] = 7;
        break;
    case 1:
        skillEntryIds[0] = 0xb;
        skillEntryIds[1] = 0xf;
        skillEntryIds[2] = 0x11;
        break;
    case 2:
        skillEntryIds[0] = 0x17;
        skillEntryIds[1] = 0x19;
        skillEntryIds[2] = 0x1d;
        break;
    case 3:
        break;
    case 4:
        skillEntryIds[0] = 0x59;
        skillEntryIds[1] = 0x5b;
        skillEntryIds[2] = 0x5d;
        break;
    case 5:
        skillEntryIds[0] = 0x42;
        skillEntryIds[1] = 0x44;
        skillEntryIds[2] = 0x4a;
        break;
    case 6:
        skillEntryIds[0] = 0x6f;
        skillEntryIds[1] = 0x73;
        skillEntryIds[2] = 0x75;
        break;
    case 7:
        skillEntryIds[0] = 0x79;
        skillEntryIds[1] = 0x7b;
        skillEntryIds[2] = 0x7f;
        break;
    case 8:
        skillEntryIds[0] = 0xb1;
        skillEntryIds[1] = 0xb3;
        skillEntryIds[2] = 0xb7;
        break;
    case 9:
        skillEntryIds[0] = 0xbb;
        skillEntryIds[1] = 0xbf;
        skillEntryIds[2] = 0xc1;
        break;
    case 10:
        skillEntryIds[0] = 0xf3;
        skillEntryIds[1] = 0xf5;
        skillEntryIds[2] = 0xf7;
        break;
    case 11:
        skillEntryIds[0] = 0xd1;
        skillEntryIds[1] = 0xd3;
        skillEntryIds[2] = 0xd7;
        break;
    }
    int bonus = 0;
    unsigned char i;
    short skillEntryId;
    for (i = 0; (skillEntryId = skillEntryIds[i]) != -1; i++) {
        if (HasLearnedSkillEntry_02083b00(memberData, skillEntryId)) {
            bonus += GetSkillEntryBonus_0201137c((char*)gameState, skillEntryId);
        }
    }
    return bonus;
}
