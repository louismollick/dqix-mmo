#include <globaldefs.h>
#include "NitroSDK/Matrix.h"

// USA: SetCameraOrbitEasing_ov000_0216f1e4
extern "C" ARM void SetCameraOrbitEasing_ov000_0216f1e4(void* camera, int* targetOrbit, int easingDamping, int arg3) {
    *(Vector3i*)((char*)camera + 0x264) = *(Vector3i*)targetOrbit;
    *(int*)((char*)camera + 0x270) = easingDamping;
    *(int*)((char*)camera + 0x274) = arg3;
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
