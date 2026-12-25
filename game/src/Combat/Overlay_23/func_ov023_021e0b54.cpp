#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"

extern "C" void func_020df83c(void* arg0);

extern int data_020f2a1c;
extern int gItemDropFileName_020f2a28;

// USA: func_ov023_021e0b54
extern "C" ARM int func_ov023_021e0b54(void* arg0) {
 enum {Enum_ov023_021e0b54_1868=0x74c};
    int var0 = (int)BackgroundLoader::GetInstance();
    func_020df83c((char*)arg0 + 0x7c);
    *(int*)((char*)arg0 + Enum_ov023_021e0b54_1868) = ((BackgroundLoader*)(var0))->QueueLoadFileInGP2((const char*)(data_020f2a1c), (const char*)(gItemDropFileName_020f2a28), (SafeAllocator*)(0));

    return 0xe;
}
