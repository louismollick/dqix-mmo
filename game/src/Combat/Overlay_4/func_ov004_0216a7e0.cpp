#include <globaldefs.h>

extern "C" void SendBattleRecordsRequest_ov017_021d1014(int recipientIndex, int isForStoredRecords, int isPlayerIdRequested);

// USA: func_ov004_0216a7e0
extern "C" ARM int func_ov004_0216a7e0(void) {
    SendBattleRecordsRequest_ov017_021d1014(-1, 1, 0);
    return 0;
}
