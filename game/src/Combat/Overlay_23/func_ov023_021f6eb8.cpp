#include <globaldefs.h>

extern "C" void ResetOutsideTouchAction_ov023_021f6788(void* action);

// USA: ClearMenuOutsideTouchAction_ov023_021f6eb8
extern "C" ARM void ClearMenuOutsideTouchAction_ov023_021f6eb8(void* objectList, int index) {
	if (index >= 3) return;
	ResetOutsideTouchAction_ov023_021f6788((char*)objectList + 0x30 + index * 0x16);
}
