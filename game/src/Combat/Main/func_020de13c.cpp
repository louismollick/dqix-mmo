#include <globaldefs.h>

// USA: IsLoadingSlimeOrange_020de13c
extern "C" ARM int IsLoadingSlimeOrange_020de13c(unsigned char* slime) {
    return slime[0x24] & 0x2;
}
