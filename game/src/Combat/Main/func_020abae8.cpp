#include <globaldefs.h>
#include "std_library_functions.h"

extern "C" int ReadSaveMemory_02075910(int offset, void* destination, int length, int isAsync);
extern "C" int ComputeCRC32_01ff85b8(void* bytes, int length);
extern "C" void WriteSaveMemory_02075acc(int offset, void* source, int length, int isAsync);

struct Struct_020abae8 {
    int unknown_0_;
    char unknown_4_[0x50];
};

// USA: func_020abae8
extern "C" ARM int func_020abae8(int arg0) {
    int var0;
    if (!ReadSaveMemory_02075910(0, &var0, 1, 0)) return 0;

    struct Struct_020abae8 var1;
    memset(&var1, 0, 0x54);
    var1.unknown_0_ = ComputeCRC32_01ff85b8((char*)&var1 + 4, 0x50);
    WriteSaveMemory_02075acc(arg0 ? 0x8024 : 0x24, &var1, 0x54, 0);
    return 1;
}
