#include <globaldefs.h>

struct SkillEntry_0201137c { int unknown_0_; unsigned int unknown_4_; };
extern "C" struct SkillEntry_0201137c* FindSkillEntry_0209a594(void* table, int skillEntryId);

// USA: GetSkillEntryBonus_0201137c
extern "C" ARM int GetSkillEntryBonus_0201137c(char* gameState, int skillEntryId) {
    struct SkillEntry_0201137c* entry;
    unsigned int bonus = 0;
    entry = FindSkillEntry_0209a594(gameState + 0x572c, skillEntryId);
    if (entry != NULL) {
        bonus = (entry->unknown_4_ << 12) >> 24;
    }
    return bonus;
}
