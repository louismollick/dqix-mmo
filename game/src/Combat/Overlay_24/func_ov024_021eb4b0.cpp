#include <globaldefs.h>

// USA: CanPlayStatusDamageAnimation_ov024_021eb4b0
extern "C" ARM int CanPlayStatusDamageAnimation_ov024_021eb4b0(int actionRunner, int statusFlags, int statusBit) {
    if (statusFlags & 0x8) return 0;
    if (statusFlags & 0x10) return 0;
    if (statusFlags & 0x80000) return 0;
    return (statusFlags & statusBit) == 0;
}
