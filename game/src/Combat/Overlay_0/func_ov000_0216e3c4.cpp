#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/Vector.h"
#include "Util/Random.h"

struct Struct_020a212c_2 {
    unsigned char unknown_0_[0x10];
    Vector3i target_10_;
    unsigned char unknown_1c_[0x200];
    Random* unknown_21c_;
    unsigned char baseOrbit_220_[0x18];
    int unknown_238_;
    unsigned char isTurningEnabled_23c_[0x3c];
    unsigned char isCombatantFadeEnabled_278_;
};
struct Struct_ov000_0216e3c4 {
    Object3D obj3D_0_;
    unsigned char unknown_ac_[0x16];
    unsigned char unknown_c2_0_ : 4;
    unsigned char unknown_c2_4_ : 1;
};
struct Struct_ov000_0216d368 { int x_0_, unknown_4_, z_8_; };
struct Camera_0202e6a8;
extern "C" void ResetBattleCamera_ov000_0216d370(Struct_020a212c_2*, int, int, int);
extern "C" int CollectPartyCombatantIndices_ov000_0215e9fc(Random*, short*, int, int);
extern "C" void SetCameraOrbit_0202e5d8(Struct_020a212c_2*, int, int, int);
extern "C" Struct_ov000_0216e3c4* GetEnemyByIndex_0200fea4(GameState*, int);
extern "C" void SetCameraTarget_0202e5c8(unsigned char*, int, int, int);
extern "C" void func_ov000_0216d368(Struct_ov000_0216d368*, int, int, int);
extern "C" fix32_t func_020c3544(fix32_t arg0, fix32_t arg1);
extern "C" void SetCameraYaw_0202e6a8(Camera_0202e6a8*, int);

// USA: AimBattleCameraAtParty_ov000_0216e3c4
extern "C" ARM void AimBattleCameraAtParty_ov000_0216e3c4(Struct_020a212c_2* camera) {
    if (!camera->unknown_21c_) return;
    GameState* gameState = GameState::GetInstance();
    ResetBattleCamera_ov000_0216d370(camera, 1, 1, 1);
    GameObject* protagonist = gameState->GetProtagonist();
    int protagonistZoneId = -1;
    if (protagonist) protagonistZoneId = protagonist->obj3D_.GetField06();
    short partyIndices[4];
    int partyCount = CollectPartyCombatantIndices_ov000_0215e9fc(camera->unknown_21c_, partyIndices, 4, 0);
    Vector3i partyCenter = {};
    int averagedMemberCount = 0;
    for (int i = 0; i < partyCount; i++) {
        GameObject* member = gameState->GetGameObjectByIndex(partyIndices[i]);
        if (member && protagonistZoneId == member->obj3D_.GetField06()) {
            Vector3i memberPosition = member->obj3D_.position_;
            Vector3fix_Add(&partyCenter, &memberPosition, &partyCenter);
            averagedMemberCount++;
        }
    }
    if (averagedMemberCount > 0) {
        int inverseMemberCount = fix32_Divide(0x1000, averagedMemberCount << 12);
        Vector3fixMultiplyScalar(&partyCenter, inverseMemberCount, &partyCenter);
    }
    int distance = 0xc000 - Vector3fix_Length(&partyCenter);
    if (distance < 0x8000) {
        int centerScale = fix32_Divide(distance, 0x8000);
        Vector3fixMultiplyScalar(&partyCenter, centerScale, &partyCenter);
        distance = 0xc000;
    }
    int yaw = 0;
    partyCount = CollectPartyCombatantIndices_ov000_0215e9fc(camera->unknown_21c_, partyIndices, 4, 1);
    if (partyCount > 0) {
        int randomSlot = NextRandomMax(camera->unknown_21c_, partyCount);
        GameObject* facingMember = gameState->GetGameObjectByIndex(partyIndices[randomSlot]);
        if (facingMember) yaw = facingMember->obj3D_.rotation_.y;
    }
    yaw = fix32ReduceAngle0To2Pi(yaw - 0x648);
    SetCameraTarget_0202e5c8((unsigned char*)camera, partyCenter.x, 0x800, partyCenter.z);
    SetCameraOrbit_0202e5d8(camera, yaw, 0x1000, distance);
    int averagedEnemyCount = 0;
    camera->unknown_238_ = 14;
    camera->isCombatantFadeEnabled_278_ = 1;
    Struct_ov000_0216d368 enemyCenter;
    func_ov000_0216d368(&enemyCenter, 0, 0, 0);
    for (int i = 0; i < 8; i++) {
        Struct_ov000_0216e3c4* enemy = GetEnemyByIndex_0200fea4(gameState, i + 0xc0);
        if (enemy && enemy->unknown_c2_4_) {
            Vector3i enemyPosition;
            enemyPosition = enemy->obj3D_0_.position_;
            Vector3fix_Add(&enemyPosition, (Vector3i*)&enemyCenter, (Vector3i*)&enemyCenter);
            averagedEnemyCount++;
        }
    }
    if (averagedEnemyCount) {
        int inverseEnemyCount = fix32_Divide(0x1000, averagedEnemyCount << 12);
        Vector3fixMultiplyScalar((Vector3i*)&enemyCenter, inverseEnemyCount, (Vector3i*)&enemyCenter);
        Vector3i cameraTarget;
        cameraTarget = camera->target_10_;
        int enemyAngle = func_020c3544(enemyCenter.z_8_ - cameraTarget.z, enemyCenter.x_0_ - cameraTarget.x);
        SetCameraYaw_0202e6a8((Camera_0202e6a8*)camera, -0x999 + ((enemyAngle / 0xffff) << 12));
    }
}
