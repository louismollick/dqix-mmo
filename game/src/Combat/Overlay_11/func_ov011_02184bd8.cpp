#include <globaldefs.h>

struct Menu_ov011_02184bd8 { char unknown_0_[0x1c8]; int isGridRefreshPending_1c8_; };

// USA: IsMenuGridRefreshPending_ov011_02184bd8
extern "C" ARM int IsMenuGridRefreshPending_ov011_02184bd8(struct Menu_ov011_02184bd8* menu) {
    return menu->isGridRefreshPending_1c8_;
}
