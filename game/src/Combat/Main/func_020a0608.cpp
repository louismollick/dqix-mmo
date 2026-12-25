#include <globaldefs.h>

struct Struct_020a0608 {
    char unknown_0_[0x24];
    unsigned int protagonistDefeatCount_24_0_ : 16;
    unsigned int unknown_26_0_ : 16;
};

// USA: AddProtagonistDefeatCount_020a0608
extern "C" ARM void AddProtagonistDefeatCount_020a0608(struct Struct_020a0608* records, unsigned int count) {
    unsigned int newCount = records->protagonistDefeatCount_24_0_ + count;
    if (newCount > 0xffff) {
        newCount = 0xffff;
    }
    records->protagonistDefeatCount_24_0_ = newCount;
}
