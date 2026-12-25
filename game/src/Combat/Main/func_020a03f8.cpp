#include <globaldefs.h>

struct Struct_020a03f8 {
    char unknown_0_[0x10];
    unsigned int unknown_10_0_ : 9;
    unsigned int canvassedGuestCount_11_1_ : 14;
    unsigned int unknown_12_7_ : 9;
};

// USA: AddCanvassedGuestCount_020a03f8
extern "C" ARM void AddCanvassedGuestCount_020a03f8(struct Struct_020a03f8* records, unsigned int count) {
    unsigned int newCount = records->canvassedGuestCount_11_1_ + count;
    if (newCount > 0x270f) {
        newCount = 0x270f;
    }
    records->canvassedGuestCount_11_1_ = newCount;
}
