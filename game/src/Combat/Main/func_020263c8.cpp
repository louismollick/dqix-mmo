#include <globaldefs.h>

// USA: SetTreasureMapInfoRedrawPending_020263c8
extern "C" ARM void SetTreasureMapInfoRedrawPending_020263c8(unsigned char* display, int isPending) {
#if defined(jpn)
    display[0x6cc] = isPending != 0;
#else
    display[0x778] = isPending != 0;
#endif
}
