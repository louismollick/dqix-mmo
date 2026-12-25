#include <globaldefs.h>
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "GameState/GameState.h"

extern "C" int CollectPartyCombatantIndices_ov000_0215e9fc(int battle, short* indices, int maxCount, int filterFlags);
extern "C" void __clear(void* arg0, int arg1);
struct Struct_ov024_021eda78_5;
extern "C" int func_ov024_021edc08(struct Struct_ov024_021eda78_5* arg0);

struct Struct_ov024_021ede2c { int pBattle_0_; };

struct Struct_ov024_021fea44 { short combatantIndices_0_[4]; };
extern struct Struct_ov024_021fea44 gInitialPartyCombatantIndices_ov024_021fea44;

// USA: IsReverseCycleOnFewMembers_ov024_021ede2c
extern "C" ARM int IsReverseCycleOnFewMembers_ov024_021ede2c(struct Struct_ov024_021ede2c* targetSelector) {
    struct Struct_ov024_021fea44 partyIndices = gInitialPartyCombatantIndices_ov024_021fea44;
    int partyCount = CollectPartyCombatantIndices_ov000_0215e9fc(targetSelector->pBattle_0_, partyIndices.combatantIndices_0_, 4, 1);
    if (partyCount <= 0) return 0;
    short reverseCycleIndices[4];
    __clear(reverseCycleIndices, 8);
    unsigned short reverseCycleCount = 0;
    for (int i = 0; i < partyCount; i++) {
        GameObject* member = GetCombatantByID(targetSelector->pBattle_0_, partyIndices.combatantIndices_0_[i]);
        if (!member) continue;
        if (!func_ov024_021edc08((struct Struct_ov024_021eda78_5*)member)) continue;
        reverseCycleIndices[reverseCycleCount++] = partyIndices.combatantIndices_0_[i];
    }
    return (reverseCycleCount * 3 < partyCount) ? 1 : 0;
}
