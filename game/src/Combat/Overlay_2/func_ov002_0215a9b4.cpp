#include <globaldefs.h>

// USA: GetPartyTrickListId_ov002_0215a9b4
extern "C" ARM int GetPartyTrickListId_ov002_0215a9b4(void* menu, short listIndex) {
    short trickListId = (short)(listIndex + 1);
    if (trickListId == 0x20) {
        return 0;
    }
    return trickListId;
}
