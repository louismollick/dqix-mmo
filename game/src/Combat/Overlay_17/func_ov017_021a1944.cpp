#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" void* GetBattleJoinTable_0207d78c(void);
struct BattleJoinRecord_0207d7f4;
extern "C" struct BattleJoinRecord_0207d7f4* FindBattleJoinRecord_0207d9bc(struct BattleJoinRecord_0207d7f4* battleJoinTable, unsigned short battleId);

extern unsigned char data_ov017_021d7654[4];

// USA: AllocateFieldMonsterId_ov017_021a1944
extern "C" ARM unsigned short AllocateFieldMonsterId_ov017_021a1944(void) {
    GameState* gameState = GameState::GetInstance();
    void* battleJoinTable = GetBattleJoinTable_0207d78c();
    int i, j;
retry:
    if (*(unsigned short*)(data_ov017_021d7654) > 0x7ff7) {
        *(unsigned short*)(data_ov017_021d7654) = 1;
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 0xc; j++) {
            GameObject* monster = gameState->GetMaybeFieldMonsterByIndex(i * 0xc + 0x70 + j);
            if (monster != NULL) {
                unsigned short usedFieldMonsterId = *(unsigned short*)((char*)monster + 0x16a);
                if (*(unsigned short*)(data_ov017_021d7654) == usedFieldMonsterId) {
                    *(unsigned short*)(data_ov017_021d7654) = *(unsigned short*)(data_ov017_021d7654) + 1;
                    goto retry;
                }
            }
        }
    }
    if (FindBattleJoinRecord_0207d9bc((struct BattleJoinRecord_0207d7f4*)battleJoinTable, *(unsigned short*)(data_ov017_021d7654)) != NULL) {
        *(unsigned short*)(data_ov017_021d7654) = *(unsigned short*)(data_ov017_021d7654) + 1;
        goto retry;
    }
    unsigned short fieldMonsterId = *(unsigned short*)(data_ov017_021d7654);
    *(unsigned short*)(data_ov017_021d7654) = fieldMonsterId + 1;
    return fieldMonsterId;
}
