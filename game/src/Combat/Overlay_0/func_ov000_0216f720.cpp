#include <globaldefs.h>

// USA: SetCameraEnemyLineupHeight_ov000_0216f720
extern "C" ARM void SetCameraEnemyLineupHeight_ov000_0216f720(void* camera, int lineupHeight) {
    *(int*)((char*)camera + 0x234) = lineupHeight;
}
