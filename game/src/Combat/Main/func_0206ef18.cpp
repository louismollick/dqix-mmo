#include <globaldefs.h>

struct Struct_0206ef18 {
    short monsterId_0_;
    char unknown_2_[0xe];
    struct Struct_0206ef18* pNext_10_;
};

// USA: FindFieldMonsterData_0206ef18
extern "C" ARM struct Struct_0206ef18* FindFieldMonsterData_0206ef18(void* fieldMonsterList, int monsterId) {
    struct Struct_0206ef18* fieldMonsterData = *(struct Struct_0206ef18**)fieldMonsterList;
    while (fieldMonsterData != 0) {
        if (fieldMonsterData->monsterId_0_ == monsterId) {
            return fieldMonsterData;
        }
        fieldMonsterData = fieldMonsterData->pNext_10_;
    }
    return 0;
}
