#include <globaldefs.h>

extern "C" int LoadViewerPCModel_ov015_0218cc24(void* model, void* menuEntry);
extern "C" int LoadViewerDollModel_ov015_0218d50c(void* model, void* menuEntry);
extern "C" int LoadViewerMonsterModel_ov015_0218dbec(void* model, void* menuEntry);
extern "C" int LoadViewerNPCModel_ov015_0218df0c(void* model, void* menuEntry);
extern "C" int LoadViewerEffectModel_ov015_0218e02c(void* model, void* menuEntry);
extern "C" int LoadViewerCameraModel_ov015_0218e2a4(void* model, void* menuEntry);

// USA: func_ov015_0218f27c
extern "C" ARM int func_ov015_0218f27c(void* arg0, void* arg1) {
    int var0 = 1;
    unsigned char var1 = *(unsigned char*)((char*)arg0 + 0x1c);
    switch (var1) {
    case 0:
        var0 = LoadViewerPCModel_ov015_0218cc24(arg0, arg1);
        break;
    case 1:
        var0 = LoadViewerDollModel_ov015_0218d50c(arg0, arg1);
        break;
    case 3:
        var0 = LoadViewerMonsterModel_ov015_0218dbec(arg0, arg1);
        break;
    case 2:
        var0 = LoadViewerNPCModel_ov015_0218df0c(arg0, arg1);
        break;
    case 4:
        var0 = LoadViewerEffectModel_ov015_0218e02c(arg0, arg1);
        break;
    case 5:
        var0 = LoadViewerCameraModel_ov015_0218e2a4(arg0, arg1);
        break;
    case 6:
        var0 = LoadViewerCameraModel_ov015_0218e2a4(arg0, arg1);
        break;
    }
    return var0;
}
