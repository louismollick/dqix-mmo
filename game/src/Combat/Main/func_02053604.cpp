#include <globaldefs.h>

// USA: GetCurrentGestureId_02053604
extern "C" ARM int GetCurrentGestureId_02053604(signed char* gameObject) {
#if defined(jpn)
    signed char gestureCount = gameObject[0x170];
#else
    signed char gestureCount = gameObject[0x17c];
#endif
    if (gestureCount == 0) return -1;
#if defined(jpn)
    signed char gestureIndex = gameObject[0x171];
#else
    signed char gestureIndex = gameObject[0x17d];
#endif
    if (gestureIndex >= 4) return -1;
    signed char* gestureEntry = gameObject + gestureIndex;
#if defined(jpn)
    return gestureEntry[0x16c];
#else
    return gestureEntry[0x178];
#endif
}
