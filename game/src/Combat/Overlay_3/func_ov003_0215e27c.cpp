#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov003_0215e27c_1000 = 0x400 };
#else
enum { Enum_ov003_0215e27c_1000 = 0x3e8 };
#endif
struct Struct_ov003_0215c924 { char unknown_0_[Enum_ov003_0215e27c_1000]; int jingleWaitTicks_3e8_; };

// USA: UpdateInnJingleWait_ov003_0215e27c
#pragma optimize_for_size off
extern "C" ARM int UpdateInnJingleWait_ov003_0215e27c(struct Struct_ov003_0215c924* inn, int ticks) {
    if (inn->jingleWaitTicks_3e8_ > ticks) {
        inn->jingleWaitTicks_3e8_ -= ticks;
    } else {
        inn->jingleWaitTicks_3e8_ = 0;
        return 0;
    }
    return 1;
}
