#include <globaldefs.h>

struct Struct_0206ed44_2 {
    char unknown_0_[0x10];
    struct Struct_0206ed44_2* pNext_10_;
};

struct Struct_0206ed44 {
    struct Struct_0206ed44_2* pHead_0_;
    unsigned char count_4_;
};

// USA: AddFieldMonsterData_0206eeec
extern "C" ARM void AddFieldMonsterData_0206eeec(struct Struct_0206ed44* fieldMonsterList, struct Struct_0206ed44_2* fieldMonsterData) {
    struct Struct_0206ed44_2* head = fieldMonsterList->pHead_0_;
    if (head != 0) {
        fieldMonsterData->pNext_10_ = head;
        fieldMonsterList->pHead_0_ = fieldMonsterData;
    } else {
        fieldMonsterList->pHead_0_ = fieldMonsterData;
        fieldMonsterData->pNext_10_ = 0;
    }
    fieldMonsterList->count_4_++;
}
