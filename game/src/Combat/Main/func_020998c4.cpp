#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Resource/Script.h"
#include "Filesystem/FileIO.h"

struct Struct_0201f040;

struct Struct_0201f040_2;
struct Struct_02013fb4;

struct Struct_0201f040_3;

void* LoadFileIntoMemory(const char*, void*, unsigned int*);

struct Struct_020995c0;
extern struct Struct_020995c0* data_02109924;

extern char gMapListPath_020f155c[];
extern char data_020f1524[];

// USA: LoadMapList_020998c4
extern "C" ARM void LoadMapList_020998c4(struct Struct_020995c0* mapList) {
    int fileSize;
    char script[0x430];

    BackgroundLoader::AddLockGlobal();

    struct Struct_02013fb4* fileData = (struct Struct_02013fb4*)LoadFileIntoMemory(gMapListPath_020f155c, g_fileScratchSpace, (unsigned int*)&fileSize);
    if (fileData != 0) {
        data_02109924 = mapList;
        ((Script*)((struct Struct_0201f040*)script))->Initialize();
        ((Script*)script)->SetOpcodeLookup((Script::OpcodeLookupEntry*)data_020f1524);
        ((Script*)((struct Struct_0201f040_2*)script))->Load(fileData, fileSize);
        ((Script*)((struct Struct_0201f040_3*)script))->Execute();
        data_02109924 = 0;
    }
    BackgroundLoader::RemoveLockGlobal();
}
