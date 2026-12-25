#include <globaldefs.h>

struct Struct_020a0810 {
    char unknown_0_[0x40];
    unsigned int partyWipeCount_40_0_ : 24;
    unsigned int unknown_43_0_ : 8;
};

// USA: AddPartyWipeCount_020a0810
extern "C" ARM void AddPartyWipeCount_020a0810(struct Struct_020a0810* records, unsigned int count) {
    unsigned int newCount = records->partyWipeCount_40_0_ + count;
    if (newCount > 0xffffff) {
        newCount = 0xffffff;
    }
    records->partyWipeCount_40_0_ = newCount;
}
