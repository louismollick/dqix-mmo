#include <globaldefs.h>

// USA: GetFollowerIndex_020546bc
extern "C" ARM int GetFollowerIndex_020546bc(void* companion) {
    return *(signed char*)((char*)companion + 0x2d1);
}
