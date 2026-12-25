#include <globaldefs.h>

// USA: GetEnemyLineupWidthScale_ov000_021681f8
extern "C" ARM int GetEnemyLineupWidthScale_ov000_021681f8(int monsterId, int enemyCount) {
    if (enemyCount > 1) {
        if (monsterId == 0xbd || monsterId == 0xbe || monsterId == 0xbf || monsterId == 0x110 || monsterId == 0x155) {
            return 0xb33;
        }
    }
    return 0x1000;
}
