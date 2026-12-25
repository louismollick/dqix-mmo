#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"

extern "C" void func_020df83c(void* arg0);

#if defined(jpn)
extern int data_020f2cb0;
#else
extern int data_020f2a1c;
#endif
extern int gItemPlaceFileName_020f2b68;

// USA: func_ov023_021e07f8
extern "C" ARM int func_ov023_021e07f8(void* arg0) {
#if defined(jpn)
 enum {Enum_ov023_021e07f8_1728=0x6c0};
#else
 enum {Enum_ov023_021e07f8_1860=0x744};
#endif
    int var0 = (int)BackgroundLoader::GetInstance();
    func_020df83c((char*)arg0 + 0x6c);
#if defined(jpn)
    *(int*)((char*)arg0 + Enum_ov023_021e07f8_1728) = ((BackgroundLoader*)(var0))->QueueLoadFileInGP2((const char*)(data_020f2cb0), (const char*)(gItemPlaceFileName_020f2b68), (SafeAllocator*)(0));
#else
    *(int*)((char*)arg0 + Enum_ov023_021e07f8_1860) = ((BackgroundLoader*)(var0))->QueueLoadFileInGP2((const char*)(data_020f2a1c), (const char*)(gItemPlaceFileName_020f2b68), (SafeAllocator*)(0));
#endif

    return 0xa;
}
