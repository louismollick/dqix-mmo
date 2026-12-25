#include <globaldefs.h>

// USA: IsTitleIdleTimeoutEnabled_02012034
extern "C" ARM unsigned char IsTitleIdleTimeoutEnabled_02012034(void* gameState) {
    return ((unsigned char*)gameState + 0x7000)[0xf70];
}
