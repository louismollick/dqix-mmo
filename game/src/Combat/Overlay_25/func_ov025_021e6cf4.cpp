#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/Vector.h"

struct BattleAction_ov000_0215440c_2;
struct BattleAction_ov000_0215440c;
struct Struct_020338d4;
struct Struct_ov009_0218aa28;

struct ActionActor_ov000_02160094 {
    char unknown_0_[0x20];
    unsigned short combatantIndex_20_;
};

struct ActionTarget_ov000_021600f8 {
    char unknown_0_[0xe];
    short unknown_e_;
};

struct Struct_ov025_021e6cf4 {
    char unknown_0_[8];
    unsigned char arrangement_8_0_ : 7;
    unsigned char isFacingEachOther_8_7_ : 1;
    unsigned char selector_9_;
};

extern "C" unsigned char* GetBattleScene_ov000_02160130(void);
extern "C" void MoveAllCombatantsToLineupPositions_ov000_02167e6c(unsigned char* battleScene);
extern "C" void MoveAllCombatantsToCellPositions_ov000_02167dd8(unsigned char* battleScene);
extern "C" void PlaceAllCombatantsOnCells_ov000_02167f10(unsigned char* battleScene);
extern "C" void GatherCombatantsAtCenter_ov025_021def64(unsigned char* battleScene, void* action, int selector);
extern "C" ActionActor_ov000_02160094* GetActionActor_ov000_02160094(BattleAction_ov000_0215440c_2* action, int index);
extern "C" ActionTarget_ov000_021600f8* GetActionTarget_ov000_021600f8(BattleAction_ov000_0215440c* action, int index);
extern "C" void func_ov025_021e4448(int* arg0, int arg1, int arg2, int arg3);
extern "C" void FacePositionInstantly_020338d4(Struct_020338d4* object, Struct_ov009_0218aa28* targetPosition);

// USA: RunBACTArrangeCombatantsCommand_ov025_021e6cf4
extern "C" ARM int RunBACTArrangeCombatantsCommand_ov025_021e6cf4(Struct_ov025_021e6cf4* command, void* action) {
    unsigned char* battleScene = GetBattleScene_ov000_02160130();
    if (command->arrangement_8_0_ == 0) {
        MoveAllCombatantsToLineupPositions_ov000_02167e6c(battleScene);
    } else if (command->arrangement_8_0_ == 1) {
        MoveAllCombatantsToCellPositions_ov000_02167dd8(battleScene);
    } else if (command->arrangement_8_0_ == 2) {
        GameState* gameState = GameState::GetInstance();
        ActionActor_ov000_02160094* actor = GetActionActor_ov000_02160094((BattleAction_ov000_0215440c_2*)action, 0);
        ActionTarget_ov000_021600f8* target = GetActionTarget_ov000_021600f8((BattleAction_ov000_0215440c*)action, 0);
        if (actor == NULL || target == NULL) {
            return 1;
        }
        GameObject* actorObject = gameState->GetCombatantByIndex(actor->combatantIndex_20_);
        GameObject* targetObject = gameState->GetCombatantByIndex(target->unknown_e_);
        if (actorObject == NULL || targetObject == NULL) {
            return 1;
        }
        Vector3fix actorPosition;
        actorPosition = actorObject->obj3D_.position_;
        Vector3fix targetPosition;
        targetPosition = targetObject->obj3D_.position_;
        actorPosition.y = 0xcc;
        targetPosition.y = 0xcc;
        Vector3fix actorToTarget;
        Vector3fix direction;
        if (Vector3fixSquaredDistance(&actorPosition, &targetPosition) > 0) {
            Vector3fix_Subtract(&targetPosition, &actorPosition, &actorToTarget);
            Vector3fix_Normalize(&actorToTarget, &direction);
        } else {
            func_ov025_021e4448(&actorToTarget.x, 0, 0, 0x1000);
            func_ov025_021e4448(&direction.x, 0, 0, 0x1000);
        }
        int separation = actorObject->obj3D_.GetRadius() / 2 + 0x6000 + targetObject->obj3D_.GetRadius() / 2;
        Vector3fix actorPlace;
        Vector3fix targetPlace;
        Vector3fixMultiplyScalar(&direction, -separation / 2, &actorPlace);
        Vector3fixMultiplyScalar(&direction, separation / 2, &targetPlace);
        PlaceAllCombatantsOnCells_ov000_02167f10(battleScene);
        actorPlace.y = 0xcc;
        targetPlace.y = 0xcc;
        actorObject->obj3D_.position_ = actorPlace;
        targetObject->obj3D_.position_ = targetPlace;
        if (command->isFacingEachOther_8_7_) {
            FacePositionInstantly_020338d4((Struct_020338d4*)actorObject, (Struct_ov009_0218aa28*)&targetPlace);
            FacePositionInstantly_020338d4((Struct_020338d4*)targetObject, (Struct_ov009_0218aa28*)&actorPlace);
        }
    } else if (command->arrangement_8_0_ == 3) {
        PlaceAllCombatantsOnCells_ov000_02167f10(battleScene);
        GatherCombatantsAtCenter_ov025_021def64(battleScene, action, command->selector_9_);
    }
    return 1;
}
