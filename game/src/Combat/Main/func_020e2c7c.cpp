#include <globaldefs.h>
typedef void (*Type_020e2bd8)(int, int);
extern Type_020e2bd8 gSetWindowInsideLayersProcs_020f2c04[][2];
extern Type_020e2bd8 gSetWindowOutsideLayersProcs_020f2be4[];
struct DisplayWindow_020e2bd8_2 {
    unsigned char unknown_0_;
    unsigned char isSubScreen_1_;
    unsigned char windowIndex_2_;
    unsigned char unknown_3_;
    int insideLayers_4_;
    int isInsideEffectEnabled_8_;
    int outsideLayers_c_;
    int isOutsideEffectEnabled_10_;
};
// USA: ApplyDisplayWindowLayers_020e2c7c
extern "C" ARM void ApplyDisplayWindowLayers_020e2c7c(struct DisplayWindow_020e2bd8_2* displayWindow) {
    gSetWindowInsideLayersProcs_020f2c04[displayWindow->isSubScreen_1_][displayWindow->windowIndex_2_](displayWindow->insideLayers_4_, displayWindow->isInsideEffectEnabled_8_);
    gSetWindowOutsideLayersProcs_020f2be4[displayWindow->isSubScreen_1_](displayWindow->outsideLayers_c_, displayWindow->isOutsideEffectEnabled_10_);
}
