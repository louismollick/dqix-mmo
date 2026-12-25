#include <globaldefs.h>
#include "Combat/CombatantDisplay.h"

#if defined(jpn)
enum { Enum_0201fca0_24 = 0x19 };
#else
enum { Enum_0201fca0_24 = 0x18 };
#endif

#include "GameState/GameState.h"

// USA: DrawPartyMemberPanelHP_0201fca0

struct Struct_020fdcb0_4 {
    int currHP_0_;
    int currMP_4_;
    int maxHP_8_;
    int maxMP_c_;
    int unknown_10_[4];
};

extern struct Struct_020fdcb0_4 gPartyStatsCache_020fdcb0[];

extern "C" ARM void DrawPartyMemberPanelHP_0201fca0(Struct_020fdc60_2* panel, int panelIndex, int memberIndex) {
    if (GameState::GetInstance()->GetPartyMemberByIndex(memberIndex) != NULL) {
        struct Struct_020fdcb0_4* stats = &gPartyStatsCache_020fdcb0[memberIndex];
        int currHP = stats->currHP_0_;
        if (currHP >= 0) {
            DrawPartyMemberPanelStat_0201fdd0(panel, panelIndex, memberIndex, currHP, stats->maxHP_8_, 0x30, 0x10, 7, Enum_0201fca0_24, 9, 0xa, 0);
        }
    }
}
