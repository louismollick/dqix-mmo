#include <globaldefs.h>
#include "GameState/GameState.h"
#include "NitroSDK/Matrix.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct LocalWireless_0202c1a4;
extern "C" int rand();
extern "C" void* __clear(void*, int);
struct FieldMonster_02076ccc;
extern "C" void* func_0202ae18();
extern "C" int IsLocalWirelessOn_0202b7d8(int*);
extern "C" signed char GetOwnProtagonistObjectIndex_0202c1a4(LocalWireless_0202c1a4*);
extern "C" int func_02053c6c(unsigned char*);
extern "C" bool SetFieldMonsterState_02076ccc(void*, int);
struct Struct_ov017_021c95ec { int x_0_, y_4_, z_8_; };
extern "C" void SendFieldMonsterState_ov017_021c95ec(int, int, int, int, int, Struct_ov017_021c95ec, int, unsigned char, unsigned char);

struct Struct_02078998 {
    char unknown_0_[0xa];
    unsigned short attack_a_;
    unsigned short defense_c_;
};
struct Struct_02078998_2 {
    Object3D obj3D_0_;
    char unknown_ac_[0x13b - 0xac];
    unsigned char strongTargetReaction_13b_;
    unsigned char weakTargetReaction_13c_;
    char unknown_13d_[3];
    int unknown_140_;
    char unknown_144_[8];
    unsigned int stateTime_14c_;
    char unknown_150_[0x166 - 0x150];
    unsigned short targetObjectIndex_166_;
    char unknown_168_[8];
    int alertMarkHeight_170_;
    short alertMarkRise_174_;
    char unknown_176_[4];
    unsigned char isAlertMarkShown_17a_;
    char unknown_17b_[0x184 - 0x17b];
    Struct_02078998* pFieldMonsterData_184_;
};
static inline void inline_02078998(int arg0, int arg1, int arg2, int arg3, Struct_02078998_2* arg4) {
    Struct_ov017_021c95ec var0;
    __clear(&var0, sizeof(var0));
    SendFieldMonsterState_ov017_021c95ec(arg0, arg1, arg2, arg3, arg4->targetObjectIndex_166_, var0, 0, 0, 0);
}

// USA: UpdateFieldMonsterAlertState_02078998
extern "C" ARM void UpdateFieldMonsterAlertState_02078998(Struct_02078998_2* monster) {
    if (monster->stateTime_14c_ <= 225) {
        Vector3fix markPosition = monster->obj3D_0_.position_;
        int scaleY = monster->obj3D_0_.GetScale().y * 15;
        int markHeight = (int)(1.15f * (float)monster->obj3D_0_.GetHeight());
        markHeight = FIX32_MULTIPLY(markHeight, scaleY);
        markPosition.y = markHeight + markPosition.y;
        monster->alertMarkRise_174_ += (112 - monster->stateTime_14c_ * 2) * 3;
        if (monster->alertMarkRise_174_ < 0) monster->alertMarkRise_174_ = 0;
        markPosition.y += monster->alertMarkRise_174_;
        monster->alertMarkHeight_170_ = markPosition.y;
        monster->isAlertMarkShown_17a_ = 1;
    }
    if (monster->stateTime_14c_ <= 225) return;
    monster->isAlertMarkShown_17a_ = 0;
    int* wireless = (int*)func_0202ae18();
    if (IsLocalWirelessOn_0202b7d8(wireless) && GetOwnProtagonistObjectIndex_0202c1a4((LocalWireless_0202c1a4*)wireless)) return;
    GameObject* member = GetPartyMemberBaseByIndex_0200ff1c(GameState::GetInstance(), monster->targetObjectIndex_166_);
    if (member == NULL) return;
    func_02053c6c((unsigned char*)member);
    int monsterAttack = 0;
    int monsterDefense = 0;
    int memberAttack = member->baseStats_->primaryStats.attack;
    int memberDefense = member->baseStats_->primaryStats.defense;
    if (monster->pFieldMonsterData_184_ != NULL) {
        monsterAttack = monster->pFieldMonsterData_184_->attack_a_;
        monsterDefense = monster->pFieldMonsterData_184_->defense_c_;
    }
    int nextState;
    if ((memberAttack + memberDefense > (monsterAttack + monsterDefense) * 3 || monster->unknown_140_ == -99) && monster->unknown_140_ != 99) {
        switch (monster->strongTargetReaction_13b_) {
        case 0:
            SetFieldMonsterState_02076ccc((FieldMonster_02076ccc*)monster, 12);
            nextState = 12;
            break;
        case 1:
            SetFieldMonsterState_02076ccc((FieldMonster_02076ccc*)monster, 6);
            nextState = 6;
            break;
        case 2:
            SetFieldMonsterState_02076ccc((FieldMonster_02076ccc*)monster, 7);
            nextState = 7;
            break;
        case 3:
            if (rand() % 2) {
                SetFieldMonsterState_02076ccc((FieldMonster_02076ccc*)monster, 7);
                nextState = 7;
            } else {
                SetFieldMonsterState_02076ccc((FieldMonster_02076ccc*)monster, 6);
                nextState = 6;
            }
            break;
        }
    } else {
        switch (monster->weakTargetReaction_13c_) {
        case 0:
            SetFieldMonsterState_02076ccc((FieldMonster_02076ccc*)monster, 5);
            nextState = 5;
            break;
        case 1:
            SetFieldMonsterState_02076ccc((FieldMonster_02076ccc*)monster, 4);
            nextState = 4;
            break;
        case 2:
            if (rand() % 2) {
                SetFieldMonsterState_02076ccc((FieldMonster_02076ccc*)monster, 7);
                nextState = 7;
            } else {
                SetFieldMonsterState_02076ccc((FieldMonster_02076ccc*)monster, 6);
                nextState = 6;
            }
            break;
        }
    }
    if (!IsLocalWirelessOn_0202b7d8(wireless) || GetOwnProtagonistObjectIndex_0202c1a4((LocalWireless_0202c1a4*)wireless)) return;
    unsigned short zoneId = monster->obj3D_0_.GetField06();
    int monsterId = monster->obj3D_0_.unknown_2_;
    int slotIndex = (monster->obj3D_0_.unknown_4_ - 112) % 12;
    if (slotIndex >= 0 && slotIndex < 12) {
        inline_02078998(zoneId, slotIndex, monsterId, nextState, monster);
    }
}
