#include <globaldefs.h>

// USA: ClearCameraTurn_0202e948
extern "C" ARM void ClearCameraTurn_0202e948(unsigned char* camera) {
    *(unsigned short*)(camera + 0x20e) = 0;
    *(unsigned short*)(camera + 0x210) = 0;
}
