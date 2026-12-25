#include <globaldefs.h>

struct Struct_020546c8;
extern "C" void* GetBeffSpawnPlacement_02055090(struct Struct_020546c8* beffResource);

// USA: GetBeffSizeKeys_02055168
extern "C" ARM int GetBeffSizeKeys_02055168(struct Struct_020546c8* beffResource) {
    void* spawnPlacement = GetBeffSpawnPlacement_02055090(beffResource);
    if (spawnPlacement == NULL) return 0;
    return *(int*)spawnPlacement;
}
