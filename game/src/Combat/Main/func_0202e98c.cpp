#include <globaldefs.h>

struct Struct_0202e95c_2 {
    char unknown_0_[0x212];
    unsigned short panAngle_212_;
    unsigned short panSpeed_214_;
    unsigned short panUpdateCount_216_;
};

// USA: ResetCameraPan_0202e98c
extern "C" ARM void ResetCameraPan_0202e98c(struct Struct_0202e95c_2* camera) {
    camera->panAngle_212_ = 0;
    camera->panSpeed_214_ = 0;
    camera->panUpdateCount_216_ = 0;
}
