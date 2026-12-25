#include <globaldefs.h>

struct Struct_0203a974_2;
extern "C" int SaveSoundHeapState_020bdac0(struct Struct_0203a974_2*);

// USA: SaveSoundHeapState_0203aa64
extern "C" ARM int SaveSoundHeapState_0203aa64(void* manager) {
    void* heap = *(void**)manager;
    if (heap == NULL) return 0;
    return SaveSoundHeapState_020bdac0((struct Struct_0203a974_2*)heap);
}
