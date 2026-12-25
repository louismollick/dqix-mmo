#include <globaldefs.h>

struct Struct_020bc180_2 { int startVolume_0_; int targetVolume_4_; int elapsed_8_; int duration_c_; };

// USA: AdvanceVolumeFade_020c0260
extern "C" ARM void AdvanceVolumeFade_020c0260(struct Struct_020bc180_2 *fade) {
    if (fade->elapsed_8_ < fade->duration_c_) {
        fade->elapsed_8_ = fade->elapsed_8_ + 1;
    }
}
