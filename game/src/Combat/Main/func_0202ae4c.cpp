#include <globaldefs.h>
#include "std_library_functions.h"


extern "C" void __clear(void* arg0, int arg1);
struct LocalWireless_020fefec;
struct Struct_020feffc;
extern "C" ARM void func_0202baf4(struct LocalWireless_020fefec* arg0, struct Struct_020feffc* arg1);
extern "C" ARM int func_020d2f28(char* arg0, const char* arg1, int arg2);

extern char data_020ef7a0[];
extern struct LocalWireless_020fefec gLocalWireless_020fefec;

struct Struct_0202ae4c {
    char unknown_0_[0x3c];
    unsigned short unknown_3c_;
    char unknown_3e_[0xc];
    unsigned char unknown_4a_;
    char unknown_4b_[0x5];
    char unknown_50_[0x14];
    unsigned char unknown_64_;
};

// USA: func_0202ae4c
extern "C" ARM void func_0202ae4c(struct Struct_0202ae4c* arg0) {
    char var0[0x18];
    __clear(var0, 0x15);
    if (arg0->unknown_3c_ != 0 && arg0->unknown_4a_ == 0x24) {
        memcpy(var0, arg0->unknown_50_, arg0->unknown_64_);
    } else {
        func_020d2f28(var0, data_020ef7a0, 0x15);
    }
    func_0202baf4(&gLocalWireless_020fefec, (struct Struct_020feffc*)arg0);
}
