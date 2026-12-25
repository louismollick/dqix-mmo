#include <globaldefs.h>

extern char data_020fdccc;

// USA: MarkPartyMemberStatsChanged_02026f20
extern "C" ARM void MarkPartyMemberStatsChanged_02026f20(int subScreenDisplay, int memberIndex) {
    (&data_020fdccc)[memberIndex << 5] = 1;
}
