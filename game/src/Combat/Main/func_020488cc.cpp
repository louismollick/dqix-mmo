#include <globaldefs.h>

// USA: SetEnemyRageSubsided_020488cc
extern "C" ARM void SetEnemyRageSubsided_020488cc(unsigned char* enemy, int hasRageSubsided) {
    enemy[0x180] = hasRageSubsided != 0;
    if (hasRageSubsided) {
        enemy[0x17f] = 0;
    }
}
