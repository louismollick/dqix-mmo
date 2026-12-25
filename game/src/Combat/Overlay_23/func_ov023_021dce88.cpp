#include <globaldefs.h>

// USA: ClearItemInfoPanelTexts_ov023_021dce88
extern "C" ARM void ClearItemInfoPanelTexts_ov023_021dce88(void* panel) {
	for (int i = 0; i < 3; i++) {
		*(int*)((char*)panel + i * 4
#if defined(jpn)
            + 0x700
#else
            + 0x784
#endif
) = 0;
	}
}
