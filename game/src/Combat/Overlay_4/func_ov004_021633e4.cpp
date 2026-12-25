#include <globaldefs.h>

struct Struct_0204a120_2;
extern "C" void InitCamera_0202df68(void* camera);
extern "C" void InitKeyControlledCamera_020a2cf0(struct Struct_0204a120_2* camera);
extern "C" void InitFollowCamera_020a2010(void* storage);

// USA: ConstructFollowCamera_ov004_021633e4
extern "C" ARM void* ConstructFollowCamera_ov004_021633e4(void* camera) {
	InitCamera_0202df68(camera);
	InitKeyControlledCamera_020a2cf0((struct Struct_0204a120_2*)camera);
	InitFollowCamera_020a2010(camera);
	return camera;
}
