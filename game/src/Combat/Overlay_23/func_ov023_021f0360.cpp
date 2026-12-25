#include <globaldefs.h>

static const int kCount=0x2788, kStride=0x99c;

// USA: FindBattleEndMemberRecord_ov023_021f0360
extern "C" ARM void* FindBattleEndMemberRecord_ov023_021f0360(void* phaseState, int partyMemberIndex) {
    unsigned char* record = (unsigned char*)phaseState + 0x118;
    int i;
    for (i = 0; i < *((unsigned char*)phaseState + kCount); i++) {
        if (*record == partyMemberIndex) {
            return record;
        }
        record += kStride;
    }
    return 0;
}
