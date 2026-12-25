#include <globaldefs.h>

struct Struct_ov023_021fd45c { char unknown_0_[0x2a]; unsigned short callbackIndex_2a_; };

// USA: SetMenuTouchAreaCallback_ov023_021fd45c
extern "C" ARM void SetMenuTouchAreaCallback_ov023_021fd45c(struct Struct_ov023_021fd45c *touchArea, unsigned short callbackIndex) {
	touchArea->callbackIndex_2a_ = callbackIndex;
}
