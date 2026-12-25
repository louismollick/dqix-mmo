#include <globaldefs.h>

// USA: EnableCameraTransform_0202ecec
extern "C" ARM void EnableCameraTransform_0202ecec(unsigned char* camera) {
    *(unsigned int*)(camera + 0x168) |= 0x1;
}
