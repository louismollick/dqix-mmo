#include <globaldefs.h>

// USA: SetBattleRecordsState_ov008_02184a3c
extern "C" ARM void SetBattleRecordsState_ov008_02184a3c(char* battleRecords, unsigned char state) {
    battleRecords[0xb10] = state;
    battleRecords[0xb11] = 0;
}
