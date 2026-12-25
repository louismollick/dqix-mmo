#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" int func_020100cc(char* arg0);
struct Struct_0204a120_2;
extern "C" void InitKeyControlledCamera_020a2cf0(struct Struct_0204a120_2* camera);
struct KeyControlledCamera_020a3568;
extern "C" void SetKeyControlledCameraMode_020a3568(struct KeyControlledCamera_020a3568* camera, int mode);
extern "C" void GetCameraOrbit_0202e7d4(unsigned char* camera, int* yaw, int* height, int* distance);
extern "C" void SetCameraOrbit_0202e5d8(void* camera, int angle, int height, int distance);

// USA: ResetCharaViewerCamera_ov015_02192544
extern "C" ARM void ResetCharaViewerCamera_ov015_02192544(void) {
    GameState* gameState = GameState::GetInstance();
    if (gameState == 0) {
        return;
    }
    int camera = func_020100cc((char*)gameState);
    if (camera == 0) {
        return;
    }
    InitKeyControlledCamera_020a2cf0((struct Struct_0204a120_2*)camera);
    SetKeyControlledCameraMode_020a3568((struct KeyControlledCamera_020a3568*)camera, 2);
    int yaw, height, distance;
    GetCameraOrbit_0202e7d4((unsigned char*)camera, &yaw, &height, &distance);
    SetCameraOrbit_0202e5d8((void*)camera, yaw, 0x13d7, distance);
}
