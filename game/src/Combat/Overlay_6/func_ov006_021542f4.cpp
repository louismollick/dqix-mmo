#include <globaldefs.h>

extern "C" void InitFollowCamera_020a2010(void* storage);
extern "C" void SetCameraTarget_0202e5c8(unsigned char* camera, int x, int y, int z);
extern "C" void DisableCameraFollow_020a27a0(void* camera);
extern "C" void SetCameraOrbit_0202e5d8(void*, int, int, int);
extern "C" void UpdateCamera_0202e0a4(void*);

// USA: InitKrakPotCamera_ov006_021542f4
extern "C" ARM void InitKrakPotCamera_ov006_021542f4(void *camera) {
	if (!camera) return;
	InitFollowCamera_020a2010(camera);
	SetCameraTarget_0202e5c8((unsigned char*)camera, 0, 0xffffe171, 0);
	SetCameraOrbit_0202e5d8(camera, 0, 0x2eb8, 0xa000);
	UpdateCamera_0202e0a4(camera);
	DisableCameraFollow_020a27a0(camera);
}
