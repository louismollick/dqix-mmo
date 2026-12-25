#include <globaldefs.h>

// USA: SetCameraEnemyLineupWidth_ov000_0216f718
extern "C" ARM void SetCameraEnemyLineupWidth_ov000_0216f718(void* camera, int lineupWidth) {
    *(int*)((char*)camera + 0x230) = lineupWidth;
}
