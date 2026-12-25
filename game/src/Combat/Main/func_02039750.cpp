#include <globaldefs.h>

// USA: GetGestureDirection_02039750
extern "C" ARM int GetGestureDirection_02039750(void* object) {
#if defined(jpn)
    return *(int*)((char*)object + 0x254);
#else
    return *(int*)((char*)object + 0x260);
#endif
}
