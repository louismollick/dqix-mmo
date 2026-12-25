#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_ov025_021e56e8 {
    char unknown_0_[8];
    unsigned char selector_8_;
    unsigned char scaleMode_9_;
    char unknown_a_[2];
    int scale_c_;
};

extern "C" int CollectObjectIndicesBySelector_ov000_021820bc(void* battle, int action, int selector, int indices);
extern "C" void func_ov025_021e4448(int* arg0, int arg1, int arg2, int arg3);
extern "C" void* GetBattleScene_ov000_02160130(void);
extern "C" void* GetBattleCamera_ov000_02160f14(void* battleScene);
extern "C" int GetCameraDistance_0202e800(void* camera);

extern Vector3fix gInitialObjectScale_ov025_021eef24;

// USA: RunBACTSetObjectScaleCommand_ov025_021e56e8
extern "C" ARM int RunBACTSetObjectScaleCommand_ov025_021e56e8(struct Struct_ov025_021e56e8* command, int action, int motionQueue, void* battle) {
    GameState* gameState = GameState::GetInstance();
    int objectIndices[8];
    int objectCount = CollectObjectIndicesBySelector_ov000_021820bc(battle, action, command->selector_8_, (int)objectIndices);
    Vector3fix scale = gInitialObjectScale_ov025_021eef24;
    if (command->scaleMode_9_ == 0) {
        func_ov025_021e4448((int*)&scale, 0x10a, 0x10a, 0x10a);
    } else if (command->scaleMode_9_ == 2) {
        void* camera = GetBattleCamera_ov000_02160f14(GetBattleScene_ov000_02160130());
        float nearScale = 0.065f;
        float farScale = 0.08f;
        float nearDistance = 6.5f;
        float farDistance = 7.0f;
        float cameraDistance = GetCameraDistance_0202e800(camera) / 4096.0f;
        float distanceScale = cameraDistance * ((farScale - nearScale) / (farDistance - nearDistance)) + (farDistance * nearScale - nearDistance * farScale) / (farDistance - nearDistance);
        if (distanceScale < 0.065f) {
            distanceScale = 0.065f;
        }
        int axisScale = 4096.0f * distanceScale;
        func_ov025_021e4448((int*)&scale, axisScale, axisScale, axisScale);
    } else if (command->scaleMode_9_ == 3) {
        func_ov025_021e4448((int*)&scale, command->scale_c_, command->scale_c_, command->scale_c_);
    }
    for (int i = 0; i < objectCount; i++) {
        GameObject* object = gameState->GetGameObjectByIndex(objectIndices[0]);
        if (object != NULL) {
            object->obj3D_.SetScale(&scale);
        }
    }
    return 1;
}
