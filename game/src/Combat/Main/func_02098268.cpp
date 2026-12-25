#include <globaldefs.h>

// USA: IsGuestNPCId_02098268
extern "C" ARM int IsGuestNPCId_02098268(int questersRest, int npcId) {
    if (npcId >= 1 && npcId <= 0x3f) {
        return 1;
    }
    return 0;
}
