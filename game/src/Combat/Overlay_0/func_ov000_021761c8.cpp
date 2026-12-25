#include <globaldefs.h>

struct Struct_ov000_021761c8 {
#if defined(jpn)
    char unknown1_0_[0xf54];
#else
    char unknown_0_[0xd1c];
#endif
    int enemyTargetGroupIndices_d1c_[8];
};

// USA: GetEnemyTargetGroupIndex_ov000_021761c8
extern "C" ARM int GetEnemyTargetGroupIndex_ov000_021761c8(char* battleUI, int enemyTargetSlot) {
    if (enemyTargetSlot < 0 || enemyTargetSlot >= 8) enemyTargetSlot = 0;
    return ((struct Struct_ov000_021761c8*)(battleUI + 0x1000))->enemyTargetGroupIndices_d1c_[enemyTargetSlot];
}
