#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Resource/Script.h"
#include "Memory/SafeAllocator.h"
#include "Combat/MapDisplay.h"

struct Struct_020fdc4c_6 {
    unsigned short unknown_0_;
    unsigned short unknown_2_;
};

unsigned int data_020fdc58;
SafeAllocator* data_020fdc54;
#if !defined(jpn)
char* data_020fdc50;
#endif
Struct_020fdc4c_6 data_020fdc4c;
char* data_020fdc5c;

#if defined(jpn)
#define data_020ef510 data_020ef3f4
#endif
extern Script::OpcodeLookupEntry data_020ef510[];

// USA: RunMinimapScript_02020c18
extern "C" ARM void RunMinimapScript_02020c18(Struct_02020554* subScreenDisplay, Type_02020aec loadTaskId, SafeAllocator* allocator) {
    Script runner;
    void* fileData;
    unsigned int fileSize;
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    void* loadedData = 0;
    unsigned int loadedSize = 0;
#if defined(jpn)
    loader->GetLoadedFileByID(loadTaskId, &loadedData, &loadedSize);
#else
    loader->GetLoadedFileByID(*loadTaskId, &loadedData, &loadedSize);
#endif
    fileSize = loadedSize;
    data_020fdc5c = (char*)subScreenDisplay;
    fileData = loadedData;
    data_020fdc54 = allocator;
    runner.Initialize();
    runner.SetOpcodeLookup(data_020ef510);
    runner.Load(fileData, fileSize);
    runner.Execute();
#if defined(jpn)
    BackgroundLoader::GetInstance()->RemoveTask(loadTaskId);
#else
    BackgroundLoader::GetInstance()->RemoveTask(*loadTaskId);
    *loadTaskId = -1;
#endif
}

void force_data_into_file_section(void)
{
    data_020fdc4c.unknown_0_ = 0;
#if !defined(jpn)
    data_020fdc50 = 0;
#endif
    data_020fdc58 = 0;
}
