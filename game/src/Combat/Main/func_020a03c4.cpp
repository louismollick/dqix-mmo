#include <globaldefs.h>

struct BattleRecords_020a03c4 {
    char unknown_0_[0x10];
    unsigned int accoladeCount_10_0_ : 9;
    unsigned int unknown_11_1_ : 23;
};

// USA: AddAccoladeCount_020a03c4
extern "C" ARM void AddAccoladeCount_020a03c4(struct BattleRecords_020a03c4* records, unsigned int count) {
    unsigned int accoladeCount = records->accoladeCount_10_0_ + count;
    if (accoladeCount > 0x1f4) {
        accoladeCount = 0x1f4;
    }
    records->accoladeCount_10_0_ = accoladeCount;
}
