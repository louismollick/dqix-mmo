#include <globaldefs.h>

extern "C" void CollectActionSideCombatantIndices_ov000_0218177c(void* battle, int action, int isFromActor, int isSameSide, int outIndices);

// USA: func_ov000_02181a74
extern "C" ARM void func_ov000_02181a74(void* arg0, int arg1, int arg2) {
    CollectActionSideCombatantIndices_ov000_0218177c(arg0, arg1, 0, 1, arg2);
}
