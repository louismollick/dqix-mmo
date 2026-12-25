#include <globaldefs.h>

struct TextWindowManager_0205d2bc;
extern "C" void CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc(struct TextWindowManager_0205d2bc*);
extern "C" void RefreshInnWindowText_ov003_0215db2c(void* inn);

#if defined(jpn)
enum { Enum_ov003_0215ca68_956 = 0x3d4, Enum_ov003_0215ca68_152 = 0xb0 };
#else
enum { Enum_ov003_0215ca68_956 = 0x3bc, Enum_ov003_0215ca68_152 = 0x98 };
#endif
struct Struct_ov003_0215ca68 { char unknown_0_[Enum_ov003_0215ca68_956]; unsigned char state_3bc_; };

// USA: CopyInnWindowsToVRAM_ov003_0215ca68
extern "C" ARM void CopyInnWindowsToVRAM_ov003_0215ca68(struct Struct_ov003_0215ca68* inn) {
	if (inn->state_3bc_ == 0) return;
	CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc((struct TextWindowManager_0205d2bc*)((char*)inn + Enum_ov003_0215ca68_152));
	RefreshInnWindowText_ov003_0215db2c(inn);
}
