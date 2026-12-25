#include <globaldefs.h>

extern "C" void StopSound_0203acc8(void* manager, void* handle, int fadeDuration);

// USA: StopSoundEffect_0205eabc
extern "C" ARM void StopSoundEffect_0205eabc(void* manager, void* handle, int fadeDuration) {
    StopSound_0203acc8(manager, handle, fadeDuration);
}
