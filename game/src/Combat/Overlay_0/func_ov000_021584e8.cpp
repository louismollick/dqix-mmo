#include <globaldefs.h>
#include "GameState/GameState.h"

struct ActionResult_ov000_021584e8;

extern "C" void AddActionResultMessage_ov000_0215a88c(void* battle, void* result, int messageId);
extern "C" void AppendActorResult_ov000_0215fe84(void* actor, void* result, int listIndex);
extern "C" void SetActionResultFlag_ov000_02159eac(void* battle, void* flags, int flagIndex);
extern "C" void SetActionResult_ov000_0215ccbc(
    void* battle, struct ActionResult_ov000_021584e8* result, GameObject* combatant, short amount, short currHP, short currMP,
    unsigned long long flags, unsigned char isCriticalHit);

static inline short inline_ov000_021584e8(ModifiableCombatStats* arg0) { return arg0->primaryStats.currHP; }
static inline short inline_ov000_021584e8_2(ModifiableCombatStats* arg0) { return arg0->primaryStats.currMP; }

// USA: AddCombatantMessageResult_ov000_021584e8
extern "C" ARM void AddCombatantMessageResult_ov000_021584e8(void* battle, struct ActionResult_ov000_021584e8* result, GameObject* combatant,
                                        void* actor, int messageId, unsigned char flagIndex) {
    AddActionResultMessage_ov000_0215a88c(battle, result, (unsigned short)messageId);
    AppendActorResult_ov000_0215fe84(actor, result, 1);
    ((unsigned char*)battle)[0x8e02]++;
    unsigned long long flags = 0;
    SetActionResultFlag_ov000_02159eac(battle, &flags, flagIndex);
    SetActionResult_ov000_0215ccbc(
        battle, result, combatant, 0, inline_ov000_021584e8(combatant->currentStats_), inline_ov000_021584e8_2(combatant->currentStats_), flags, 0);
}
