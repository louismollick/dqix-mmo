#include <globaldefs.h>

// USA: GetGestureDirection_02039750
extern "C" ARM int GetGestureDirection_02039750(void* object) {
    return *(int*)((char*)object + 0x260);
}
