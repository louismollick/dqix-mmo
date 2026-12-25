#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Resource/StringList.h"


struct StringTable_0201099c_14;


extern int data_020f2a1c;
extern int data_020f2a20;


// USA: func_ov023_021e0c38
extern "C" ARM int func_ov023_021e0c38(void* arg0) {
 enum {Enum_ov023_021e0c38_1872=0x750};
    int var0 = (int)BackgroundLoader::GetInstance();
    ((StringList*)((struct StringTable_0201099c_14*)((char*)arg0 + 0xa4)))->Destroy();
    *(int*)((char*)arg0 + Enum_ov023_021e0c38_1872) = ((BackgroundLoader*)(var0))->QueueLoadFileInGP2((const char*)(data_020f2a1c), (const char*)(data_020f2a20), (SafeAllocator*)(0));

    return 0x3;
}
