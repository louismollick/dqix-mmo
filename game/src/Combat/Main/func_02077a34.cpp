#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Combat/FieldActorState.h"
#include "Graphics/Vector.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" Vector3fix func_02034104(void* arg0);

extern "C" void* func_0202ae18(void);
extern "C" int IsNotLocalWirelessGuest_0202c508(void* wireless);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);

struct Struct_02033834_2;
extern "C" void SetFacing_02033834(struct Struct_02033834_2* object, int angle);

struct Struct_02033b68;
extern "C" void SetMotionIfDifferent_02033b68(struct Struct_02033b68* object, int motion);

extern "C" int _s32_div_f(int arg0, int arg1);

extern "C" void SendFieldMonsterMoveState_ov017_021c927c(int zoneId, int slotIndex, int monsterId, Vector3fix targetPosition, int targetFacing, int state, int targetObjectIndex);

// USA: EnterFieldMonsterChargeState_02077a34
extern "C" ARM int EnterFieldMonsterChargeState_02077a34(FieldMonster_02076a8c* monster) {
    GameState* gameState = GameState::GetInstance();
    GameObject* member = gameState->GetPartyMemberByIndex(monster->targetObjectIndex_166_);
    if (member == 0) {
        return 0;
    }

    int angle = 0;
    monster->monsterFlags_17d_ |= 0x40;
    void* wireless = func_0202ae18();
    if (IsNotLocalWirelessGuest_0202c508(wireless)) {
        Vector3fix memberPosition = func_02034104(member);
        Vector3fix chargeDirection;
        Vector3fix_Subtract(&memberPosition, &monster->base_0_.gameObject_0_.obj3D_0_.position_, &chargeDirection);
        Vector3fix_Normalize(&chargeDirection, &chargeDirection);
        angle = fix32_Atan2(chargeDirection.x, chargeDirection.z);
        SetFacing_02033834((struct Struct_02033834_2*)monster, angle);
        Vector3fixMultiplyScalar(&chargeDirection, 0xa000, &chargeDirection);
        Vector3fix_Add(&monster->base_0_.gameObject_0_.obj3D_0_.position_, &chargeDirection, &monster->targetPosition_158_);
    }

    monster->base_0_.gameObject_0_.maxMoveSpeed_b4_ = 0x1c2;
    monster->base_0_.gameObject_0_.moveSpeed_b2_ = 0x1c2;
    SetMotionIfDifferent_02033b68((struct Struct_02033b68*)monster, 1);

    int protagonistZoneId = gameState->GetProtagonist()->obj3D_.GetField06();
    int zoneId = monster->base_0_.gameObject_0_.obj3D_0_.GetField06();
    if (protagonistZoneId == zoneId) {
        monster->base_0_.gameObject_0_.obj3D_0_.DisableFlag(0x80);
    }
    monster->isAlertMarkShown_17a_ = 0;

    if (IsLocalWirelessOn_0202b7d8((int*)wireless)) {
        if (IsNotLocalWirelessGuest_0202c508(wireless)) {
            int monsterZoneId = monster->base_0_.gameObject_0_.obj3D_0_.GetField06();
            int monsterId = monster->base_0_.gameObject_0_.obj3D_0_.unknown_2_;
            Vector3fix* targetPosition = &monster->targetPosition_158_;
            int slotIndex = (monster->base_0_.gameObject_0_.obj3D_0_.unknown_4_ - 0x70) % 0xc;
            if (slotIndex >= 0 && slotIndex < 0xc) {
                Vector3fix targetPositionCopy = *targetPosition;
                SendFieldMonsterMoveState_ov017_021c927c(monsterZoneId, slotIndex, monsterId, targetPositionCopy, angle, 5, monster->targetObjectIndex_166_);
            }
        }
    }
    return 1;
}
