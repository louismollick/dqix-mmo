#include <globaldefs.h>

struct Camera_0202e6a8 {
    char unknown_0_[0x70];
    int yaw_70_;
    int height_74_;
    int distance_78_;
};

extern "C" void SetCameraOrbit_0202e5d8(struct Camera_0202e6a8*, int, int, int);

// USA: SetCameraYaw_0202e6a8
extern "C" ARM void SetCameraYaw_0202e6a8(struct Camera_0202e6a8* camera, int yaw) {
    camera->yaw_70_ = yaw;
    SetCameraOrbit_0202e5d8(camera, yaw, camera->height_74_, camera->distance_78_);
}
