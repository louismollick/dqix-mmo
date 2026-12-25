#include <globaldefs.h>

struct Struct_0206e424_4 {
    char unknown_0_[0x14];
    unsigned int unknown_14_0_ : 18;
    unsigned int wardrobeCount_16_2_ : 11;
    unsigned int unknown_17_5_ : 3;
};

// USA: AddWardrobeCount_020a04c8
extern "C" ARM void AddWardrobeCount_020a04c8(struct Struct_0206e424_4* records, unsigned int count) {
    unsigned int newCount = records->wardrobeCount_16_2_ + count;
    if (newCount > 0x5dc) {
        newCount = 0x5dc;
    }
    records->wardrobeCount_16_2_ = newCount;
}
