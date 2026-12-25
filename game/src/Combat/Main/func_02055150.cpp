#include <globaldefs.h>

struct Struct_020546c8;
extern "C" void* GetBeffFile_02055080(struct Struct_020546c8* beffResource);

// USA: GetBeffParticleAngleKeys_02055150
extern "C" ARM void* GetBeffParticleAngleKeys_02055150(struct Struct_020546c8* beffResource) {
    void* beffFile = GetBeffFile_02055080(beffResource);
    if (beffFile == NULL) return NULL;
    return *(void**)((char*)beffFile + 0x20);
}
