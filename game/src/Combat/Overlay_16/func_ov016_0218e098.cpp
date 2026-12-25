#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Resource/Script.h"
#include "Filesystem/FileIO.h"

struct Struct_0201f040;

struct Struct_0201f040_2;
struct Struct_02013fb4;

struct Struct_0201f040_3;

void* LoadFileIntoMemory(const char*, void*, unsigned int*);

struct Struct_ov016_0218b5c4_4 {
    char unknown_0_[8];
    int pAllocator_8_;
};
extern struct Struct_ov016_0218b5c4_4* data_ov016_0219d1bc;
extern char gMovieListPath_ov016_0219d054[];
extern char data_ov016_0219d044[];

// USA: LoadMovieList_ov016_0218e098
extern "C" ARM void LoadMovieList_ov016_0218e098(struct Struct_ov016_0218b5c4_4* list, int allocator) {
    unsigned int fileSize;
    char script[0x430];

    list->pAllocator_8_ = allocator;
    data_ov016_0219d1bc = list;
    BackgroundLoader::AddLockGlobal();

    struct Struct_02013fb4* scriptFile = (struct Struct_02013fb4*)LoadFileIntoMemory(gMovieListPath_ov016_0219d054, g_fileScratchSpace, &fileSize);
    if (scriptFile != 0) {
        ((Script*)((struct Struct_0201f040*)script))->Initialize();
        ((Script*)script)->SetOpcodeLookup((Script::OpcodeLookupEntry*)data_ov016_0219d044);
        ((Script*)((struct Struct_0201f040_2*)script))->Load(scriptFile, fileSize);
        ((Script*)((struct Struct_0201f040_3*)script))->Execute();
    }
    BackgroundLoader::RemoveLockGlobal();
    list->pAllocator_8_ = 0;
}
