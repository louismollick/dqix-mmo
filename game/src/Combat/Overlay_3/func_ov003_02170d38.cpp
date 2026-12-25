#include <globaldefs.h>
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif
#if defined(jpn)
enum { Enum_ov003_02170d38_17556 = 0x41e4 };
#else
enum { Enum_ov003_02170d38_17556 = 0x4494 };
#endif

extern "C" void func_0202ae18();
extern "C" void StopLocalWireless_0202b0f4();
extern "C" void QueueZoneReload_ov017_0219bd1c(int isPrepended, int loadFlags, int isInsertedAfterHead, int isQuestersRestLevelApplied);

// USA: StopCanvassingWireless_ov003_02170d38
extern "C" ARM void StopCanvassingWireless_ov003_02170d38(char*) {
	func_0202ae18();
	StopLocalWireless_0202b0f4();
	*(int*)((char*)GetGameResources() + Enum_ov003_02170d38_17556) = 0;
	GameResources* gameResources = GetGameResources();
	ClearFlags04(gameResources, 2);
	ClearFlags00(gameResources, 4);
	QueueZoneReload_ov017_0219bd1c(1, 0, 0, 0);
}
