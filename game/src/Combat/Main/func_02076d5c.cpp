#include <globaldefs.h>
extern "C" void SetFieldMonsterState_02076ccc(void*, int);

struct Struct_02033b58;
extern "C" void SetMotionKeepingAnimation_02033b58(struct Struct_02033b58* object, unsigned char motion);
extern "C" int func_0201b5d8(int arg0);

extern "C" unsigned short* GetZone3D_02012fe4(void);

struct Struct_02076d5c { char unknown_0_[0x14c]; unsigned int stateTime_14c_; };

// USA: UpdateFieldMonsterSpawnState_02076d5c
extern "C" ARM void UpdateFieldMonsterSpawnState_02076d5c(struct Struct_02076d5c* monster) {
    if (func_0201b5d8(*GetZone3D_02012fe4()) != 0 || monster->stateTime_14c_ > 0x3e8) {
        SetMotionKeepingAnimation_02033b58((struct Struct_02033b58*)monster, 0);
        SetFieldMonsterState_02076ccc((void*)(monster), (int)(1));
    }
}
