#include <globaldefs.h>

// USA: GetOccupiedTriggerFeature_02053ccc
extern "C" ARM int GetOccupiedTriggerFeature_02053ccc(unsigned char* gameObject) {
#if defined(jpn)
    return *(int*)(gameObject + 0x17c);
#else
    return *(int*)(gameObject + 0x188);
#endif
}
