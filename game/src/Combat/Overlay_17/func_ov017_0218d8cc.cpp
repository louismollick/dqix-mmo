#include <globaldefs.h>
#include "host.h"
#include "GameState/Field3b0.h"
#include "GameState/GameState.h"
#include "NitroSDK/Matrix.h"
#include "Input/Input.h"


extern "C" int GetCameraYaw_0202e7f0(void*);
int fix32ReduceAngle0To2Pi(int);
extern "C" void func_020968a4(unsigned char* arg0, int* arg1);

struct Struct_ov017_0218d8cc {
    int unknown_0_;
    Vector3fix eye_4_;
};

struct Struct_ov017_0218d8cc_2 {
    char unknown_0_[0x224];
    unsigned char isTouchActive_224_;
};

struct Struct_ov017_0218d8cc_3 {
    char unknown1_0_[0x4328];
    Struct_ov017_0218d8cc_2* pArrowSprites_4328_;
    char unknown_432c_[0x4438 - 0x432c];
    Vector3fix inputDirection_4438_;
};

// USA: UpdateInputDirection_ov017_0218d8cc
extern "C" ARM void UpdateInputDirection_ov017_0218d8cc(Struct_ov017_0218d8cc_3* gameResources) {
    GameState* gameState = GameState::GetInstance();
    GameObject* currentLeader = gameState->GetUnknownGameObject();
    Struct_ov017_0218d8cc* camera = (Struct_ov017_0218d8cc*)func_020100bc(gameState);
    if (currentLeader == 0 || camera == 0) {
        return;
    }

    Vector3fix fromCamera;
    Vector3fix_Subtract(&currentLeader->obj3D_.position_, &camera->eye_4_, &fromCamera);

    Vector3fix forward;
    forward.x = fromCamera.x;
    forward.y = 0;
    forward.z = fromCamera.z;
    Vector3fix backward;
    backward.x = -fromCamera.x;
    backward.y = 0;
    backward.z = -fromCamera.z;
    Vector3fix left;
    left.x = fromCamera.z;
    left.y = 0;
    left.z = -fromCamera.x;
    Vector3fix right;
    right.x = -fromCamera.z;
    right.y = 0;
    right.z = fromCamera.x;

    gameResources->inputDirection_4438_.x = 0;
    gameResources->inputDirection_4438_.y = 0;
    gameResources->inputDirection_4438_.z = 0;

    if (g_keyManager.TestKeysHeld(0x40)) {
        Vector3fix_Add(&gameResources->inputDirection_4438_, &forward, &gameResources->inputDirection_4438_);
    } else if (g_keyManager.TestKeysHeld(0x80)) {
        Vector3fix_Add(&gameResources->inputDirection_4438_, &backward, &gameResources->inputDirection_4438_);
    }

    if (g_keyManager.TestKeysHeld(0x20)) {
        Vector3fix_Add(&gameResources->inputDirection_4438_, &left, &gameResources->inputDirection_4438_);
    } else if (g_keyManager.TestKeysHeld(0x10)) {
        Vector3fix_Add(&gameResources->inputDirection_4438_, &right, &gameResources->inputDirection_4438_);
    }

    // Door and NPC approach tests read this vector independently of facing.
    if (gInput.stick && g_keyManager.TestKeysHeld(0xf0)) {
        int angle = fix32ReduceAngle0To2Pi(gInput.stick - 1 + GetCameraYaw_0202e7f0(camera));
        gameResources->inputDirection_4438_.x = fix32sin(angle);
        gameResources->inputDirection_4438_.z = fix32cos(angle);
    } else if (gameResources->pArrowSprites_4328_->isTouchActive_224_) {
        func_020968a4((unsigned char*)gameResources->pArrowSprites_4328_, &gameResources->inputDirection_4438_.x);
    }
    Vector3fix_Normalize(&gameResources->inputDirection_4438_, &gameResources->inputDirection_4438_);
}
