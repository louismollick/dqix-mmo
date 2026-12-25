#include <globaldefs.h>
#if defined(jpn)
#define data_020f1b04 data_020f1c7c
#endif
#include "Filesystem/BackgroundLoader.h"
#include "Resource/Script.h"
#include "Filesystem/FileIO.h"

struct Struct_0201f040;

struct Struct_0201f040_2;
struct Struct_02013fb4;

struct Struct_0201f040_3;


extern char gPartyMemberColorPalettePath_020f1b14;
extern char data_020f1b04;

// USA: LoadPartyMemberColorPalettes_020a6194
extern "C" ARM void LoadPartyMemberColorPalettes_020a6194(void*) {
    int fileSize;
    char script[0x430];
    int fileData;

    BackgroundLoader::AddLockGlobal();
    fileSize = 0;
    fileData = (int)(LoadFileIntoMemory(&gPartyMemberColorPalettePath_020f1b14, &g_fileScratchSpace, (unsigned int*)&fileSize));
    if (fileData != 0) {
        ((Script*)((struct Struct_0201f040*)script))->Initialize();
        ((Script*)script)->SetOpcodeLookup((Script::OpcodeLookupEntry*)&data_020f1b04);
        ((Script*)((struct Struct_0201f040_2*)script))->Load((struct Struct_02013fb4*)fileData, fileSize);
        ((Script*)((struct Struct_0201f040_3*)script))->Execute();
    }
    BackgroundLoader::RemoveLockGlobal();
}
