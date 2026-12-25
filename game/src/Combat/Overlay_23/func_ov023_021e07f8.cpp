#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"

extern "C" void func_020df83c(void* arg0);

extern int data_020f2a1c;
extern int gItemPlaceFileName_020f2b68;

// USA: func_ov023_021e07f8
extern "C" ARM int func_ov023_021e07f8(void* arg0) {
 enum {Enum_ov023_021e07f8_1860=0x744};
    int var0 = (int)BackgroundLoader::GetInstance();
    func_020df83c((char*)arg0 + 0x6c);
    *(int*)((char*)arg0 + Enum_ov023_021e07f8_1860) = ((BackgroundLoader*)(var0))->QueueLoadFileInGP2((const char*)(data_020f2a1c), (const char*)(gItemPlaceFileName_020f2b68), (SafeAllocator*)(0));

    return 0xa;
}
