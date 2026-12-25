#include <globaldefs.h>

struct Struct_020bc2f0 {
    char unknown_0_[8];
    int elapsed_8_;
    int duration_c_;
};

// USA: IsVolumeFadeFinished_020c0278
extern "C" ARM int IsVolumeFadeFinished_020c0278(struct Struct_020bc2f0* fade) {
    return fade->elapsed_8_ >= fade->duration_c_;
}
