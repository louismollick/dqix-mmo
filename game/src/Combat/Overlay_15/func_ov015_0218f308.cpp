#include <globaldefs.h>

extern "C" void LoadViewerPCAnimations_ov015_0218c538(void *model, int motionFileName);
extern "C" void LoadViewerExtraMotion_ov015_0218cb2c(void *model, int motionFileName);

// USA: LoadViewerModelMotion_ov015_0218f308
extern "C" ARM void LoadViewerModelMotion_ov015_0218f308(void *model, int motionFileName) {
    switch (*((unsigned char *)model + 0x1c)) {
    case 0:
        LoadViewerPCAnimations_ov015_0218c538(model, motionFileName);
        break;
    case 2:
        LoadViewerExtraMotion_ov015_0218cb2c(model, motionFileName);
        break;
    case 3:
        LoadViewerExtraMotion_ov015_0218cb2c(model, motionFileName);
        break;
    }
}
