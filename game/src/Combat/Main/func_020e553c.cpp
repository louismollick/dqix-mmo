#include <globaldefs.h>
#include "Filesystem/FileIO.h"

extern "C" int func_020e55c0(char* arg0, const char* arg1);
typedef int (*Type_020e0574)(char*, const char*, int);
void* LoadFileIntoMemory(const char*, void*, unsigned int*);


// USA: GetNAT_020e553c
extern "C" ARM int GetNAT_020e553c(void* natFilename, int* fileSize, int number, int gp2Path) {
    char path[0x40];
    if (natFilename == 0) {
        return 0;
    }
    *fileSize = 0;
    ((Type_020e0574)func_020e55c0)(path, (char*)natFilename, number);
    if (gp2Path == 0) {
        LoadFileIntoMemory(path, g_fileScratchSpace, (unsigned int*)fileSize);
        if (*fileSize != 0) {
            return (int)g_fileScratchSpace;
        }
    } else {
        void* fileData = ExtractFileFromGP2((const char*)((const char*)gp2Path), (const char*)(path), (unsigned int*)((unsigned int*)fileSize));
        if (fileData != 0) {
            return (int)fileData;
        }
    }
    return 0;
}
