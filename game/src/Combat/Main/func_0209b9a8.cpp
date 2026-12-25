#include <globaldefs.h>

struct Struct_0209ae10 { char unknown_0_[0x34]; unsigned int extraMonsters_34_[6]; };

// USA: SetBattleEncounterExtraMonster_0209b9a8
extern "C" ARM void SetBattleEncounterExtraMonster_0209b9a8(struct Struct_0209ae10 *groups, int groupIndex, int entryIndex, unsigned int *entry) {
    groups[groupIndex].extraMonsters_34_[entryIndex] = *entry;
}
