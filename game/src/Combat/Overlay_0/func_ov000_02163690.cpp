#include <globaldefs.h>

// USA: IsAttackAction_ov000_02163690
extern "C" ARM int IsAttackAction_ov000_02163690(int actionId) {
    return actionId == 1 || actionId == 2 || actionId == 0xdb || actionId == 0x150;
}
