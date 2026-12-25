#include <globaldefs.h>

struct MenuGrid_ov011_02186cb8 {
	char unknown_0_[0x44];
	short cancelScriptEntryId_44_;
};

// USA: SetMenuGridCancelScriptEntry_ov023_021f9c58
extern "C" ARM void SetMenuGridCancelScriptEntry_ov023_021f9c58(MenuGrid_ov011_02186cb8* grid, unsigned short entryId) {
	grid->cancelScriptEntryId_44_ = entryId;
}
