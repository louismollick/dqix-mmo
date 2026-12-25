#include <globaldefs.h>

#if defined(jpn)
static const int kCount=0x2498, kStride=0x8e0;
#else
static const int kCount=0x2788, kStride=0x99c;
#endif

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
