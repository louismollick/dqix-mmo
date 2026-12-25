#include <globaldefs.h>

extern "C" void CollectActionSideCombatantIndices_ov000_0218177c(void* battle, int action, int isFromActor, int isSameSide, int outIndices);

// USA: func_ov000_02181a5c
extern "C" ARM void func_ov000_02181a5c(void* arg0, int arg1, int arg2) {
    CollectActionSideCombatantIndices_ov000_0218177c(arg0, arg1, 1, 1, arg2);
}
