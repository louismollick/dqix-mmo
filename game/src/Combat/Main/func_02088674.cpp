#include <globaldefs.h>

struct Struct_02088674 {
    unsigned char unknown_0_[0x18];
    unsigned int timedEffectFlags_18_;
    unsigned char unknown_1c_[6];
    unsigned short : 9;
    unsigned short fourceType_23_1_ : 3;
    unsigned short : 4;
    unsigned char unknown_24_[0x6a - 0x24];
    unsigned char fourceTurns_6a_;
    unsigned char unknown_6b_[0x8d - 0x6b];
    unsigned char fourceWearOffCount_8d_;
};

// USA: ClearFource_02088674
extern "C" ARM void ClearFource_02088674(struct Struct_02088674* stats) {
    stats->timedEffectFlags_18_ &= ~0x80;
    stats->fourceType_23_1_ = 0;
    stats->fourceTurns_6a_ = 0;
    stats->fourceWearOffCount_8d_ = 0;
}
