#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "std_library_functions.h"
#include "Filesystem/FileIO.h"

void* LoadFileIntoMemory(const char*, void*, unsigned int*);

extern "C" void func_0203fd5c(void* arg0, void* arg1, int arg2, void* arg3);

extern char gNPCSpritePathFormat_020efe50[];

// USA: LoadNPCSpriteData_0203fce0
extern "C" ARM void LoadNPCSpriteData_0203fce0(void* spriteData, char* spriteName, int allocator) {
    char path[0x80];
    char* nameEnd = spriteName + strlen(spriteName);
    if (nameEnd[-1] == 'r') {
        sprintf(path, gNPCSpritePathFormat_020efe50, spriteName);
        BackgroundLoader::AddLockGlobal();
        void* fileData = LoadFileIntoMemory(path, g_fileScratchSpace, (unsigned int*)0);
        if (fileData != NULL) {
            func_0203fd5c(spriteData, path, allocator, fileData);
        }
        BackgroundLoader::RemoveLockGlobal();
    }
}
