#include <globaldefs.h>

struct Struct_ov000_021761ec {
    char unknown_0_[0xd3c];
    int enemyCombatantIndices_d3c_[8];
};

// USA: GetEnemyTargetCombatantIndex_ov000_021761ec
extern "C" ARM int GetEnemyTargetCombatantIndex_ov000_021761ec(char* battleUI, int enemyTargetSlot) {
    if (enemyTargetSlot < 0 || enemyTargetSlot >= 8) enemyTargetSlot = 0;
    return ((struct Struct_ov000_021761ec*)(battleUI + 0x1000))->enemyCombatantIndices_d3c_[enemyTargetSlot];
}
