#include <globaldefs.h>

// USA: InvalidatePartyMapIcon_02026bc8
extern "C" ARM void InvalidatePartyMapIcon_02026bc8(unsigned char* subScreenDisplay, int memberIndex) {
    subScreenDisplay[0xA96] |= 1 << memberIndex;
}
