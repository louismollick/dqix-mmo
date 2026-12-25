#include <globaldefs.h>
#include "Combat/CombatantDisplay.h"

#if defined(jpn)
enum { Enum_0201fd38_28 = 0x1d, Enum_0201fd38_36 = 0x26 };
#else
enum { Enum_0201fd38_28 = 0x1c, Enum_0201fd38_36 = 0x24 };
#endif

#include "GameState/GameState.h"

// USA: DrawPartyMemberPanelMP_0201fd38

struct Struct_020fdcb0_4 {
    int currHP_0_;
    int currMP_4_;
    int maxHP_8_;
    int maxMP_c_;
    int unknown_10_[4];
};

extern struct Struct_020fdcb0_4 gPartyStatsCache_020fdcb0[];

extern "C" ARM void DrawPartyMemberPanelMP_0201fd38(Struct_020fdc60_2* panel, int panelIndex, int memberIndex) {
    if (GameState::GetInstance()->GetPartyMemberByIndex(memberIndex) != NULL) {
        struct Struct_020fdcb0_4* stats = &gPartyStatsCache_020fdcb0[memberIndex];
        int currMP = stats->currMP_4_;
        if (currMP >= 0) {
            DrawPartyMemberPanelStat_0201fdd0(panel, panelIndex, memberIndex, currMP, stats->maxMP_c_, 0x30, Enum_0201fd38_28, 7, Enum_0201fd38_36, 0xb, 0xc, 1);
        }
    }
}
