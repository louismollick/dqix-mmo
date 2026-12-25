#include <globaldefs.h>
struct BattleJoinRecord_0207d7f4 { unsigned short unknown_0_; unsigned short battleZoneId_2_; unsigned int unknown_4_; unsigned int unknown_8_; };
// USA: FindBattleJoinRecord_0207d9bc
extern "C" ARM struct BattleJoinRecord_0207d7f4* FindBattleJoinRecord_0207d9bc(struct BattleJoinRecord_0207d7f4 *battleJoinTable, unsigned short battleId) {
    int i;
    for (i = 0; i < 4; i++) {
        if (battleJoinTable[i].unknown_0_ == battleId) return &battleJoinTable[i];
    }
    return NULL;
}
