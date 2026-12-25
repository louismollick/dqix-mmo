#include <globaldefs.h>

struct Struct_02077a20 {
    char unknown_0_[8];
    short size_8_;
};

struct Struct_02077788_2 {
    char unknown_0_[0x184];
    struct Struct_02077a20* pFieldMonsterData_184_;
};

// USA: GetFieldMonsterSize_02077a20
extern "C" ARM int GetFieldMonsterSize_02077a20(struct Struct_02077788_2* monster) {
    struct Struct_02077a20* fieldMonsterData = monster->pFieldMonsterData_184_;
    return fieldMonsterData != NULL ? fieldMonsterData->size_8_ : 0x1000;
}
