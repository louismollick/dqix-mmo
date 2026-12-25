#include <globaldefs.h>
#include "GameState/BattleRecordSnapshot.h"

extern "C" void SetScriptRefInt_ov017_021d6134(void*, int);

// USA: SetScriptRefToBattleCount_ov023_021e9d94
extern "C" ARM int SetScriptRefToBattleCount_ov023_021e9d94(void* scriptRef) {
    BattleRecords_02061c04 records;
    GetBattleRecords_020ac4c0(&records);
    SetScriptRefInt_ov017_021d6134(scriptRef, records.battleCount_3c_0_);
    return 1;
}
