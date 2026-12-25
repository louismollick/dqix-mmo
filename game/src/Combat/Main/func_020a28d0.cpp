#include <globaldefs.h>

// USA: DisableZoneCameraTurning_020a28d0
extern "C" ARM void DisableZoneCameraTurning_020a28d0(unsigned char* camera) {
    *(unsigned int*)(camera + 0x240) = 0;
}
