#include <globaldefs.h>

struct Struct_0203a950;
extern "C" void DestroySoundHeap_020bd984(struct Struct_0203a950*);
extern "C" void ResetSoundManager_0203a914(void*);

// USA: CloseSoundArchive_0203a950
extern "C" ARM void CloseSoundArchive_0203a950(void* manager) {
    void* heap = *(void**)manager;
    if (heap != NULL) {
        DestroySoundHeap_020bd984((struct Struct_0203a950*)heap);
    }
    ResetSoundManager_0203a914(manager);
}
