#include <globaldefs.h>
#include "std_library_functions.h"


struct Struct_0203bdf4_2 {
    unsigned char unknown_0_[32];
    unsigned char unknown_20_[8];
};
struct Struct_0203bdf4 {
    void* unknown_0_;
    Struct_0203bdf4_2 unknown_4_[32];
};

extern Struct_0203bdf4* gSpriteTextManager_02105244;
extern "C" int func_020d2ff0(const char* arg0);
extern "C" void func_02042764(const unsigned char* arg0, char* arg1, int arg2);

// USA: func_0203c248
extern "C" ARM void func_0203c248(char* arg0, int arg1) {
    Struct_0203bdf4* var0 = gSpriteTextManager_02105244;
    Struct_0203bdf4_2* var1;
    short var2;
    if (var0 == NULL) return;
    var1 = var0->unknown_4_;
    var2 = *reinterpret_cast<short*>(arg0 + 0x14);
    if (var2 < 0) return;
    func_02042764(var1[var2].unknown_0_, reinterpret_cast<char*>(arg1), 0);
}
