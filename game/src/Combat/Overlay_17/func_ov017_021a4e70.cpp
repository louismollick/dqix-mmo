#include <globaldefs.h>

struct Struct_ov017_021a4e70 { char unknown_0_[0x54]; signed char inputCooldown_54_; };

// USA: IsInputCooldownOver_ov017_021a4e70
extern "C" ARM int IsInputCooldownOver_ov017_021a4e70(unsigned char* gameResources) {
	Struct_ov017_021a4e70* cooldownBase = (Struct_ov017_021a4e70*)(gameResources + 0x4300);
	return cooldownBase->inputCooldown_54_ <= 0;
}
