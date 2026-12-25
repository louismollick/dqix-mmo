#include <globaldefs.h>
#include "GameState/GameState.h"


struct Struct_020a620c {
    char unknown_0_[0xa];
    unsigned char state_a_;
};

typedef void (Struct_020a620c::*Type_02000c9c)();
struct Struct_020e907c { Type_02000c9c stateMethods_0_[4]; };
extern struct Struct_020e907c gSlimeBGStateMethods_020e907c;
extern Type_02000c9c gNullMemberFunctionPointer_020e6d5c;

// USA: UpdateSlimeBG_020a620c
extern "C" ARM int UpdateSlimeBG_020a620c(Struct_020a620c* scrollingBackground) {
    struct Struct_020e907c slimeBGStateMethods;
    GameState::GetInstance()->GetTickCount();
    slimeBGStateMethods = gSlimeBGStateMethods_020e907c;
    slimeBGStateMethods.stateMethods_0_[3] = gNullMemberFunctionPointer_020e6d5c;
    if (slimeBGStateMethods.stateMethods_0_[scrollingBackground->state_a_] == 0) {
        return 0;
    }
    (scrollingBackground->*slimeBGStateMethods.stateMethods_0_[scrollingBackground->state_a_])();
    return 1;
}
