#include <globaldefs.h>

struct Menu_ov004_0216b7bc { char unknown_0_[0x1c8]; int isGridRefreshPending_1c8_; };

// USA: RequestMenuGridRefresh_ov011_02184ad8
extern "C" ARM void RequestMenuGridRefresh_ov011_02184ad8(struct Menu_ov004_0216b7bc* menu) {
    menu->isGridRefreshPending_1c8_ = 1;
}
