#include <globaldefs.h>

struct Struct_ov023_021f65b4 { char unknown_0_[0x5c]; unsigned short page_5c_; unsigned short pageCount_5e_; };

extern "C" struct Struct_ov023_021f65b4* func_ov023_021f6524(void* arg0, void* arg1);

// USA: SetMenuGridPageNumbers_ov023_021f65b4
extern "C" ARM void SetMenuGridPageNumbers_ov023_021f65b4(void* menu, void* gridId, short page, short pageCount) {
	struct Struct_ov023_021f65b4* grid = func_ov023_021f6524(menu, gridId);
	if (grid != 0) {
		grid->page_5c_ = page;
		grid->pageCount_5e_ = pageCount;
	}
}
