#include <globaldefs.h>


struct Struct_0203c05c_2 {
    char unknown_0_[0x22];
    short unknown_22_;
};

struct Struct_0203c05c {
    unsigned int unknown_0_;
    unsigned short unknown_4_;
    unsigned short unknown_6_;
};

extern "C" void func_0203c05c(struct Struct_0203c05c_2* arg0, struct Struct_0203c05c* arg1,
                                int arg2, int arg3, int arg4, int arg5);

struct Struct_0203c4d0 {
    unsigned char unknown_0_[0xc];
    unsigned int unknown_c_;
    unsigned short unknown_10_;
};

struct Struct_0203c4d0_2 {
    struct Struct_0203c05c* unknown_0_;
    unsigned char unknown_4_[0x4fc];
    struct Struct_0203c4d0 unknown_500_;
};

// USA: func_0203c4d0
extern "C" ARM void func_0203c4d0(void* arg0, short arg1, int arg2, int arg3, int arg4,
                                 int arg5) {
    struct Struct_0203c4d0_2* var5 = (struct Struct_0203c4d0_2*)arg0;
    int var6;

    if (arg1 < 0) {
        return;
    }

    if (var5->unknown_0_ == 0) {
        return;
    }

    var6 = (var5->unknown_500_.unknown_c_ >> 5) + arg5;
    var6 = var6 & 0xf;

    func_0203c05c(
        (struct Struct_0203c05c_2*)((char*)var5 + 4 + arg1 * 0x28),
        var5->unknown_0_ + var5->unknown_500_.unknown_10_,
        arg2, arg3, arg4,
        var6 & 0xf);

    var5->unknown_500_.unknown_10_ = var5->unknown_500_.unknown_10_ + 4;
    var5->unknown_500_.unknown_10_ = var5->unknown_500_.unknown_10_ & 0x7f;
}
