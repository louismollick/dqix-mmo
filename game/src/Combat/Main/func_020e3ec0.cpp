#include <globaldefs.h>

struct VocationLevelTask_020e3b8c_2;
extern "C" void ResetVocationLevelTask_020e3c34(VocationLevelTask_020e3b8c_2* task);

struct Struct_020e3ec0 {
    unsigned char unknown_0_;
    unsigned char unknown_1_;
};

// USA: func_020e3ec0
extern "C" ARM void func_020e3ec0(Struct_020e3ec0* arg0) {
    ResetVocationLevelTask_020e3c34((VocationLevelTask_020e3b8c_2*)arg0);
    arg0->unknown_1_ = 1;
}
