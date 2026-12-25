#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"
#include "Memory/SafeAllocator.h"
#include "std_library_functions.h"

struct StringList_02072a68_2;
extern "C" void* FindStringInList_02072a68(StringList_02072a68_2* stringList, int stringId);
extern "C" void LoadStringList_020728ac(void* stringList, SafeAllocator* allocator, const void* scriptData, unsigned int scriptSize, int, int, int);

// USA: func_ov012_02185e18
extern "C" ARM void func_ov012_02185e18(char* arg0) {
    BackgroundLoader* var0 = BackgroundLoader::GetInstance();
    int var5 = *(int*)(arg0 + 0x1380);
    void* var6;
    unsigned int var7;
    var0->GetLoadedFileByID(var5, &var6, &var7);
    ((SafeAllocator*)(arg0 + 0x34))->Reset();
    LoadStringList_020728ac(arg0 + 0x133c, (SafeAllocator*)(arg0 + 0x34), var6, var7, 0, 0, 0);
    *(void**)(arg0 + 0x1378) = FindStringInList_02072a68((StringList_02072a68_2*)(arg0 + 0x133c), 0);
    var0->RemoveTask(*(int*)(arg0 + 0x1380));
    *(int*)(arg0 + 0x1380) = -1;
}
