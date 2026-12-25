#include <globaldefs.h>
#include "World/Object3D.h"

struct Struct_020489e8;

struct Combatant_02049f50 {
    unsigned char unknown_0_[0x41];
    unsigned char unknown_41_;
    unsigned char unknown_42_[0x13c - 0x42];
    unsigned char* pBattleState_13c_;
};

#pragma optimize_for_size off
// USA: FadeCombatantAlpha_02049f50
extern "C" ARM void FadeCombatantAlpha_02049f50(struct Combatant_02049f50* combatant, int alpha, int duration) {
    if (duration <= 0) {
        combatant->unknown_41_ = (combatant->unknown_41_ & ~0x1f) | ((unsigned char)alpha & 0x1f);
    }
    if (combatant->pBattleState_13c_ == NULL) return;
    int ownAlpha = ((Object3D*)((struct Struct_020489e8*)combatant))->GetOwnAlpha();
    float startAlpha = (float)ownAlpha;
    ((AlphaTween*)((unsigned short*)(combatant->pBattleState_13c_ + 0x60)))->SetCurrentValue(startAlpha);
    ((AlphaTween*)(combatant->pBattleState_13c_ + 0x60))->ConfigureTween(alpha, duration);
}
