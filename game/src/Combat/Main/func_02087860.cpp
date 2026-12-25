#include <globaldefs.h>

struct Struct_02087860 {
    char unknown_0_[0x14];
    unsigned int statusFlags_14_;
    char unknown_18_[0x40];
    int unknown_58_0_ : 3;
    int defenseBuff_58_3_ : 3;
};

// USA: CanChangeDefenseBuff_02087860
extern "C" ARM int CanChangeDefenseBuff_02087860(Struct_02087860* stats, unsigned char isLowering) {
    if (stats->statusFlags_14_ & 1) return 0;
    if (isLowering == 0) {
        if (stats->defenseBuff_58_3_ < 2) return 1;
    } else {
        if (stats->defenseBuff_58_3_ > -2) return 1;
    }
    return 0;
}
