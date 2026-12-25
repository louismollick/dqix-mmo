#include <globaldefs.h>

extern "C" int GetScriptValueAsInt_ov017_021d60f4(void* value);
extern "C" void StopSoundEffect_0205eabc(void* manager, void* handle, int fadeDuration);
extern "C" void ClearSoundHandle_020bc078(int* handle);
extern int gEventScriptSoundHandles_ov001_02165958[16];
extern int gSoundEffectManager_02108760;

// USA: func_ov001_021635d0
extern "C" ARM int func_ov001_021635d0(void* arg0, int arg1) {
	unsigned int var0 = (unsigned int)GetScriptValueAsInt_ov017_021d60f4(arg0);
	if (var0 >= 16) {
		return 0;
	}
	int* var1 = &gEventScriptSoundHandles_ov001_02165958[var0];
	if (*var1 == 0) {
		return 0;
	}
	int var2 = 0;
	if (arg1 >= 2) {
		var2 = GetScriptValueAsInt_ov017_021d60f4((char*)arg0 + 8);
	}
	StopSoundEffect_0205eabc(&gSoundEffectManager_02108760, var1, var2);
	ClearSoundHandle_020bc078(var1);
	return 1;
}
