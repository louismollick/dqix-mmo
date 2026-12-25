#include <globaldefs.h>

struct Struct_020a0840 {
    char unknown_0_[0x44];
    unsigned int defeatedMonsterCount_44_;
};

// USA: AddDefeatedMonsterCount_020a0840
extern "C" ARM void AddDefeatedMonsterCount_020a0840(struct Struct_020a0840* records, unsigned int count) {
    unsigned int oldCount = records->defeatedMonsterCount_44_;
    unsigned int newCount = count + oldCount;
    if (newCount < oldCount) {
        newCount = 0xffffffff;
    }
    records->defeatedMonsterCount_44_ = newCount;
}
