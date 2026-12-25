#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "GameState/GameState.h"
#include "Resource/StringList.h"

#if defined(jpn)
enum { Enum_ov012_02185f04_5000 = 0x1354, Enum_ov012_02185f04_132 = 0x7c, Enum_ov012_02185f04_4932 = 0x131c };
#else
enum { Enum_ov012_02185f04_5000 = 0x1388, Enum_ov012_02185f04_132 = 0x84, Enum_ov012_02185f04_4932 = 0x1344 };
#endif

struct StringTable_020dfec0;

// USA: LoadProfileTitleNames_ov012_02185f04
extern "C" ARM void LoadProfileTitleNames_ov012_02185f04(char* profileMenu) {
    GameState::GetInstance();
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    int taskId = *(int*)(profileMenu + Enum_ov012_02185f04_5000);
    void* fileData;
    unsigned int fileSize;
    backgroundLoader->GetLoadedFileByID(taskId, &fileData, &fileSize);
    ((SafeAllocator*)(profileMenu + Enum_ov012_02185f04_132))->Reset();
    ((StringList*)((StringTable_020dfec0*)(profileMenu + Enum_ov012_02185f04_4932)))->LoadFromMemory((SafeAllocator*)((SafeAllocator*)(profileMenu + Enum_ov012_02185f04_132)), (const void*)(fileData), fileSize);
    backgroundLoader->RemoveTask(*(int*)(profileMenu + Enum_ov012_02185f04_5000));
    *(int*)(profileMenu + Enum_ov012_02185f04_5000) = -1;
}
