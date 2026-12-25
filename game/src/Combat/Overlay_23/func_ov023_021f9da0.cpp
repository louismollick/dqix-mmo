#include <globaldefs.h>

// USA: SetMenuGridCursorWrapped_ov023_021f9da0
extern "C" ARM void SetMenuGridCursorWrapped_ov023_021f9da0(void* grid, unsigned char isCursorWrapped) {
	*((unsigned char*)grid + 0x60) = isCursorWrapped;
}
