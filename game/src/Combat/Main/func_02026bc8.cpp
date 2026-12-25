#include <globaldefs.h>

// USA: InvalidatePartyMapIcon_02026bc8
extern "C" ARM void InvalidatePartyMapIcon_02026bc8(unsigned char* subScreenDisplay, int memberIndex) {
#if defined(jpn)
    subScreenDisplay[0x9ca] |= 1 << memberIndex;
#else
    subScreenDisplay[0xA96] |= 1 << memberIndex;
#endif
}
