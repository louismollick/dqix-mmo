#define R(j,u) (u)
#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"

void* LoadFileIntoMemory(const char*, void*, unsigned int*);


// USA: LoadFileToScratchSpace_ov001_0215a750
extern "C" ARM unsigned int LoadFileToScratchSpace_ov001_0215a750(const char* path, void** outFile) {
    BackgroundLoader::AddLockGlobal();
    unsigned int length = 0;
    void* loadedFile = LoadFileIntoMemory(path, g_fileScratchSpace, &length);
    BackgroundLoader::RemoveLockGlobal();
    if (loadedFile == NULL) return 0;
    *outFile = g_fileScratchSpace;
    return length;
}
