#include <globaldefs.h>

extern "C" void* SetCurrentSoundArchive_020bd42c(void* archive);
extern "C" void* StopSoundHandle_020bc018(void* handle, int fadeDuration);

// USA: StopSound_0203acc8
extern "C" ARM void StopSound_0203acc8(void* manager, void* handle, int fadeDuration) {
    if (*(int*)manager == 0) return;
    SetCurrentSoundArchive_020bd42c((char*)manager + 4);
    if (handle != NULL) {
        StopSoundHandle_020bc018(handle, fadeDuration);
    } else {
        StopSoundHandle_020bc018((char*)manager + 0x98, fadeDuration);
    }
}
