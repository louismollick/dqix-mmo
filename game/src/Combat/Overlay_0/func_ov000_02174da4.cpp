#include <globaldefs.h>
#include "std_library_functions.h"

extern int gPartyCommandMenuOrder_ov000_021833e8;

// USA: CopyPartyCommandMenuOrder_ov000_02174da4
extern "C" ARM void* CopyPartyCommandMenuOrder_ov000_02174da4(int battleUI, void* commandOrder) {
    return memcpy(commandOrder, &gPartyCommandMenuOrder_ov000_021833e8, 0x10);
}
