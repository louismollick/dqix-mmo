#include <globaldefs.h>
#include "Graphics/Vector.h"

extern "C" void SetCameraOrbitFromArray_0202e694(void* camera, int* orbit);

struct Struct_ov000_0216f0d0 {
    char unknown_0_[0x70];
    Vector3i orbit_70_;
    char unknown_7c_[0x264 - 0x7c];
    Vector3i targetOrbit_264_;
    int easingDamping_270_;
};

// USA: UpdateCameraOrbitEasing_ov000_0216f0d0
extern "C" ARM void UpdateCameraOrbitEasing_ov000_0216f0d0(Struct_ov000_0216f0d0* camera) {
    if (camera->easingDamping_270_ <= 0) {
        return;
    }
    Vector3i orbit = camera->orbit_70_;
    fix32_t yawDifference = fix32SignedAngleDistance(orbit.x, camera->targetOrbit_264_.x);
    fix32_t heightDifference = camera->targetOrbit_264_.y - orbit.y;
    fix32_t distanceDifference = camera->targetOrbit_264_.z - orbit.z;
    if (fix32abs(yawDifference) < 0x28 && fix32abs(heightDifference) < 0x28 && fix32abs(distanceDifference) < 0x28) {
        orbit = camera->targetOrbit_264_;
        camera->easingDamping_270_ = 0;
    } else {
        fix32_t stepFraction = 0x1000 - camera->easingDamping_270_;
        yawDifference = FIX32_MULTIPLY(yawDifference, stepFraction);
        orbit.x = fix32ReduceAngle0To2Pi(orbit.x + yawDifference);
        heightDifference = FIX32_MULTIPLY(heightDifference, stepFraction);
        orbit.y += heightDifference;
        distanceDifference = FIX32_MULTIPLY(distanceDifference, stepFraction);
        orbit.z += distanceDifference;
    }
    SetCameraOrbitFromArray_0202e694(camera, (int*)&orbit);
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
