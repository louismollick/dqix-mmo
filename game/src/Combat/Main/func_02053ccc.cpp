#include <globaldefs.h>

// USA: GetOccupiedTriggerFeature_02053ccc
extern "C" ARM int GetOccupiedTriggerFeature_02053ccc(unsigned char* gameObject) {
    return *(int*)(gameObject + 0x188);
}
