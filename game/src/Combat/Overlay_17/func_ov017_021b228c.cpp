#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_02018300_3;
extern "C" void DisablePlayerControl_020397cc(struct Struct_02018300_3* object, int standStill);

struct Struct_ov017_021b228c;
typedef int (Struct_ov017_021b228c::*Type_02000c9c_3)();

extern const Type_02000c9c_3 gNullMemberFunctionPointer_020e6d5c;
extern Type_02000c9c_3 gMenuTaskStateMethods_ov017_021d79e0[];

extern int data_ov017_021d83f0;

// USA: UpdateMenuTask_ov017_021b228c
extern "C" ARM void UpdateMenuTask_ov017_021b228c(unsigned char* menuTask) {
    GameObject* currentLeader = GameState::GetInstance()->GetUnknownGameObject();
    if (currentLeader != NULL) {
        DisablePlayerControl_020397cc((struct Struct_02018300_3*)currentLeader, 1);
    }
    if (!(data_ov017_021d83f0 & 1)) {
        gMenuTaskStateMethods_ov017_021d79e0[8] = gNullMemberFunctionPointer_020e6d5c;
        data_ov017_021d83f0 |= 1;
    }
    int state = *(int*)(menuTask + 8);
    if (gMenuTaskStateMethods_ov017_021d79e0[state] == 0) return;
    *(int*)(menuTask + 8) = (((Struct_ov017_021b228c*)menuTask)->*gMenuTaskStateMethods_ov017_021d79e0[state])();
}
