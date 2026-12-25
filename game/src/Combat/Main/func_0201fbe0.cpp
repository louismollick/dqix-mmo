#include <globaldefs.h>

#include "Combat/ActionState.h"

// USA: HidePartyMemberPanel_0201fbe0
extern "C" ARM void HidePartyMemberPanel_0201fbe0(struct Struct_020fdc60 *panel, int isForced) {
    if (panel->flags_2_ != 0 && isForced == 0) return;
    if (panel->showTime_4_ != 0 && isForced == 0) return;
    if (panel->slideState_0_ == 2 || panel->slideState_0_ == 3 || isForced != 0 || panel->requestedState_1_ == 3) {
        panel->requestedState_1_ = 4;
    }
    panel->showTime_4_ = 0;
}
