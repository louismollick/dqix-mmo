#include <globaldefs.h>
#include "GameState/BattleRecordSnapshot.h"

extern "C" void SetScriptRefInt_ov017_021d6134(void* value, int number);

// USA: SetScriptRefToBattleVictoryCount_ov023_021e9dc8
extern "C" ARM int SetScriptRefToBattleVictoryCount_ov023_021e9dc8(void* scriptRef) {
    BattleRecords_02061c04 records;
    GetBattleRecords_020ac4c0(&records);
    SetScriptRefInt_ov017_021d6134(scriptRef, records.battleVictoryCount_8_0_);
    return 1;
}
