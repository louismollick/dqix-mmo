#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void* func_0202ae18(void);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);

struct LocalWireless_0202c1a4;
extern "C" signed char GetOwnProtagonistObjectIndex_0202c1a4(struct LocalWireless_0202c1a4* wireless);

struct Struct_ov009_0218aa28 {
    int unknown_0_;
    int unknown_4_;
    int unknown_8_;
};

extern "C" struct Struct_ov009_0218aa28 func_02034104(GameObject* arg0);

struct Struct_02033834_2;
extern "C" void SetFacing_02033834(struct Struct_02033834_2* object, int angle);

struct Struct_02033b68;
extern "C" void SetMotionIfDifferent_02033b68(struct Struct_02033b68* object, int motion);

struct Struct_02037d88_8;

struct Struct_02039df4;

extern "C" int _s32_div_f(int arg0, int arg1);

extern "C" void func_ov017_021c9400(int arg0, int arg1, int arg2, struct Struct_ov009_0218aa28 arg3, struct Struct_ov009_0218aa28 arg4, int arg5);

struct Struct_02078754 {
    char unknown_0_[2];
    short monsterId_2_;
    short objectIndex_4_;
    char unknown_6_[0x3e];
    struct Struct_ov009_0218aa28 position_44_;
    struct Struct_ov009_0218aa28 rotation_50_;
    char unknown_5c_[0x56];
    short moveSpeed_b2_;
    char unknown_b4_[0x166 - 0xb4];
    unsigned short targetObjectIndex_166_;
    char unknown_168_[0x12];
    unsigned char isAlertMarkShown_17a_;
};

// USA: EnterFieldMonsterEncounterState_02078754
extern "C" ARM int EnterFieldMonsterEncounterState_02078754(struct Struct_02078754* monster) {
    GameState* gameState = GameState::GetInstance();
    GameObject* targetObject = gameState->GetMaybeWanderingMonsterByIndex(monster->targetObjectIndex_166_);
    if (targetObject == 0) {
        return 0;
    }

    struct Struct_ov009_0218aa28 targetPosition = func_02034104(targetObject);
    struct Struct_ov009_0218aa28 direction;
    Vector3fix_Subtract((const Vector3fix*)&targetPosition, (const Vector3fix*)&monster->position_44_, (Vector3fix*)&direction);
    Vector3fix_Normalize((const Vector3fix*)&direction, (Vector3fix*)&direction);
    int angle = fix32_Atan2(direction.unknown_0_, direction.unknown_8_);
    SetFacing_02033834((struct Struct_02033834_2*)monster, angle);

    monster->moveSpeed_b2_ = 0;
    SetMotionIfDifferent_02033b68((struct Struct_02033b68*)monster, 0);
    ((Object3D*)((unsigned char*)monster))->EnableFlag(0x80);
    ((Object3D*)((struct Struct_02037d88_8*)monster))->SetInheritedAlpha(0x1f);
    monster->isAlertMarkShown_17a_ = 0;

    void* wireless = func_0202ae18();
    if (IsLocalWirelessOn_0202b7d8((int*)wireless) && GetOwnProtagonistObjectIndex_0202c1a4((struct LocalWireless_0202c1a4*)wireless) == 0) {
        int zoneId = ((Object3D*)((struct Struct_02039df4*)monster))->GetField06();
        int monsterId = monster->monsterId_2_;
        struct Struct_ov009_0218aa28* position = &monster->position_44_;
        struct Struct_ov009_0218aa28* rotation = &monster->rotation_50_;
        int slotIndex = (monster->objectIndex_4_ - 0x70) % 0xc;
        if (slotIndex >= 0 && slotIndex < 0xc) {
            func_ov017_021c9400(zoneId, slotIndex, monsterId, *position, *rotation, -1);
        }
    }
    return 1;
}
