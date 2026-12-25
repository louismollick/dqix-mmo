#include <globaldefs.h>

// USA: GetFollowedObjectIndex_02039860
extern "C" ARM int GetFollowedObjectIndex_02039860(void* object) {
    return *(signed char*)((char*)object + 0x1c8);
}
