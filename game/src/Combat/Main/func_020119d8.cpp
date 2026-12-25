#include <globaldefs.h>

// USA: SetCanvassChoosingFlag_020119d8
extern "C" ARM void SetCanvassChoosingFlag_020119d8(void* gameState) {
    unsigned char* gameStateBytes = (unsigned char*)gameState;
#if defined(jpn)
    (gameStateBytes + 0x6000)[0x200] = 1;
#else
    (gameStateBytes + 0x6000)[0x480] = 1;
#endif
}
