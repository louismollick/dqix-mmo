#include <globaldefs.h>
#include "World/Object3D.h"
#include "Combat/ObjectStateInitialization.h"
struct GameObject_02032e58;

// USA: PauseAnimation_02033fec
extern "C" ARM void PauseAnimation_02033fec(GameObject_02032e58* object) {
    unsigned char* objectBytes = (unsigned char*)object;
    object->obj3D_0_.EnableFlag(0x40000);
    objectBytes[0xe0] |= 0x2;
}
