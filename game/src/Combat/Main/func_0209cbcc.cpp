#include <globaldefs.h>
#if defined(jpn)
#define data_020f1718 data_020f1880
#endif
#include "Filesystem/BackgroundLoader.h"
#include "Resource/Script.h"
#include "Filesystem/FileIO.h"

struct Struct_0201f040;

struct Struct_0201f040_2;
struct Struct_02013fb4;

struct Struct_0201f040_3;

extern char gZoneMusicOverridePath_020f1744;
extern char data_020f1718;

// USA: LoadZoneMusicOverrides_0209cbcc
extern "C" ARM void LoadZoneMusicOverrides_0209cbcc(void*) {
    int fileSize;
    char runner[0x430];

    BackgroundLoader::AddLockGlobal();
    if (LoadFileIntoMemory(&gZoneMusicOverridePath_020f1744, &g_fileScratchSpace, (unsigned int*)&fileSize) != 0) {
        ((Script*)((struct Struct_0201f040*)runner))->Initialize();
        ((Script*)runner)->SetOpcodeLookup((Script::OpcodeLookupEntry*)&data_020f1718);
        ((Script*)((struct Struct_0201f040_2*)runner))->Load((struct Struct_02013fb4*)&g_fileScratchSpace, fileSize);
        ((Script*)((struct Struct_0201f040_3*)runner))->Execute();
    }
    BackgroundLoader::RemoveLockGlobal();
}
