#include "Combat/TryApplyElemFields.h"
#include <globaldefs.h>

#if defined(jpn)
#define REGION_OFFSET_0 0x28
#define REGION_OFFSET_1 0x800
#else
#define REGION_OFFSET_0 0x5c
#define REGION_OFFSET_1 0x960
#endif

#include "std_library_functions.h"

extern "C" int GetMessageWindow_020421a0();
extern "C" void BuildPartyMemberWeaponListText_ov000_02177d04(void* battleUI, void* buffer);

struct TextWindowManager_0205d5d0;
// USA: func_ov000_02177cb8
extern "C" ARM int func_ov000_02177cb8(void* arg0) {
	void* var0 = *(void**)(GetMessageWindow_020421a0() + REGION_OFFSET_0);
	memset(var0, 0, REGION_OFFSET_1);
	BuildPartyMemberWeaponListText_ov000_02177d04(arg0, var0);
#if defined(jpn)
	return SetTextWindowText_0205d5d0((TextWindowManager_0205d5d0*)((char*)arg0 + 0x188), 5, (int)var0, 1);
#else
	return SetTextWindowText_0205d5d0((TextWindowManager_0205d5d0*)((char*)arg0 + 0x188), 5, (int)var0, 1, 0);
#endif
}
