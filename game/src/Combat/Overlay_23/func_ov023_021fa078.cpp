#include <globaldefs.h>
#include <NitroSDK/Matrix.h>

struct Struct_ov023_021fa03c;
struct Struct_ov023_021fa03c_2;
extern "C" Struct_ov023_021fa03c_2* func_ov023_021fa03c(Struct_ov023_021fa03c*);
struct Struct_ov023_021f9eb4;
extern "C" void func_ov023_021f9eb4(Struct_ov023_021f9eb4*);
extern "C" void* GetMenuObjectList_ov011_021849c8(void*);

class Struct_ov023_021fa078 {
public:
    virtual void inline_ov023_021fa078(); virtual void inline_ov023_021fa078_2(); virtual void inline_ov023_021fa078_3(); virtual void inline_ov023_021fa078_4();
    virtual void inline_ov023_021fa078_5(); virtual void inline_ov023_021fa078_6(); virtual void inline_ov023_021fa078_7(); virtual void inline_ov023_021fa078_8();
    virtual Vector3i inline_ov023_021fa078_9();
};

extern "C" Struct_ov023_021fa078* FindMenuObjectById_ov023_021f6880(void*, int);

struct Struct_ov023_021fa078_2 {
    unsigned short objectId_0_;
    unsigned char moveType_2_;
    unsigned char unknown_3_;
    int speed_4_;
    int acceleration_8_;
    int maxSpeed_c_;
    Vector3i position_10_;
    Vector3i targetPosition_1c_;
};

// USA: StartMenuObjectMove_ov023_021fa078
extern "C" ARM void StartMenuObjectMove_ov023_021fa078(Struct_ov023_021fa03c* objectMover, void* menu, unsigned short objectId, Vector3i* targetPosition, int maxSpeed, int acceleration) {
    Struct_ov023_021fa078_2* move = (Struct_ov023_021fa078_2*)func_ov023_021fa03c(objectMover);
    if (move == NULL) return;
    func_ov023_021f9eb4((Struct_ov023_021f9eb4*)move);
    move->moveType_2_ = 1;
    move->objectId_0_ = objectId;
    void* objectList = GetMenuObjectList_ov011_021849c8(menu);
    Struct_ov023_021fa078* object = FindMenuObjectById_ov023_021f6880(objectList, move->objectId_0_);
    if (object == NULL) return;
    move->speed_4_ = 0;
    move->acceleration_8_ = acceleration;
    move->maxSpeed_c_ = maxSpeed;
    move->position_10_ = object->inline_ov023_021fa078_9();
    move->targetPosition_1c_ = *targetPosition;
}
