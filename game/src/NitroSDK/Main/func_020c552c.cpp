#include <globaldefs.h>
#include "NitroSDK/Graphics3D/Internal.h"


extern "C" void UpdateDirectionMatrix();
extern "C" void func_020ca528(void* block, void* dst);

// USA: func_020c552c
ARM int func_020c552c(void* arg0) {
    unsigned int* var0 = (unsigned int*)0x4000600;
    if (*var0 & 0x8000000) {
        return -1;
    }
    UpdateDirectionMatrix();
    func_020ca528((unsigned char*)var0 + 0x80, arg0);
    return 0;
}
