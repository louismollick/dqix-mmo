#include <globaldefs.h>
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "GameState/GameState.h"

struct Struct_ov024_021da670_7;
extern "C" int IsParalysed_ov024_021da9b0(struct Struct_ov024_021da670_7* combatant);
extern "C" unsigned short SelectPartyOrEnemyMessage_ov024_021da644(int combatantIndex, int partyMessageId, int enemyMessageId);

struct Struct_ov024_021ddc80_4 { char unknown_0_[0x10]; int pBattle_10_; };

// USA: SelectParalysisMessage_ov024_021e9464
extern "C" ARM int SelectParalysisMessage_ov024_021e9464(struct Struct_ov024_021ddc80_4* actionRunner, int targetIndex, int isApplied) {
    GameObject* target = GetCombatantByID(actionRunner->pBattle_10_, targetIndex);
    if (!target) return 0;
    int isAlreadyParalysed = IsParalysed_ov024_021da9b0((struct Struct_ov024_021da670_7*)target);
    if (isApplied != 0) {
        return isAlreadyParalysed ? 0x6e : 0x1e;
    }
    if (isAlreadyParalysed) return 0x6f;
#if defined(jpn)
    return 0x1b;
#else
    return SelectPartyOrEnemyMessage_ov024_021da644(targetIndex, 0x26d, 0x1b);
#endif
}
