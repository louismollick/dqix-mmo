#include <globaldefs.h>

struct Struct_020a0330 {
    char unknown_0_[0x8];
    unsigned int battleVictoryCount_8_0_ : 24;
    unsigned int unknown_b_0_ : 8;
};

// USA: AddBattleVictoryCount_020a0330
extern "C" ARM void AddBattleVictoryCount_020a0330(struct Struct_020a0330* records, unsigned int count) {
    unsigned int newCount = records->battleVictoryCount_8_0_ + count;
    if (newCount > 0x1869f) {
        newCount = 0x1869f;
    }
    records->battleVictoryCount_8_0_ = newCount;
}
