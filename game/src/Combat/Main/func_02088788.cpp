#include <globaldefs.h>

struct Struct_02088788 {
    unsigned char unknown_0_[0x18];
    unsigned int timedEffectFlags_18_;
    unsigned char unknown_1c_[6];
    unsigned short : 9;
    unsigned short fourceType_23_1_ : 3;
    unsigned short : 4;
    unsigned char unknown_24_[0x6a - 0x24];
    unsigned char unknown_6a_;
    unsigned char unknown_6b_[0x8d - 0x6b];
    unsigned char unknown_8d_;
};

// USA: HasFunerealFource_02088788
extern "C" ARM int HasFunerealFource_02088788(struct Struct_02088788* stats) {
    if (stats->timedEffectFlags_18_ & 0x80) {
        if (stats->fourceType_23_1_ == 4) {
            return 1;
        }
    }
    return 0;
}
