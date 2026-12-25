#include <globaldefs.h>

// USA: GetPartyLeaderObjectIndex_02039888
extern "C" ARM int GetPartyLeaderObjectIndex_02039888(void* object) {
    return *(signed char*)((char*)object + 0x1ca);
}
