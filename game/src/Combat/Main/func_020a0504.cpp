#include <globaldefs.h>

struct Struct_020a0504 {
    char unknown_0_[0x18];
    unsigned int unknown_18_0_ : 9;
    unsigned int itemUseCount_19_1_ : 7;
    unsigned int unknown_1a_0_ : 16;
};

// USA: AddItemUseCount_020a0504
extern "C" ARM void AddItemUseCount_020a0504(struct Struct_020a0504* records, unsigned int count) {
    unsigned int newCount = records->itemUseCount_19_1_ + count;
    if (newCount > 100) {
        newCount = 100;
    }
    records->itemUseCount_19_1_ = newCount;
}
