#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Resource/StringList.h"


struct StringTable_0201099c_14;


extern int data_020f2a1c;
extern int gAreaNamesFileName_020f2a10;


// USA: func_ov023_021e0a48
extern "C" ARM int func_ov023_021e0a48(void* arg0) {
 enum {Enum_ov023_021e0a48_1864=0x748};
    int var0 = (int)BackgroundLoader::GetInstance();
    ((StringList*)((struct StringTable_0201099c_14*)((char*)arg0 + 0x8c)))->Destroy();
    *(int*)((char*)arg0 + Enum_ov023_021e0a48_1864) = ((BackgroundLoader*)(var0))->QueueLoadFileInGP2((const char*)(data_020f2a1c), (const char*)(gAreaNamesFileName_020f2a10), (SafeAllocator*)(0));

    return 0xc;
}
