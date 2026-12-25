#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/Vector.h"

struct Struct_020332ac_2;
struct Struct_020332ac : Object3D {
    short unknown_ac_, unknown_ae_, unknown_b0_;
    short moveSpeed_b2_, maxMoveSpeed_b4_, moveAcceleration_b6_;
    char unknown_b8_[6];
    unsigned char motion_be_, previousMotion_bf_;
    char unknown_c0_[3];
    unsigned char battleCooldown_c3_;
    unsigned short unknown_c4_;
    short unknown_c6_;
    Vector3fix unknown_c8_;
    Vector3fix moveTarget_d4_;
    unsigned char unknown_e0_0_ : 2;
    unsigned char isMovementPaused_e0_2_ : 1;
    unsigned char unknown_e0_3_ : 1;
    unsigned char hasMoveTarget_e0_4_ : 1;
    unsigned char isSnappingToMoveTarget_e0_5_ : 1;
    unsigned char unknown_e0_6_ : 2;
};
struct Struct_020ef9d0 { signed char nextMotion_0_; char unknown_1_[12]; };
extern Struct_020ef9d0 data_020ef9d0[];
extern "C" void UpdateGameObjectTurn_02033710(Struct_020332ac_2*);
extern "C" void MoveGameObjectTowardStepTarget_02033e38(void*);
extern "C" void func_0203348c(Struct_020332ac*);
extern "C" void func_02033ce8(Struct_020332ac*);
extern "C" void func_020339c8(Struct_020332ac*);

// USA: UpdateGameObject_020332ac
extern "C" ARM void UpdateGameObject_020332ac(Struct_020332ac* object) {
    if (!object->isMovementPaused_e0_2_) {
        UpdateGameObjectTurn_02033710((Struct_020332ac_2*)object);
        func_0203348c(object);
        if (object->hasMoveTarget_e0_4_) {
            object->hasMoveTarget_e0_4_ = 0;
            if (object->isSnappingToMoveTarget_e0_5_) {
                object->isSnappingToMoveTarget_e0_5_ = 0;
                object->position_ = object->moveTarget_d4_;
            } else {
                Vector3fix offset;
                Vector3fix_Subtract(&object->moveTarget_d4_, &object->position_, &offset);
                int distance = Vector3fix_Length(&offset);
                if (distance > 0) {
                    GameState* gameState = GameState::GetInstance();
                    int speedChange = object->moveAcceleration_b6_ * gameState->GetTickCount();
                    Vector3fix direction;
                    Vector3fixMultiplyScalar(&offset, fix32_Divide(0x1000, distance), &direction);
                    if (object->moveSpeed_b2_ <= distance) {
                        object->moveSpeed_b2_ += speedChange;
                        if (object->maxMoveSpeed_b4_ < object->moveSpeed_b2_) object->moveSpeed_b2_ = object->maxMoveSpeed_b4_;
                    } else {
                        object->moveSpeed_b2_ -= speedChange;
                        if (object->moveSpeed_b2_ < 0) object->moveSpeed_b2_ = 0;
                    }
                    int moveDistance = object->moveSpeed_b2_ * gameState->GetTickCount();
                    if (distance < moveDistance) moveDistance = distance;
                    Vector3fix displacement;
                    Vector3fixMultiplyScalar(&direction, moveDistance, &displacement);
                    Vector3fix newPosition;
                    Vector3fix_Add(&object->position_, &displacement, &newPosition);
                    object->position_ = newPosition;
                } else object->moveSpeed_b2_ = 0;
            }
        }
        MoveGameObjectTowardStepTarget_02033e38(object);
        if (object->HasAnimationStopped() || object->HasAnimationReachedEnd()) {
            object->previousMotion_bf_ = object->motion_be_;
            int nextMotion = data_020ef9d0[(short)object->motion_be_].nextMotion_0_;
            if (nextMotion > -1) object->motion_be_ = nextMotion;
            func_02033ce8(object);
        }
    }
    int cooldown = object->battleCooldown_c3_;
    if (cooldown) {
        cooldown -= GameState::GetInstance()->GetTickCount();
        if (cooldown < 0) cooldown = 0;
        object->battleCooldown_c3_ = cooldown;
    }
    func_020339c8(object);
    object->AdvanceEffects();
}
