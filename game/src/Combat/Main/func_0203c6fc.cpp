#include <globaldefs.h>

struct Struct_0203c6fc {
    char unknown_0_[0x24];
    unsigned char unknown_24_;
    char unknown_25_[3];
};

struct Struct_0203c108_2 {
    int unknown1_0_;
    struct Struct_0203c6fc unknown1_4_[32];
    char unknown_504_[0xE];
    unsigned short unknown_512_;
};

// USA: func_0203c6fc
extern "C" ARM void func_0203c6fc(struct Struct_0203c108_2* arg0, short arg1)
{
    struct Struct_0203c6fc* var0;
    int var1;
    if (arg1 < 0) {
        return;
    }
    var0 = &arg0->unknown1_4_[arg1];
    var1 = var0->unknown_24_;
    if (var1 == 0) {
        return;
    }
    var0->unknown_24_ = var1 - 1;
    if (((var1 - 1) & 0xff) == 0) {
        arg0->unknown_512_--;
    }
}
