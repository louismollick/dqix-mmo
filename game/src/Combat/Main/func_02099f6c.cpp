#include <globaldefs.h>
#if defined(jpn)
#define data_020f15c4 data_020f172c
#endif
#include "Filesystem/BackgroundLoader.h"
#include "std_library_functions.h"
#include "Resource/Script.h"
#include "Filesystem/FileIO.h"

struct Struct_0201f040;

struct Struct_0201f040_2;
struct Struct_02013fb4;

struct Struct_0201f040_3;

void* LoadFileIntoMemory(const char*, void*, unsigned int*);

extern char gWeaponPlacementPath_020f15d4[];
extern char data_020f15c4[];

// USA: LoadWeaponPlacements_02099f6c
extern "C" ARM void LoadWeaponPlacements_02099f6c(char* weaponPlacements) {
    int fileSize;
    char script[0x430];

    memset(weaponPlacements, 0, 0x150);
    BackgroundLoader::AddLockGlobal();

    struct Struct_02013fb4* fileData = (struct Struct_02013fb4*)LoadFileIntoMemory(gWeaponPlacementPath_020f15d4, g_fileScratchSpace, (unsigned int*)&fileSize);
    if (fileData != 0) {
        ((Script*)((struct Struct_0201f040*)script))->Initialize();
        ((Script*)script)->SetOpcodeLookup((Script::OpcodeLookupEntry*)data_020f15c4);
        ((Script*)((struct Struct_0201f040_2*)script))->Load(fileData, fileSize);
        ((Script*)((struct Struct_0201f040_3*)script))->Execute();
    }
    BackgroundLoader::RemoveLockGlobal();
}
