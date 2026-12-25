#include <globaldefs.h>

// USA: GetCurrentGestureId_02053604
extern "C" ARM int GetCurrentGestureId_02053604(signed char* gameObject) {
    signed char gestureCount = gameObject[0x17c];
    if (gestureCount == 0) return -1;
    signed char gestureIndex = gameObject[0x17d];
    if (gestureIndex >= 4) return -1;
    signed char* gestureEntry = gameObject + gestureIndex;
    return gestureEntry[0x178];
}
