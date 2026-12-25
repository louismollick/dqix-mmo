#include <globaldefs.h>
#include "World/Object3D.h"

struct Struct_02033b58;
extern "C" void SetMotionKeepingAnimation_02033b58(struct Struct_02033b58* object, unsigned char motion);
struct Struct_02010604;
extern "C" void SetMotion_02033b88(struct Struct_02010604* object, int motion);

struct Struct_02076da0 {
    unsigned char unknown_0_[0xb0];
    unsigned short turnSpeed_b0_;
    unsigned short moveSpeed_b2_;
    unsigned short maxMoveSpeed_b4_;
    unsigned char unknown_b6_[0x130 - 0xb6];
    int state_130_;
    unsigned char unknown_134_[0x17a - 0x134];
    unsigned char isAlertMarkShown_17a_;
};

// USA: EnterFieldMonsterIdleState_02076da0
extern "C" ARM int EnterFieldMonsterIdleState_02076da0(struct Struct_02076da0* monster) {
    if (monster->state_130_ == 0) SetMotionKeepingAnimation_02033b58((struct Struct_02033b58*)monster, 0);
    else SetMotion_02033b88((struct Struct_02010604*)monster, 0);
    monster->turnSpeed_b0_ = 0x328;
    monster->moveSpeed_b2_ = 0;
    monster->maxMoveSpeed_b4_ = 0;
    ((Object3D*)((unsigned char*)monster))->DisableFlag(0x80);
    monster->isAlertMarkShown_17a_ = 0;
    return 1;
}
