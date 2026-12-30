#include "battle-view.h"
#include <globaldefs.h>

#define REGION_OFFSET_0 0xea8
#define REGION_OFFSET_1 0xeac

extern int data_ov000_02184220;

// USA: SetBattleSceneState_ov000_02160d80
extern "C" ARM void SetBattleSceneState_ov000_02160d80(void* battleScene, int state) {
	*(int*)((char*)battleScene + REGION_OFFSET_0) = state;
	*(int*)((char*)battleScene + REGION_OFFSET_1) = 0;
    if (state == 4 && BattleView::Enabled()) {
        auto* battle = *(unsigned char**)((char*)battleScene + 0x29c);
        if (battle) BattleView::Record(BattleView::Finish, battle[0x8e14]);
    }
	data_ov000_02184220 = 1;
}
