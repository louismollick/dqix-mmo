#include <globaldefs.h>

struct FieldMonsterList_020287b4_4 {
    unsigned int pHead_0_;
    unsigned char count_4_;
};

// USA: ResetFieldMonsterList_0206ee60
extern "C" ARM void ResetFieldMonsterList_0206ee60(struct FieldMonsterList_020287b4_4* fieldMonsterList) {
    fieldMonsterList->pHead_0_ = 0;
    fieldMonsterList->count_4_ = 0;
}
