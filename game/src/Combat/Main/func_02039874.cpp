#include <globaldefs.h>

// USA: GetFollowLineIndex_02039874
extern "C" ARM int GetFollowLineIndex_02039874(void* object) {
#if defined(jpn)
    return *(signed char*)((char*)object + 0x1bd);
#else
    return *(signed char*)((char*)object + 0x1c9);
#endif
}
