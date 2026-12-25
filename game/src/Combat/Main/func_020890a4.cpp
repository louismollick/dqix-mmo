#include <globaldefs.h>

// USA: ClearSoulAsylum_020890a4
extern "C" ARM void ClearSoulAsylum_020890a4(unsigned char* stats) {
    ((int*)stats)[6] &= ~0x40;
    stats[0x7a] = 0;
    stats[0x9d] = 0;
}
