#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Combat/Overlay_0/GetCombatantByID.h"

extern "C" int IsAsleep_020882f8(unsigned char* currentStats);
extern "C" unsigned short SelectPartyOrEnemyMessage_ov024_021da644(int combatantIndex, int partyMessageId, int enemyMessageId);

struct Struct_ov024_021dbd84_6 {
    char unknown_0_[0x10];
    int pBattle_10_;
};

// USA: SelectSleepMessage_ov024_021e929c
extern "C" ARM int SelectSleepMessage_ov024_021e929c(struct Struct_ov024_021dbd84_6* actionRunner, int targetIndex, int isApplied) {
    GameObject* target = GetCombatantByID(actionRunner->pBattle_10_, targetIndex);
    if (target == NULL) {
        return 0;
    }
    int isAlreadyAsleep = IsAsleep_020882f8((unsigned char*)target->currentStats_);
    if (isApplied != 0) {
        if (isAlreadyAsleep != 0) {
            return SelectPartyOrEnemyMessage_ov024_021da644(targetIndex, 0x42, 0x42 + 0x13c);
        }
        return SelectPartyOrEnemyMessage_ov024_021da644(targetIndex, 0x41, 0x92);
    }
    if (isAlreadyAsleep != 0) {
        return 0x43;
    }
    #if defined(jpn)
        return 0x1b;
#else
        return SelectPartyOrEnemyMessage_ov024_021da644(targetIndex, 0x26d, 0x1b);
#endif
}
