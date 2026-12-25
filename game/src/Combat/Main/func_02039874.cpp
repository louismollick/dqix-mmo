#include <globaldefs.h>

// USA: GetFollowLineIndex_02039874
extern "C" ARM int GetFollowLineIndex_02039874(void* object) {
    return *(signed char*)((char*)object + 0x1c9);
}
