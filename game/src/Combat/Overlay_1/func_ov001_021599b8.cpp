#include <globaldefs.h>

extern int gSoundEffectManager_02108760;
extern int gEventActionSoundHandle_ov001_0216587c;
extern "C" void StopSound_0203acc8(void* manager, void* handle, int fadeDuration);

// USA: func_ov001_021599b8
extern "C" ARM int func_ov001_021599b8(void) {
    StopSound_0203acc8(&gSoundEffectManager_02108760, &gEventActionSoundHandle_ov001_0216587c, 0);
    return 0;
}
