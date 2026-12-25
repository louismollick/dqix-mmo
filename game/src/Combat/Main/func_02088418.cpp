#include <globaldefs.h>

struct ModifiableCombatStats_02088418 {
    unsigned char unknown_0_[0x14];
    unsigned int statusFlags_14_;
    unsigned char unknown_18_[0x22 - 0x18];
    unsigned short : 2;
    unsigned short inactiveCause_22_2_ : 4;
    unsigned short : 10;
};

// USA: CanBecomeInactive_02088418
extern "C" ARM int CanBecomeInactive_02088418(struct ModifiableCombatStats_02088418* stats, int cause, int actionId) {
    unsigned int statusFlags = stats->statusFlags_14_;
    if (statusFlags & 0x1) return 0;
    if ((statusFlags & 0x1000000) && actionId != 0x1fc && actionId != 0x20f) return 0;
    if (statusFlags & 0x8) return 0;
    if (statusFlags & 0x80000) {
        if (cause == stats->inactiveCause_22_2_) return 0;
    }
    return 1;
}
