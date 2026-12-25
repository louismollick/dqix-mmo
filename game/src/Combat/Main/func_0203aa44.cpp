#include <globaldefs.h>

extern "C" void func_020bdb0c(void* arg0, int arg1);

// USA: RestoreInitialSoundHeapState_0203aa44
extern "C" ARM void RestoreInitialSoundHeapState_0203aa44(void* manager) {
    void* heap = *(void**)manager;
    if (heap == NULL) return;
    func_020bdb0c(heap, *(int*)((char*)manager + 0xa0));
}
