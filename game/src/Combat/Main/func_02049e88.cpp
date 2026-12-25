#include <globaldefs.h>

extern "C" void PlaceCombatantOnCell_02048cf0(void* combatant, int isCurrentCellKept);

struct Struct_02049e88_2 {
    unsigned char unknown_0_[0x20];
    unsigned int flags_20_;
};
struct Struct_02049e88 {
    unsigned char unknown_0_[0x13c];
    struct Struct_02049e88_2* pBattleState_13c_;
};

// USA: PlaceCombatantOnCellInstantly_02049e88
extern "C" ARM void PlaceCombatantOnCellInstantly_02049e88(struct Struct_02049e88* combatant) {
    if (combatant->pBattleState_13c_ == NULL) return;
    combatant->pBattleState_13c_->flags_20_ &= ~0x3;
    combatant->pBattleState_13c_->flags_20_ |= 0x20;
    PlaceCombatantOnCell_02048cf0(combatant, 0);
}
