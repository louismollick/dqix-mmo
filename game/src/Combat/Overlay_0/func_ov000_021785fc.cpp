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
extern "C" void BuildBattleLineUpMenuText_ov000_02178648(void* battleUI, void* buffer);

struct TextWindowManager_0205d5d0;
// USA: RefreshBattleLineUpMenuText_ov000_021785fc
extern "C" ARM int RefreshBattleLineUpMenuText_ov000_021785fc(void* battleUI) {
	void* text = *(void**)(GetMessageWindow_020421a0() + REGION_OFFSET_0);
	memset(text, 0, REGION_OFFSET_1);
	BuildBattleLineUpMenuText_ov000_02178648(battleUI, text);
#if defined(jpn)
	return SetTextWindowText_0205d5d0((TextWindowManager_0205d5d0*)((char*)battleUI + 0x188), 8, (int)text, 1);
#else
	return SetTextWindowText_0205d5d0((TextWindowManager_0205d5d0*)((char*)battleUI + 0x188), 8, (int)text, 1, 0);
#endif
}
