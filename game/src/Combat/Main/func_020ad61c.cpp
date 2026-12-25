#include <globaldefs.h>
#include "GameState/Field3b0.h"
#include <GameState/GameState.h>
#include <Graphics/Vector.h>
#include <Resource/GameResources.h>
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"
#include "Input/Input.h"
#include "NitroSDK/Matrix.h"

#if defined(jpn)
#define func_0202ec84 func_0202e7f4
#endif

#if defined(jpn)
#define func_020100bc func_0200ff18
#endif

#if defined(jpn)
enum { Enum_020ad61c_10168 = 0x27f8, Enum_020ad61c_10180 = 0x2804 };
#else
enum { Enum_020ad61c_10168 = 0x27b8, Enum_020ad61c_10180 = 0x27c4 };
#endif

struct Struct_020ad61c_3 {
    Object3D obj3D_0_;
    short unknown_ac_;
    short targetFacing_ae_;
    unsigned char unknown_b0_[0x80];
    int wrapFlags_130_;
    unsigned char unknown_134_[8];
    int flightPhase_13c_;
    int climbCount_140_;
    int moveSpeed_144_;
    int turnSpeed_148_;
    unsigned short swayAngle_14c_;
    unsigned short unknown_14e_;
    int swayOffset_150_;
    unsigned char unknown_154_[16];
    Vector3i middlePosition_164_;
    int unknown_170_;
    Vector3i rearPosition_174_;
    int unknown_180_;
};
struct QueueNode_02015438;
struct Struct_ov017_021d82fc_5 {
    unsigned char unknown_0_[13];
    unsigned char flags_d_;
};
struct Struct_02015ef4 {
    unsigned int unknown_0_[3];
};
struct Struct_020ad61c;
struct Struct_020ad61c_2;
extern "C" Zone3D* GetZone3D_02012fe4(void);
extern "C" void UpdateGameObject_020332ac(Struct_020ad61c_3*);
extern "C" void func_020adda4(Struct_020ad61c_3*);
extern "C" void func_020adaac(Struct_020ad61c_3*);
extern "C" void func_020ae398(Struct_020ad61c*);
extern "C" void func_020ae3f4(Struct_020ad61c_2*);
extern "C" int GetQueueHeadType_02046b24(QueueNode_02015438**);
extern "C" void EnablePlayerControl_020397c0(void*);
extern "C" int func_0202ec84(void*, Struct_02015ef4*, int*, int*);
extern "C" int GetGroundHeight_02018fbc(Zone3D*, Struct_02015ef4*);
extern "C" int IsQueueEmpty_02046b08(void**);
extern "C" void func_ov017_021a72f4(GameResources*, int);
extern Struct_ov017_021d82fc_5 data_ov017_021d82fc;

// USA: UpdateStarflight_020ad61c
extern "C" ARM void UpdateStarflight_020ad61c(Struct_020ad61c_3* starflight) {
    Zone3D* zone;
    int touchX;
    int touchY;
    GameState* gameState = GameState::GetInstance();
    zone = GetZone3D_02012fe4();
    int moveSpeed = starflight->moveSpeed_144_;
    int turnSpeed = starflight->turnSpeed_148_;
    UpdateGameObject_020332ac(starflight);
    func_020adda4(starflight);
    switch (starflight->flightPhase_13c_) {
    case 0:
        func_020adaac(starflight);
        *(Vector3i*)((char*)zone + Enum_020ad61c_10168) = starflight->obj3D_0_.position_;
        *(int*)((char*)zone + Enum_020ad61c_10180) = starflight->targetFacing_ae_;
        starflight->climbCount_140_ = 0;
        break;
    case 1:
        func_020ae398((Struct_020ad61c*)starflight);
        break;
    case 2:
        func_020ae3f4((Struct_020ad61c_2*)starflight);
        break;
    }
    starflight->moveSpeed_144_ = moveSpeed;
    starflight->turnSpeed_148_ = turnSpeed;
    starflight->swayAngle_14c_ += gameState->GetTickCount() * 364;
    starflight->swayOffset_150_ = g_fixSinCosTable[(starflight->swayAngle_14c_ >> 4) * 2 + 1] >> 4;
    if (zone->currentZoneID_ != 10100) return;
    Vector3i position;
    position = starflight->obj3D_0_.position_;
    starflight->wrapFlags_130_ = 0;
    if (position.x >= 0x90000) {
        starflight->wrapFlags_130_ |= 1;
        position.x -= 0x120000;
        starflight->middlePosition_164_.x -= 0x120000;
        starflight->rearPosition_174_.x -= 0x120000;
    } else if (position.x < -0x90000) {
        starflight->wrapFlags_130_ |= 2;
        position.x += 0x120000;
        starflight->middlePosition_164_.x += 0x120000;
        starflight->rearPosition_174_.x += 0x120000;
    }
    if (position.z >= 0x70000) {
        starflight->wrapFlags_130_ |= 4;
        position.z -= 0xe0000;
        starflight->middlePosition_164_.z -= 0xe0000;
        starflight->rearPosition_174_.z -= 0xe0000;
    } else if (position.z < -0x70000) {
        starflight->wrapFlags_130_ |= 8;
        position.z += 0xe0000;
        starflight->middlePosition_164_.z += 0xe0000;
        starflight->rearPosition_174_.z += 0xe0000;
    }
    starflight->obj3D_0_.position_ = position;
    GameResources* gameResources = GetGameResources();
    void* camera;
    int isGroundTouched;
    QueueNode_02015438** taskQueue = (QueueNode_02015438**)gameResources->unknown_ptr_array_36fc[0];
    GameObject* currentLeader = gameState->GetUnknownGameObject();
    if (currentLeader && GetQueueHeadType_02046b24(taskQueue) != 3) {
        currentLeader->obj3D_.position_ = starflight->obj3D_0_.position_;
        EnablePlayerControl_020397c0(currentLeader);
    }
    camera = func_020100bc(gameState);
    int isStarflightTouched = 0;
    isGroundTouched = 0;
    int screenXs[3];
    int screenYs[3];
    Struct_02015ef4 carPositions[3] = {};
    carPositions[0] = *(Struct_02015ef4*)&starflight->obj3D_0_.position_;
    carPositions[1] = *(Struct_02015ef4*)&starflight->middlePosition_164_;
    carPositions[2] = *(Struct_02015ef4*)&starflight->rearPosition_174_;
    for (int i = 0; i < 3; i++) func_0202ec84(camera, &carPositions[i], &screenXs[i], &screenYs[i]);
    if (g_touchInput.released_ && (unsigned int)g_touchInput.prevTimeHeld_ < 10) {
        touchX = g_touchInput.prevX_;
        touchY = g_touchInput.prevY_;
    }
    for (int i = 0; i < 3; i++) {
        if (screenXs[i] - 16 < touchX && touchX < screenXs[i] + 16 &&
            screenYs[i] - 24 < touchY && touchY < screenYs[i] + 8) {
            isStarflightTouched = 1;
            break;
        }
    }
    if (!isStarflightTouched) {
        for (int i = 0; i < 3; i++) {
            carPositions[i].unknown_0_[1] = GetGroundHeight_02018fbc(zone, &carPositions[i]);
            func_0202ec84(camera, &carPositions[i], &screenXs[i], &screenYs[i]);
            if (screenXs[i] - 16 < touchX && touchX < screenXs[i] + 16 &&
                screenYs[i] - 24 < touchY && touchY < screenYs[i] + 8) {
                isGroundTouched = 1;
                break;
            }
        }
    }
    if (IsQueueEmpty_02046b08((void**)taskQueue) && starflight->flightPhase_13c_ == 0) {
        if (g_keyManager.TestKeysPressed(1) || isGroundTouched) {
            func_ov017_021a72f4(gameResources, 1);
        } else if (g_keyManager.TestKeysPressed(2) || isStarflightTouched) {
            func_ov017_021a72f4(gameResources, 0);
        } else if (g_keyManager.TestKeysPressed(256)) {
            if (!(data_ov017_021d82fc.flags_d_ & 16)) data_ov017_021d82fc.flags_d_ |= 16;
        }
    }
}
