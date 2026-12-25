#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Resource/Script.h"

extern "C" void AppendBACTCommand_ov000_02169b78(void*);

struct Struct_ov000_02184264_7 {
	unsigned char unknown_0_[8];
	SafeAllocator* pAllocator_8_;
};
extern struct Struct_ov000_02184264_7 gBACTParseState_ov000_02184264;

struct Struct_0201c1c8 { int unknown_0_; int unknown_4_; };

struct Struct_ov000_0216a1a4 {
	int unknown_0_;
	int unknown_4_;
	int unknown_8_;
	unsigned char unknown_c_;
};

// USA: AppendBACTWaitCommand_ov000_0216a1a4
extern "C" ARM int AppendBACTWaitCommand_ov000_0216a1a4(struct Struct_0201c1c8* params, int numParams) {
	struct Struct_ov000_0216a1a4* var0 = (struct Struct_ov000_0216a1a4*)gBACTParseState_ov000_02184264.pAllocator_8_->Allocate(0x10);
	var0->unknown_0_ = 8;
	var0->unknown_8_ = ((Script::Parameter*)params)->ToInt();
	var0->unknown_c_ = 0;
	if (numParams >= 2) {
		var0->unknown_c_ = (unsigned char)((Script::Parameter*)(params + 1))->ToInt();
	}
	AppendBACTCommand_ov000_02169b78(var0);
	return 1;
}
