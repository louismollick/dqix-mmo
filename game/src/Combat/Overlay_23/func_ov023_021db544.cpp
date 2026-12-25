#include <globaldefs.h>

extern "C" void* FindLayoutGroup_ov023_021db4e4(void*, void*, int, int);

struct Struct_ov023_021db544 { char unknown_0_[0x8]; short x_8_; short y_a_; };

// USA: SetLayoutGroupPosition_ov023_021db544
extern "C" ARM void* SetLayoutGroupPosition_ov023_021db544(void* layout, void* groupId, int x, int y) {
	struct Struct_ov023_021db544* group = (struct Struct_ov023_021db544*)FindLayoutGroup_ov023_021db4e4(layout, groupId, x, y);
	if (group != 0) {
		group->x_8_ = (short)x;
		group->y_a_ = (short)y;
	}
	return group;
}
