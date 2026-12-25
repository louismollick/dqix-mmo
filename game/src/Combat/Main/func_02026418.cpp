#include <globaldefs.h>

// USA: SetTreasureMapInfoVisible_02026418
extern "C" ARM void SetTreasureMapInfoVisible_02026418(unsigned char* display, unsigned char isVisible) {
    display[0x764] = isVisible;
}
