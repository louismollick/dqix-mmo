#include <globaldefs.h>

// USA: SetTextWindowPageArrows_ov002_0216574c
extern "C" ARM void SetTextWindowPageArrows_ov002_0216574c(void* window, int hasPageArrows) {
    unsigned char* windowBytes = (unsigned char*)window;
    int flags = windowBytes[0xc5];
    if (hasPageArrows) {
        flags |= 0x8;
    } else {
        flags &= ~0x8;
    }
    windowBytes[0xc5] = flags;
}
