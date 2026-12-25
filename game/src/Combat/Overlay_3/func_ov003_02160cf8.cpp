#include <globaldefs.h>
#include "Resource/Brightness.h"
#include "Memory/SafeAllocator.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
enum { Enum_ov003_02160cf8_572 = 0x124 };
enum { Enum_ov003_02160cf8_792 = 0x200 };
enum { Enum_ov003_02160cf8_920 = 0x280 };
enum { Enum_ov003_02160cf8_796 = 0x204 };
enum { Enum_ov003_02160cf8_1124 = 0x28c };
enum { Enum_ov003_02160cf8_924 = 0x284 };
enum { Enum_ov003_02160cf8_1192 = 0x2d0 };
enum { Enum_ov003_02160cf8_1128 = 0x290 };
#else
enum { Enum_ov003_02160cf8_572 = 0x23c };
enum { Enum_ov003_02160cf8_792 = 0x318 };
enum { Enum_ov003_02160cf8_920 = 0x398 };
enum { Enum_ov003_02160cf8_796 = 0x31c };
enum { Enum_ov003_02160cf8_1124 = 0x464 };
enum { Enum_ov003_02160cf8_924 = 0x39c };
enum { Enum_ov003_02160cf8_1192 = 0x4a8 };
enum { Enum_ov003_02160cf8_1128 = 0x468 };
#endif

extern "C" void* func_020d6c00(void);
extern "C" void SetGlobalFlags_020466e4(unsigned int* globalFlags, unsigned int mask);
extern "C" void func_ov003_02161438(void* arg0);

struct Struct_ov003_02160cf8_2 {
	void* unknown_0_;
};

extern "C" void func_ov003_021672e4(struct Struct_ov003_02160cf8_2* arg0, int arg1, int arg2);
extern "C" void func_ov003_0216724c(struct Struct_ov003_02160cf8_2* arg0, SafeAllocator* arg1);
extern "C" int UpdateMemberInfoPanelLoad_ov003_0216759c(struct Struct_ov003_02160cf8_2* memberInfoPanel);

struct Struct_ov003_02160cf8 {
	char unknown_0_[Enum_ov003_02160cf8_572];
	SafeAllocator unknown_23c_;
	char unknown_250_[Enum_ov003_02160cf8_792 - Enum_ov003_02160cf8_572 - sizeof(SafeAllocator)];
	struct Struct_ov003_02160cf8_2* unknown_318_;
	char unknown_31c_[Enum_ov003_02160cf8_920 - Enum_ov003_02160cf8_796];
	void* unknown_398_;
	char unknown_39c_[Enum_ov003_02160cf8_1124 - Enum_ov003_02160cf8_924];
	unsigned int unknown_464_;
	char unknown_468_[Enum_ov003_02160cf8_1192 - Enum_ov003_02160cf8_1128];
	unsigned char unknown_4a8_;
};

// USA: func_ov003_02160cf8
extern "C" ARM int func_ov003_02160cf8(struct Struct_ov003_02160cf8* arg0) {
	GameResources* var0 = GetGameResources();
	void* var1 = func_020d6c00();
	int var2 = 0;

	if (arg0->unknown_4a8_ == 0) {
		SetSubBrightness(var0, -16, 8);
		arg0->unknown_4a8_++;
	} else if (arg0->unknown_4a8_ == 1) {
		if (IsSubBrightnessTransitionActive(var0) == 0) {
			SetGlobalFlags_020466e4((unsigned int*)var1, 1);
			arg0->unknown_23c_.Reset();
			func_ov003_021672e4(arg0->unknown_318_, 0, -1);
			arg0->unknown_318_->unknown_0_ = arg0->unknown_398_;
			func_ov003_0216724c(arg0->unknown_318_, &arg0->unknown_23c_);
			arg0->unknown_4a8_++;
		}
	} else if (arg0->unknown_4a8_ == 2) {
		if (UpdateMemberInfoPanelLoad_ov003_0216759c(arg0->unknown_318_) != 0) {
			func_ov003_02161438(arg0);
			arg0->unknown_4a8_++;
		}
	} else if (arg0->unknown_4a8_ == 3) {
		SetSubBrightness(var0, 0, 8);
		arg0->unknown_4a8_++;
	} else if (arg0->unknown_4a8_ == 4) {
		if (IsSubBrightnessTransitionActive(var0) == 0) {
			arg0->unknown_4a8_ = 0;
			var2 = 1;
			arg0->unknown_464_ &= ~0x400;
		}
	}
	return var2;
}
