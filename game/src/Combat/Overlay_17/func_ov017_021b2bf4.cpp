#include <globaldefs.h>

struct Struct_0206f81c_3 {
	unsigned char unknown_0_[0x38];
	union {
		unsigned int unknown1_38_;
		struct {
			unsigned int unknown_0_0_ : 3;
			unsigned int unknown_0_3_ : 1;
			unsigned int unknown_0_4_ : 1;
			unsigned int unknown_0_5_ : 1;
			unsigned int unknown_0_6_ : 26;
		} flags_38_;
	};
};

// USA: SetMenuTaskFadeOutSkipped_ov017_021b2bf4
extern "C" ARM void SetMenuTaskFadeOutSkipped_ov017_021b2bf4(Struct_0206f81c_3* menuTask, unsigned int isFadeOutSkipped) {
	menuTask->flags_38_.unknown_0_4_ = isFadeOutSkipped;
}
