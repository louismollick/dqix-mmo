#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Resource/Script.h"
#include "Filesystem/FileIO.h"

struct Struct_0201f040 {
    int unknown_0_;
    int unknown_4_;
    int unknown_8_;
    int unknown_c_;
    int unknown_10_;
    int unknown_14_;
    int unknown_18_;
    int unknown_1c_;
    int unknown_20_;
    int unknown_24_;
    int unknown_28_;
    char unknown_2c_[0x400];
    unsigned char unknown_42c_;
};

struct Struct_0201f040_2;
struct Struct_02013fb4;

struct Struct_0201f040_3;

#if defined(jpn)
void* LoadFileIntoMemory(const char*, void*, unsigned int*);
#else
#endif

struct Struct_02109d94_2 {
    unsigned char categoryMask_0_;
    char unknown_1_;
    unsigned short idFilterCount_2_;
    void* pTable_4_;
    void* pAllocator_8_;
    int pIdFilter_c_;
};
extern struct Struct_02109d94_2 data_02109d94;

extern int gAccoladeTablePath_020f1917;
extern int gAccoladeTableFileName_020f192c;
extern int data_020f18ec;

// USA: LoadAccoladeTable_020a13e4
extern "C" ARM void LoadAccoladeTable_020a13e4(void* table, void* allocator, int idFilter, unsigned short idFilterCount, unsigned char categoryMask) {
    if (allocator != 0) {
        int scriptSize;
        void* scriptData;
        data_02109d94.pTable_4_ = table;
        data_02109d94.pAllocator_8_ = allocator;
        data_02109d94.pIdFilter_c_ = idFilter;
        data_02109d94.idFilterCount_2_ = idFilterCount;
        data_02109d94.categoryMask_0_ = categoryMask;
        BackgroundLoader::AddLockGlobal();
        scriptSize = 0;
        #if defined(jpn)
        scriptData = LoadFileIntoMemory((const char*)&gAccoladeTablePath_020f1917, g_fileScratchSpace, (unsigned int*)&scriptSize);
#else
        scriptData = ExtractFileFromGP2((const char*)((const char*)&gAccoladeTablePath_020f1917), (const char*)((const char*)&gAccoladeTableFileName_020f192c), (unsigned int*)((unsigned int*)&scriptSize));
#endif
        if (scriptData != 0) {
            struct Struct_0201f040 runner;
            ((Script*)&runner)->Initialize();
            ((Script*)&runner)->SetOpcodeLookup((Script::OpcodeLookupEntry*)&data_020f18ec);
            ((Script*)((struct Struct_0201f040_2*)&runner))->Load((struct Struct_02013fb4*)scriptData, scriptSize);
            ((Script*)((struct Struct_0201f040_3*)&runner))->Execute();
        }
        BackgroundLoader::RemoveLockGlobal();
    }
}
