#include <globaldefs.h>

struct Struct_020a07e0 {
    char unknown_0_[0x3c];
    unsigned int battleCount_3c_0_ : 24;
    unsigned int unknown_3f_0_ : 8;
};

// USA: AddBattleCount_020a07e0
extern "C" ARM void AddBattleCount_020a07e0(struct Struct_020a07e0* records, unsigned int count) {
    unsigned int newCount = records->battleCount_3c_0_ + count;
    if (newCount > 0xffffff) {
        newCount = 0xffffff;
    }
    records->battleCount_3c_0_ = newCount;
}
