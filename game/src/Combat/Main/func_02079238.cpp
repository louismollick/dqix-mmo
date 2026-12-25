#include <globaldefs.h>
#include "GameState/GameState.h"
#include "NitroSDK/Matrix.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct Struct_02079238_4 { unsigned int statusFlags_0_; };

struct Struct_02079238 {
    Object3D unknown_0_;
    char     unknown_ac_[0xae - 0xac];
    short    targetFacing_ae_;
    char     unknown_b0_[0xc0 - 0xb0];
    unsigned char animationIndex_c0_;
    char     unknown_c1_[0xc3 - 0xc1];
    unsigned char battleCooldown_c3_;
    char     unknown_c4_[0x130 - 0xc4];
    Struct_02079238_4* pStatus_130_;
};

struct Struct_02079238_2 { char unknown_0_[0x56c]; unsigned char isHiddenFromMonsters_56c_; };

struct Struct_02079238_3 { int x_0_, unknown_4_, z_8_; };

extern "C" int GetFollowedObjectIndex_02039860(void*);
extern "C" int func_020342ac(GameObject*);
extern "C" Struct_02079238_2* func_02053c6c(unsigned char*);
extern "C" int func_02034340(void*);
extern "C" Struct_02079238_3 func_02034104(GameObject*);
extern "C" void __clear(void* arg0, int arg1);
int fix32sin(int x);
int fix32cos(int x);

// USA: FindPartyMemberInView_02079238
extern "C" ARM short FindPartyMemberInView_02079238(Object3D* monster, int viewDistance) {
    GameState* gameState = GameState::GetInstance();
    for (int i = 0; i < 4; ++i) {
        GameObject* member = gameState->GetPartyMemberByIndex(i);
        if (!member) {
            if (i == 0) return -1;
            continue;
        }
        if (GetFollowedObjectIndex_02039860(member) != -1) continue;
        if (monster->GetField06() != member->obj3D_.GetField06()) continue;
        Struct_02079238* fieldMember = (Struct_02079238*)member;
        if (!func_020342ac(member)) continue;
        if (fieldMember->animationIndex_c0_ == 6) continue;
        if (member->obj3D_.GetField06() != monster->GetField06()) continue;
        if (func_02053c6c((unsigned char*)member)->isHiddenFromMonsters_56c_ != 0) continue;
        if (fieldMember->pStatus_130_->statusFlags_0_ & 1) continue;
        if ((int)fieldMember->battleCooldown_c3_ > 0) continue;
        if (func_02034340(member)) continue;
        Struct_02079238_3 memberPosition = func_02034104(member);
        Struct_02079238_3 toMember;
        Vector3fix_Subtract((const Vector3fix*)&memberPosition,
                            &monster->position_,
                            (Vector3fix*)&toMember);
        int distance = Vector3fix_Length((const Vector3fix*)&toMember);
        if (distance <= viewDistance) {
            short facing = ((Struct_02079238*)monster)->targetFacing_ae_;
            Struct_02079238_3 facingDirection;
            __clear(&facingDirection, 0xc);
            facingDirection.x_0_ = fix32sin(facing);
            facingDirection.z_8_ = fix32cos(facing);
            if (fix32_Divide(Vector3fix_InnerProduct((const Vector3fix*)&toMember,
                                                     (const Vector3fix*)&facingDirection), distance) > 0xb50)
                return (short)i;
        }
    }
    return -1;
}
