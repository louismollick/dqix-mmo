#include <globaldefs.h>
#include "std_library_functions.h"

struct BattleEncounterGroupList_020287b4_2 {
    unsigned char unknown_0_[0x1c8];
    int lastGroupIndex_1c8_;
    int fieldMonsterEntryCount_1cc_;
    int extraMonsterEntryCount_1d0_;
};

// USA: ResetBattleEncounterGroups_0209af34
extern "C" ARM void ResetBattleEncounterGroups_0209af34(struct BattleEncounterGroupList_020287b4_2* groups) {
    groups->lastGroupIndex_1c8_ = -1;
    groups->fieldMonsterEntryCount_1cc_ = 0;
    groups->extraMonsterEntryCount_1d0_ = 0;
    memset(groups, 0, 0x1c8);
}
