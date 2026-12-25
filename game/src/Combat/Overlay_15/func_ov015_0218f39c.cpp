#include <globaldefs.h>
#include "World/Object3D.h"

struct Struct_0200fd90;

struct Struct_ov015_0218f39c {
	char unknown_0_[0x1c];
	unsigned char modelType_1c_;
	char unknown_1d_[0x24 - 0x1d];
	struct Struct_0200fd90* pModelObjects_24_;
};

// USA: GetViewerAnimationRecord_ov015_0218f39c
extern "C" ARM void* GetViewerAnimationRecord_ov015_0218f39c(struct Struct_ov015_0218f39c* model, const char* animationName) {
	unsigned char modelType = model->modelType_1c_;
	switch (modelType) {
	case 0:
	case 1:
		return ((Object3D*)model->pModelObjects_24_)->GetLoadedAnimationRecord(animationName);
	default:
		return ((Object3D*)model->pModelObjects_24_)->GetLoadedAnimationRecord(animationName);
	}
}
