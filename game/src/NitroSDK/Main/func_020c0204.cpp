#include <globaldefs.h>

struct Struct_020bc180_2 { int startVolume_0_; int targetVolume_4_; int elapsed_8_; int duration_c_; };

extern "C" int GetVolumeFadeValue_020c022c(struct Struct_020bc180_2* fade);

// USA: StartVolumeFade_020c0204
extern "C" ARM void StartVolumeFade_020c0204(struct Struct_020bc180_2* fade, int targetVolume, int fadeDuration) {
    fade->startVolume_0_ = GetVolumeFadeValue_020c022c(fade);
    fade->targetVolume_4_ = targetVolume;
    fade->duration_c_ = fadeDuration;
    fade->elapsed_8_ = 0;
}
