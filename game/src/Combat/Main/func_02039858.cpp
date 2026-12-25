#include <globaldefs.h>

// USA: SetFollowedObjectIndex_02039858
extern "C" ARM void SetFollowedObjectIndex_02039858(unsigned char* object, int index) {
    object[0x1c8] = index;
}
