#include <globaldefs.h>

extern "C" void UpdateBattleCameraFromAnchor_ov000_0216d560(void* camera, int objectIndex);
extern "C" void UpdateCamera_0202e0a4(void* camera);

// USA: UpdateAnchoredBattleCamera_ov000_0216d50c
extern "C" ARM void UpdateAnchoredBattleCamera_ov000_0216d50c(void* camera) {
    int anchorObjectIndex = *(int*)((char*)camera + 0x224);
    if (anchorObjectIndex >= 0) {
        UpdateBattleCameraFromAnchor_ov000_0216d560(camera, anchorObjectIndex);
    }
    UpdateCamera_0202e0a4(camera);
}
