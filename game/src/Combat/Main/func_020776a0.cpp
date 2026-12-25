#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_ov009_0218aa28 { int unknown_0_; int unknown_4_; int unknown_8_; };

extern "C" struct Struct_ov009_0218aa28 func_020341e0(void* arg0);
extern "C" struct Struct_ov009_0218aa28 func_02034104(void* arg0);

struct Struct_02033834_2;
extern "C" void SetFacing_02033834(struct Struct_02033834_2* object, int angle);

struct Struct_02033b68;
extern "C" void SetMotionIfDifferent_02033b68(struct Struct_02033b68* object, int motion);

struct Struct_02039df4;

struct Struct_020776a0 {
    char unknown_0_[0x44];
    struct Struct_ov009_0218aa28 position_44_;
    char unknown_50_[0xb0 - 0x50];
    unsigned short turnSpeed_b0_;
    unsigned short moveSpeed_b2_;
    unsigned short maxMoveSpeed_b4_;
    char unknown_b6_[0x166 - 0xb6];
    unsigned short targetObjectIndex_166_;
    char unknown_168_[0x17a - 0x168];
    unsigned char isAlertMarkShown_17a_;
    char unknown_17b_[0x17d - 0x17b];
    unsigned char monsterFlags_17d_;
};

// USA: EnterFieldMonsterChaseState_020776a0
extern "C" ARM int EnterFieldMonsterChaseState_020776a0(struct Struct_020776a0* monster) {
    GameState* gameState = GameState::GetInstance();
    GameObject* member = gameState->GetPartyMemberByIndex(monster->targetObjectIndex_166_);
    if (member == 0) {
        return 0;
    }

    monster->monsterFlags_17d_ |= 0x40;
#if defined(jpn)
    struct Struct_ov009_0218aa28 memberPosition = func_02034104(member);
#else
    struct Struct_ov009_0218aa28 memberPosition = func_020341e0(member);
#endif
    struct Struct_ov009_0218aa28 direction;
    Vector3fix_Subtract((const Vector3fix*)&memberPosition, (const Vector3fix*)&monster->position_44_, (Vector3fix*)&direction);
    Vector3fix_Normalize((const Vector3fix*)&direction, (Vector3fix*)&direction);
    int angle = fix32_Atan2(direction.unknown_0_, direction.unknown_8_);
    SetFacing_02033834((struct Struct_02033834_2*)monster, angle);

    monster->turnSpeed_b0_ = 0x97;
    monster->maxMoveSpeed_b4_ = 0x1c2;
    monster->moveSpeed_b2_ = 0x1c2;
    SetMotionIfDifferent_02033b68((struct Struct_02033b68*)monster, 1);

    GameObject* protagonist = gameState->GetProtagonist();
    unsigned short protagonistZoneId = ((Object3D*)((struct Struct_02039df4*)protagonist))->GetField06();
    unsigned short zoneId = ((Object3D*)((struct Struct_02039df4*)monster))->GetField06();
    if (protagonistZoneId == zoneId) {
        ((Object3D*)((unsigned char*)monster))->DisableFlag(0x80);
    }
    monster->isAlertMarkShown_17a_ = 0;
    return 1;
}
