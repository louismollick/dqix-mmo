#include <globaldefs.h>

extern "C" void SetCameraOrbitFromEye_0202eab8(void* camera);
struct Struct_0202ed7c;
extern "C" void StartAcceleratedCameraMotion_020a0d6c(struct Struct_0202ed7c*, int*, int*, int, int, int);

// USA: StartCameraOrbitMotion_0202edf8
extern "C" ARM void StartCameraOrbitMotion_0202edf8(char* camera, int targetOrbit, int initialSpeed, int maxSpeed, int acceleration) {
    SetCameraOrbitFromEye_0202eab8(camera);
    StartAcceleratedCameraMotion_020a0d6c((struct Struct_0202ed7c*)(camera + 0x1bc), (int*)(camera + 0x70), (int*)targetOrbit, initialSpeed, maxSpeed, acceleration);
}
