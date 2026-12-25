#include "Combat/TryApplyElemFields.h"
#include <globaldefs.h>

#define REGION_OFFSET_0 0x5c
#define REGION_OFFSET_1 0x960

#include "std_library_functions.h"

extern "C" int GetMessageWindow_020421a0();
extern "C" void func_ov000_021775a4(void* arg0, void* arg1);

struct TextWindowManager_0205d5d0;
// USA: RefreshBattleMiscMenuText_ov000_02177558
extern "C" ARM int RefreshBattleMiscMenuText_ov000_02177558(void* battleUI) {
	void* text = *(void**)(GetMessageWindow_020421a0() + REGION_OFFSET_0);
	memset(text, 0, REGION_OFFSET_1);
	func_ov000_021775a4(battleUI, text);
	return SetTextWindowText_0205d5d0((TextWindowManager_0205d5d0*)((char*)battleUI + 0x188), 2, (int)text, 1, 0);
}
