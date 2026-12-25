#include <globaldefs.h>

// USA: SetLeaderObjectIndex_020546a0
extern "C" ARM void SetLeaderObjectIndex_020546a0(void* companion, int leaderObjectIndex) {
    *(unsigned char*)((char*)companion + 0x2d0) = leaderObjectIndex;
}
