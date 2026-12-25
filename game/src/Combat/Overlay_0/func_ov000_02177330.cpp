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
extern "C" void func_ov000_0217737c(void* arg0, void* arg1);

struct TextWindowManager_0205d5d0;
// USA: RefreshBattlePartyCommandMenuText_ov000_02177330
extern "C" ARM int RefreshBattlePartyCommandMenuText_ov000_02177330(void* battleUI) {
	void* text = *(void**)(GetMessageWindow_020421a0() + REGION_OFFSET_0);
	memset(text, 0, REGION_OFFSET_1);
	func_ov000_0217737c(battleUI, text);
#if defined(jpn)
	return SetTextWindowText_0205d5d0((TextWindowManager_0205d5d0*)((char*)battleUI + 0x188), 1, (int)text, 1);
#else
	return SetTextWindowText_0205d5d0((TextWindowManager_0205d5d0*)((char*)battleUI + 0x188), 1, (int)text, 1, 0);
#endif
}
