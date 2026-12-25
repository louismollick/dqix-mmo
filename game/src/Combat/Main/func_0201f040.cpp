#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Resource/Script.h"
#include "Filesystem/FileIO.h"

struct Struct_0201f040;

struct Struct_0201f040_2;
struct Struct_02013fb4;

struct Struct_0201f040_3;


extern char gBMDJScriptOpcodes_020ef418;

struct Struct_020fdc40_7 {
    int unknown_0_;
    void* pAllocator_4_;
    void* pBMDJData_8_;
};
extern struct Struct_020fdc40_7 data_020fdc40;

// USA: RunBMDJScript_0201f040
extern "C" ARM void RunBMDJScript_0201f040(void* bmdjData, void* allocator, struct Struct_02013fb4* fileData, unsigned int fileSize) {
    unsigned int loadSize = fileSize;
    int isLoaderLocked = 0;
    struct Struct_02013fb4* scriptData = fileData;
    char script[0x430];

    if (scriptData == NULL) {
        int path;
        BackgroundLoader::AddLockGlobal();
        path = isLoaderLocked;
        isLoaderLocked = 1;
        scriptData = (struct Struct_02013fb4*)LoadFileIntoMemory((const char*)path, &g_fileScratchSpace, &loadSize);
    }
    if (scriptData != NULL) {
        data_020fdc40.pAllocator_4_ = allocator;
        data_020fdc40.pBMDJData_8_ = bmdjData;
        ((Script*)((struct Struct_0201f040*)script))->Initialize();
        ((Script*)script)->SetOpcodeLookup((Script::OpcodeLookupEntry*)&gBMDJScriptOpcodes_020ef418);
        ((Script*)((struct Struct_0201f040_2*)script))->Load(scriptData, loadSize);
        ((Script*)((struct Struct_0201f040_3*)script))->Execute();
        data_020fdc40.pBMDJData_8_ = 0;
        data_020fdc40.pAllocator_4_ = 0;
    }
    if (isLoaderLocked) {
        BackgroundLoader::RemoveLockGlobal();
    }
}
