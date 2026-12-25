#include <globaldefs.h>

extern int gEventScriptSoundHandles_ov001_02165958[16];

// USA: FindFreeEventScriptSoundHandle_ov001_0215a818
extern "C" ARM int* FindFreeEventScriptSoundHandle_ov001_0215a818(int* soundHandleIndex) {
	int i;
	for (i = 0; i < 0x10; i++) {
		if (gEventScriptSoundHandles_ov001_02165958[i] == 0) {
			*soundHandleIndex = i;
			return &gEventScriptSoundHandles_ov001_02165958[i];
		}
	}
	return NULL;
}
