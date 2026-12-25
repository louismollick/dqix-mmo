#include <globaldefs.h>

struct Struct_020546c8;
extern "C" void* GetBeffFile_02055080(struct Struct_020546c8* beffResource);

// USA: GetBeffSpawnPlacement_02055090
extern "C" ARM void* GetBeffSpawnPlacement_02055090(struct Struct_020546c8* beffResource) {
    void* beffFile = GetBeffFile_02055080(beffResource);
    if (beffFile == NULL) return NULL;
    return *(void**)beffFile;
}
