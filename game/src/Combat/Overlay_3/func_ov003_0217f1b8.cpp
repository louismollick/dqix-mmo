#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/Brightness.h"

extern "C" void FreeInnReceptionTask_ov003_0217f118(void* task);
extern "C" void EnablePlayerControl_020397c0(void* object);
extern "C" int GetFollowCamera_020100f8(char* gameState);
extern "C" void EnableCameraTurning_020a27ac(void* camera);
extern "C" void ClearCameraFlags_020a28b0(unsigned char* camera, int flags);

// USA: func_ov003_0217f1b8
extern "C" ARM void func_ov003_0217f1b8(unsigned char* arg0) {
    GameState* var0 = GameState::GetInstance();
    unsigned int* var1 = (unsigned int*)((int)GetGameResources());
    FreeInnReceptionTask_ov003_0217f118(arg0);
    EnablePlayerControl_020397c0(var0->GetUnknownGameObject());
    int var2 = GetFollowCamera_020100f8((char*)var0);
    EnableCameraTurning_020a27ac((void*)var2);
    ClearCameraFlags_020a28b0((unsigned char*)var2, 2);
    ClearFlags04((GameResources*)var1, 0xc0);
    arg0[1] = 1;
}
