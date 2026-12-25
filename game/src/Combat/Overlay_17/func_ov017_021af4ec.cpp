#include <globaldefs.h>
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void* func_020d6c00(void);
extern "C" int* GetNoticeQueue_020936f8(void);
struct Struct_0209494c;
extern "C" int func_0209494c(struct Struct_0209494c* arg0);
extern "C" void SetGlobalFlags_020466e4(unsigned int* globalFlags, unsigned int mask);
extern "C" void* func_0202ae18(void);
extern "C" void* func_0202ae24(void);
extern "C" void StopLocalWireless_0202b0f4(void* wireless);
extern "C" void ClearJoinRecord_ov017_02195748(unsigned char* gameResources);
extern "C" void func_ov017_02192594(unsigned char* arg0);
extern "C" void StopNoticeQueue_020939fc(unsigned char* noticeQueue);
struct Struct_0205e854;
extern "C" void* func_0205e854(struct Struct_0205e854* arg0);

struct Struct_ov017_021af4ec {
	unsigned char unknown_0_;
	unsigned char isFinished_1_;
	unsigned char unknown_2_[6];
	unsigned char step_8_;
	unsigned char unknown_9_[6];
	unsigned char joinResult_f_;
};

// USA: EndHostConnectionAfterErrorNotice_ov017_021af4ec
extern "C" ARM unsigned char EndHostConnectionAfterErrorNotice_ov017_021af4ec(Struct_ov017_021af4ec* task) {
#if defined(jpn)
 enum {Enum_ov017_021af4ec_17123=0x40c3, Enum_ov017_021af4ec_17122=0x40c2};
#else
 enum {Enum_ov017_021af4ec_17123=0x42e3, Enum_ov017_021af4ec_17122=0x42e2};
#endif
	unsigned int* globalFlags = (unsigned int*)func_020d6c00();
	struct Struct_0209494c* noticeQueue = (struct Struct_0209494c*)GetNoticeQueue_020936f8();
	if (func_0209494c(noticeQueue)) {
		SetGlobalFlags_020466e4(globalFlags, 0x20);
		int gameResources = (int)GetGameResources();
		void* wireless = func_0202ae18();
		struct Struct_0205e854* packetQueue = (struct Struct_0205e854*)func_0202ae24();
		task->joinResult_f_ = 0;
		SetFlags00((GameResources*)gameResources, 2);
		StopLocalWireless_0202b0f4(wireless);
		ClearJoinRecord_ov017_02195748((unsigned char*)gameResources);
		func_ov017_02192594((unsigned char*)gameResources);
		StopNoticeQueue_020939fc((unsigned char*)noticeQueue);
		func_0205e854(packetQueue);
		ClearFlags00((GameResources*)gameResources, 0x40);
		((unsigned char*)gameResources)[Enum_ov017_021af4ec_17123] = 0;
		((unsigned char*)gameResources)[Enum_ov017_021af4ec_17122] = 0;
		task->isFinished_1_ = 1;
	}
	return task->step_8_;
}
