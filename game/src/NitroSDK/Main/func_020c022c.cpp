#include <globaldefs.h>

struct Struct_020bc180_2 { int startVolume_0_; int targetVolume_4_; int elapsed_8_; int duration_c_; };

// USA: GetVolumeFadeValue_020c022c
extern "C" ARM int GetVolumeFadeValue_020c022c(struct Struct_020bc180_2* fade) {
    if (fade->elapsed_8_ >= fade->duration_c_) {
        return fade->targetVolume_4_;
    }
    return fade->startVolume_0_ + fade->elapsed_8_ * (fade->targetVolume_4_ - fade->startVolume_0_) / fade->duration_c_;
}
