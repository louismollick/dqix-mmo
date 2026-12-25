#include <globaldefs.h>
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "GameState/GameState.h"

struct Struct_ov024_021de124;
extern "C" int IsConfused_ov024_021de25c(struct Struct_ov024_021de124* combatant);
extern "C" unsigned short SelectPartyOrEnemyMessage_ov024_021da644(int combatantIndex, int partyMessageId, int enemyMessageId);

struct Struct_ov024_021dd828 { char unknown_0_[0x10]; int pBattle_10_; };

// USA: SelectConfusionMessage_ov024_021e9320
extern "C" ARM int SelectConfusionMessage_ov024_021e9320(struct Struct_ov024_021dd828* actionRunner, int targetIndex, int isApplied) {
    GameObject* target = GetCombatantByID(actionRunner->pBattle_10_, targetIndex);
    if (!target) return 0;
    int isAlreadyConfused = IsConfused_ov024_021de25c((struct Struct_ov024_021de124*)target);
    if (isApplied != 0) {
        if (isAlreadyConfused) {
            return SelectPartyOrEnemyMessage_ov024_021da644(targetIndex, 0x83, 0x84);
        }
        return SelectPartyOrEnemyMessage_ov024_021da644(targetIndex, 0x81, 0x82);
    }
    if (isAlreadyConfused) return 0x85;
    #if defined(jpn)
        return 0x1b;
#else
        return SelectPartyOrEnemyMessage_ov024_021da644(targetIndex, 0x26d, 0x1b);
#endif
}
