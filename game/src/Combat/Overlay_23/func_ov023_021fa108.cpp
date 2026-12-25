#include <globaldefs.h>
#include <NitroSDK/Matrix.h>

ARM void Vector3fixMultiplyScalar(Vector3i const*, int, Vector3i*);

struct Struct_ov023_021f9eb4;
extern "C" void func_ov023_021f9eb4(struct Struct_ov023_021f9eb4* arg0);

struct Struct_ov023_021fa108 {
    unsigned short objectId_0_;
    unsigned char unknown_2_;
    unsigned char isDecelerating_3_;
    int speed_4_;
    int acceleration_8_;
    int maxSpeed_c_;
    Vector3i position_10_;
    Vector3i targetPosition_1c_;
};

class Struct_ov023_021fa108_2 {
public:
    virtual void inline_ov023_021fa108(); virtual void inline_ov023_021fa108_2(); virtual void inline_ov023_021fa108_3(); virtual void inline_ov023_021fa108_4();
    virtual void inline_ov023_021fa108_5(); virtual void inline_ov023_021fa108_6(); virtual void inline_ov023_021fa108_7();
    virtual void inline_ov023_021fa108_8(Vector3i* arg0);
};

extern "C" Struct_ov023_021fa108_2* FindMenuObjectById_ov023_021f6880(void* objectList, int id);
extern "C" void* GetMenuObjectList_ov011_021849c8(void* menu);

// USA: UpdateMenuObjectMove_ov023_021fa108
extern "C" ARM void UpdateMenuObjectMove_ov023_021fa108(void* objectMover, void* menu, struct Struct_ov023_021fa108* move) {
    Vector3i direction;
    Vector3fix_Subtract(&move->targetPosition_1c_, &move->position_10_, &direction);
    Vector3fix_Normalize(&direction, &direction);

    int hasArrived = 0;
    if (move->isDecelerating_3_ == 0) {
        int raisedSpeed = move->speed_4_ + move->acceleration_8_;
        move->speed_4_ = raisedSpeed;
        if (move->maxSpeed_c_ < raisedSpeed) {
            move->speed_4_ = move->maxSpeed_c_;
        }
        Vector3i step;
        Vector3fixMultiplyScalar(&direction, move->speed_4_, &step);
        Vector3fix_Add(&move->position_10_, &step, &move->position_10_);
        int remainingDistance = Vector3fix_Distance(&move->targetPosition_1c_, &move->position_10_);
        float speedValue = (float)move->speed_4_ / 4096.0f;
        float speedSquared = speedValue * speedValue;
        float accelerationValue = (float)move->acceleration_8_ / 4096.0f;
        int brakingDistance = (int)((speedSquared / (2.0f * accelerationValue)) * 4096.0f);
        if (remainingDistance < brakingDistance) {
            move->isDecelerating_3_ = 1;
        }
    } else if (move->isDecelerating_3_ == 1) {
        int remainingDistance = Vector3fix_Distance(&move->targetPosition_1c_, &move->position_10_);
        int reducedSpeed;
        if (move->acceleration_8_ < move->speed_4_ && (reducedSpeed = move->speed_4_ - move->acceleration_8_) < remainingDistance) {
            move->speed_4_ = reducedSpeed;
            Vector3i step;
            Vector3fixMultiplyScalar(&direction, reducedSpeed, &step);
            Vector3fix_Add(&move->position_10_, &step, &move->position_10_);
        } else {
            move->position_10_ = move->targetPosition_1c_;
            hasArrived = 1;
        }
    }

    void* objectList = GetMenuObjectList_ov011_021849c8(menu);
    Struct_ov023_021fa108_2* object = FindMenuObjectById_ov023_021f6880(objectList, move->objectId_0_);
    if (object != NULL) {
        object->inline_ov023_021fa108_8(&move->position_10_);
    }
    if (hasArrived) {
        func_ov023_021f9eb4((struct Struct_ov023_021f9eb4*)move);
    }
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
