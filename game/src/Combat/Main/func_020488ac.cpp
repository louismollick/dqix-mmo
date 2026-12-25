#include <globaldefs.h>

// USA: SetEnemyHasNewRageTarget_020488ac
extern "C" ARM void SetEnemyHasNewRageTarget_020488ac(unsigned char* enemy, int hasNewRageTarget) {
    enemy[0x17f] = hasNewRageTarget != 0;
    if (hasNewRageTarget) {
        enemy[0x180] = 0;
    }
}
