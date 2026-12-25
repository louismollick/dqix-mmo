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
extern "C" void BuildTacticsMemberListText_ov000_021777e4(void* battleUI, void* buffer);

struct TextWindowManager_0205d5d0;
// USA: RefreshBattleTacticsMemberMenuText_ov000_02177798
extern "C" ARM int RefreshBattleTacticsMemberMenuText_ov000_02177798(void* battleUI) {
	void* text = *(void**)(GetMessageWindow_020421a0() + REGION_OFFSET_0);
	memset(text, 0, REGION_OFFSET_1);
	BuildTacticsMemberListText_ov000_021777e4(battleUI, text);
#if defined(jpn)
	return SetTextWindowText_0205d5d0((TextWindowManager_0205d5d0*)((char*)battleUI + 0x188), 3, (int)text, 1);
#else
	return SetTextWindowText_0205d5d0((TextWindowManager_0205d5d0*)((char*)battleUI + 0x188), 3, (int)text, 1, 0);
#endif
}
