#include <globaldefs.h>

struct SoundEffectManager_0205e8ec;
extern "C" void ResetSoundEffects_0205e8ec(struct SoundEffectManager_0205e8ec*);
extern "C" void CloseSoundArchive_0203a950(void*);

// USA: ResetAndCloseSoundEffectArchive_0205e92c
extern "C" ARM void ResetAndCloseSoundEffectArchive_0205e92c(void* manager) {
    ResetSoundEffects_0205e8ec((struct SoundEffectManager_0205e8ec*)manager);
    CloseSoundArchive_0203a950(manager);
}
