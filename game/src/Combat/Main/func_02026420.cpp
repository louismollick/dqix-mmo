#include <globaldefs.h>

// USA: SetTreasureMapInfoTextShown_02026420
extern "C" ARM void SetTreasureMapInfoTextShown_02026420(unsigned char* display, unsigned char isShown) {
#if defined(jpn)
    display[0x6b9] = isShown;
#else
    display[0x765] = isShown;
#endif
}
