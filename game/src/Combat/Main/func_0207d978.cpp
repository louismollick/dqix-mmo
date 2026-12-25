#include <globaldefs.h>

struct BattleJoinRecord_0207d7f4 { unsigned short unknown_0_; unsigned short battleZoneId_2_; unsigned int unknown_4_; unsigned int unknown_8_; };
extern "C" struct BattleJoinRecord_0207d7f4* FindBattleJoinRecord_0207d9bc(struct BattleJoinRecord_0207d7f4* battleJoinTable, unsigned short battleId);

// USA: IsBattleJoinRecordComplete_0207d978
extern "C" ARM int IsBattleJoinRecordComplete_0207d978(struct BattleJoinRecord_0207d7f4* battleJoinTable, unsigned short battleId) {
    struct BattleJoinRecord_0207d7f4* record = FindBattleJoinRecord_0207d9bc(battleJoinTable, battleId);
    int i;
    if (record == NULL) return 0;
    for (i = 0; i < 4; i++) {
        signed char* recordBytes = (signed char*)record + i;
        if (recordBytes[8] < 0) return 0;
    }
    return 1;
}
