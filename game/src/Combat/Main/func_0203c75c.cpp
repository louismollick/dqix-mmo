#include <globaldefs.h>

extern "C" void DestroyArrayElements_0200ef44(void* elements, int elementCount, int elementSize, void* destructor);
extern "C" char* func_0203be78(char* arg0);
extern "C" void ResetSpriteTextManager_0203c304(char* spriteTextManager);

// USA: func_0203c75c
extern "C" ARM char* func_0203c75c(char* arg0) {
    ResetSpriteTextManager_0203c304(arg0 + 0x10);
    ResetSpriteTextManager_0203c304(arg0 + 0x10);
#if defined(jpn)
    DestroyArrayElements_0200ef44(arg0 + 0x14, 0x60, 0x10, (void*)func_0203be78);
#else
    DestroyArrayElements_0200ef44(arg0 + 0x14, 0x20, 0x28, (void*)func_0203be78);
#endif
    return arg0;
}
