#include <globaldefs.h>

// USA: LearnSkillEntry_02083acc
extern "C" ARM void LearnSkillEntry_02083acc(unsigned char* memberData, int skillEntryId) {
    unsigned char* learnedSkillEntries = memberData + 0x8ec;
    learnedSkillEntries[skillEntryId / 8] |= 1 << (skillEntryId % 8);
}
