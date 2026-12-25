#include <globaldefs.h>

struct Struct_020beed8 { int startVolume_0_; int targetVolume_4_; int elapsed_8_; int duration_c_; };

// USA: ResetVolumeFade_020c01ec
extern "C" ARM void ResetVolumeFade_020c01ec(struct Struct_020beed8 *fade) {
    fade->startVolume_0_ = fade->targetVolume_4_ = 0;
    fade->elapsed_8_ = fade->duration_c_ = 0;
}
