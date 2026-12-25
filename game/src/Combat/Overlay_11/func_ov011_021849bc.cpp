#include <globaldefs.h>

struct Menu_ov011_021849bc { char unknown_0_[0x114]; int fieldUnloadFlags_114_; };

// USA: TestMenuFieldUnloadFlags_ov011_021849bc
extern "C" ARM int TestMenuFieldUnloadFlags_ov011_021849bc(struct Menu_ov011_021849bc* menu, int flags) {
    return menu->fieldUnloadFlags_114_ & flags;
}
