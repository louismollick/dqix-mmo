#include <globaldefs.h>

// USA: SetZoneFlag_0201bf98
extern "C" ARM void SetZoneFlag_0201bf98(unsigned char* zone, int flagIndex, int isSet) {
    if (isSet) {
#if defined(jpn)
        zone[0x2784] |= (1 << flagIndex);
#else
        zone[0x2744] |= (1 << flagIndex);
#endif
    } else {
#if defined(jpn)
        zone[0x2784] &= ~(1 << flagIndex);
#else
        zone[0x2744] &= ~(1 << flagIndex);
#endif
    }
}
