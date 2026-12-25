#include <globaldefs.h>

struct Menu_ov011_02184bcc { char unknown_0_[0x1c8]; int isGridRefreshPending_1c8_; };

// USA: ClearMenuGridRefreshPending_ov011_02184bcc
extern "C" ARM void ClearMenuGridRefreshPending_ov011_02184bcc(struct Menu_ov011_02184bcc* menu) {
    menu->isGridRefreshPending_1c8_ = 0;
}
