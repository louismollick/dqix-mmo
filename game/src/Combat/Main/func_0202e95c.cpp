#include <globaldefs.h>

struct Struct_0202e95c_2;
extern "C" void ResetCameraPan_0202e98c(struct Struct_0202e95c_2* camera);

struct Struct_0202e95c {
    char unknown_0_[0x212];
    unsigned short panAngle_212_;
    unsigned short panSpeed_214_;
    unsigned short unknown_216_;
};

// USA: func_0202e95c
extern "C" ARM void func_0202e95c(Struct_0202e95c* arg0, short arg1, unsigned short arg2) {
    if (arg2 != 0) {
        arg0->panSpeed_214_ = arg1;
        arg0->unknown_216_ = arg2;
        return;
    }
    ResetCameraPan_0202e98c((struct Struct_0202e95c_2*)arg0);
    arg0->panAngle_212_ = arg1;
}
