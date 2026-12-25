#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Resource/Script.h"
#include "Filesystem/FileIO.h"

struct Struct_0201f040;

struct Struct_0201f040_2;
struct Struct_02013fb4;

struct Struct_0201f040_3;

void* LoadFileIntoMemory(const char*, void*, unsigned int*);

extern int data_020f0cc8;

struct Struct_02108db0_3 {
    unsigned char skippedStringCount_0_;
    char unknown_1_;
    unsigned short idFilterCount_2_;
    void* pDestination_4_;
    void* pIdFilter_8_;
    int pAllocator_c_;
    void* pStringList_10_;
};
extern struct Struct_02108db0_3 data_02108db0;

// USA: LoadStringByIdFromFile_020727f8
extern "C" ARM void LoadStringByIdFromFile_020727f8(void* stringList, const char* path, int stringId, void* destination, unsigned char skippedStringCount) {
    unsigned int fileSize;
    char script[0x430];

    BackgroundLoader::AddLockGlobal();

    struct Struct_02013fb4* fileData = (struct Struct_02013fb4*)LoadFileIntoMemory(path, g_fileScratchSpace, &fileSize);
    if (fileData != 0) {
        data_02108db0.pStringList_10_ = stringList;
        data_02108db0.pAllocator_c_ = 0;
        data_02108db0.pIdFilter_8_ = &stringId;
        data_02108db0.idFilterCount_2_ = 1;
        data_02108db0.pDestination_4_ = destination;
        data_02108db0.skippedStringCount_0_ = skippedStringCount;

        ((Script*)((struct Struct_0201f040*)script))->Initialize();
        ((Script*)script)->SetOpcodeLookup((Script::OpcodeLookupEntry*)&data_020f0cc8);
        ((Script*)((struct Struct_0201f040_2*)script))->Load(fileData, fileSize);
        ((Script*)((struct Struct_0201f040_3*)script))->Execute();
    }
    BackgroundLoader::RemoveLockGlobal();
}
