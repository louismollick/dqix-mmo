#include <globaldefs.h>

// USA: SetTreasureMapInfoVisible_02026418
extern "C" ARM void SetTreasureMapInfoVisible_02026418(unsigned char* display, unsigned char isVisible) {
#if defined(jpn)
    display[0x6b8] = isVisible;
#else
    display[0x764] = isVisible;
#endif
}
