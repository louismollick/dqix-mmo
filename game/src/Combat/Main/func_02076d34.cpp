#include <globaldefs.h>

extern "C" void GetZone3D_02012fe4(void* arg0);

struct Struct_02010604;
extern "C" void SetMotion_02033b88(struct Struct_02010604* object, int motion);

struct Struct_02076d34 {
    char unknown_0_[0xb2];
    unsigned short moveSpeed_b2_;
};

// USA: EnterFieldMonsterSpawnState_02076d34
extern "C" ARM int EnterFieldMonsterSpawnState_02076d34(struct Struct_02076d34* monster) {
    GetZone3D_02012fe4(monster);
    monster->moveSpeed_b2_ = 0;
    SetMotion_02033b88((struct Struct_02010604*)monster, 5);
    return 1;
}
