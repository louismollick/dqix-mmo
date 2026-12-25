#if defined(jpn)
#define R(j,u) (j)
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"

void* LoadFileIntoMemory(const char*, void*, unsigned int*);


// USA: LoadFileToScratchSpace_ov001_0215a750
extern "C" ARM unsigned int LoadFileToScratchSpace_ov001_0215a750(const char* path, void** outFile) {
    BackgroundLoader::AddLockGlobal();
    unsigned int length = 0;
    void* loadedFile = LoadFileIntoMemory(path, g_fileScratchSpace, &length);
    if (loadedFile == NULL) return 0;
    BackgroundLoader::RemoveLockGlobal();
    *outFile = g_fileScratchSpace;
    return length;
}
