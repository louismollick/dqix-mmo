#include <globaldefs.h>

extern "C" void* StopSoundSlot_020bc548(void* slot, int fadeDuration);

// USA: StopSoundHandle_020bc018
extern "C" ARM void* StopSoundHandle_020bc018(void* handle, int fadeDuration) {
    return StopSoundSlot_020bc548(*(void**)handle, fadeDuration);
}
