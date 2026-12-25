#include <globaldefs.h>

struct Camera_0202e6a8 {
    char unknown_0_[0x70];
    int yaw_70_;
};

extern "C" void SetCameraYaw_0202e6a8(struct Camera_0202e6a8*, int);

// USA: func_0202e784
extern "C" ARM void func_0202e784(struct Camera_0202e6a8* arg0, int arg1) {
    arg1 += arg0->yaw_70_;
    if ((float)arg1 < 0.0f) arg1 += 0x6488;
    if (arg1 > 0x6488) arg1 += -0x6488;
    SetCameraYaw_0202e6a8(arg0, arg1);
}
