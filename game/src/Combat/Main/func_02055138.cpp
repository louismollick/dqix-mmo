#include <globaldefs.h>

struct Struct_020546c8;
extern "C" void* GetBeffFile_02055080(struct Struct_020546c8* beffResource);

// USA: GetBeffParticleScaleKeys_02055138
extern "C" ARM void* GetBeffParticleScaleKeys_02055138(struct Struct_020546c8* beffResource) {
    void* beffFile = GetBeffFile_02055080(beffResource);
    if (beffFile == NULL) return NULL;
    return *(void**)((char*)beffFile + 0x1c);
}
