#include <globaldefs.h>

extern "C" void* StopSoundSlot_020bc548(void* slot);

// USA: StopSoundHandle_020bc018
extern "C" ARM void* StopSoundHandle_020bc018(void* handle, int) {
    return StopSoundSlot_020bc548(*(void**)handle);
}
