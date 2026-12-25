#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_ov009_0218aa28 {
    int unknown_0_;
    int unknown_4_;
    int unknown_8_;
};

extern "C" struct Struct_ov009_0218aa28 func_02034104(GameObject* arg0);
extern "C" int fix32_Atan2(int arg0, int arg1);

struct Struct_02033834_2;
extern "C" void SetFacing_02033834(struct Struct_02033834_2* object, int angle);

struct Struct_02033b68;
extern "C" void SetMotionIfDifferent_02033b68(struct Struct_02033b68* object, int motion);

struct Struct_02078688 {
    char unknown_0_[0x44];
    struct Struct_ov009_0218aa28 position_44_;
    char unknown_50_[0x62];
    short moveSpeed_b2_;
    char unknown_b4_[0xb2];
    unsigned short targetObjectIndex_166_;
    char unknown_168_[0x12];
    unsigned char isAlertMarkShown_17a_;
};

// USA: EnterFieldMonsterBattleState_02078688
extern "C" ARM int EnterFieldMonsterBattleState_02078688(struct Struct_02078688* monster) {
    GameState* gameState = GameState::GetInstance();
    GameObject* targetObject = gameState->GetMaybeWanderingMonsterByIndex(monster->targetObjectIndex_166_);
    if (targetObject != 0) {
        struct Struct_ov009_0218aa28 targetPosition = func_02034104(targetObject);
        struct Struct_ov009_0218aa28 direction;
        Vector3fix_Subtract((const Vector3fix*)&targetPosition, (const Vector3fix*)&monster->position_44_, (Vector3fix*)&direction);
        Vector3fix_Normalize((const Vector3fix*)&direction, (Vector3fix*)&direction);
        int angle = fix32_Atan2(direction.unknown_0_, direction.unknown_8_);
        SetFacing_02033834((struct Struct_02033834_2*)monster, angle);
    }

    monster->moveSpeed_b2_ = 0;
    SetMotionIfDifferent_02033b68((struct Struct_02033b68*)monster, 2);
    ((Object3D*)((unsigned char*)monster))->EnableFlag(0x80);
    monster->isAlertMarkShown_17a_ = 0;
    return 1;
}
