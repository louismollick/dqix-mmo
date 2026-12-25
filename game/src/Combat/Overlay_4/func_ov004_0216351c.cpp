#include <globaldefs.h>

struct Struct_ov004_0216351c { char unknown_0_[0x5c]; short page_5c_; short pageCount_5e_; };

// USA: GetMenuGridPage_ov004_0216351c
extern "C" ARM void GetMenuGridPage_ov004_0216351c(Struct_ov004_0216351c* grid, short* outPage, short* outPageCount) {
	*outPage = grid->page_5c_;
	*outPageCount = grid->pageCount_5e_;
}
