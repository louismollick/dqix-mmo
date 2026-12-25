#include <globaldefs.h>

struct Struct_020bc180_2;
extern "C" void StartVolumeFade_020c0204(struct Struct_020bc180_2*, int, int);

struct Struct_020bc180 { unsigned char unknown_0_[0x2c]; unsigned char state_2c_; };
struct Struct_0209c2e0_2 { struct Struct_020bc180* pSlot_0_; };

static inline bool inline_020bc180(const struct Struct_0209c2e0_2* arg0) { return arg0->pSlot_0_ != NULL; }

// USA: FadeSoundHandleVolume_020bc180
extern "C" ARM void FadeSoundHandleVolume_020bc180(struct Struct_0209c2e0_2* handle, int volume, int fadeDuration) {
    if (!inline_020bc180(handle)) return;
    if (handle->pSlot_0_->state_2c_ == 2) return;
    StartVolumeFade_020c0204((struct Struct_020bc180_2*)((char*)handle->pSlot_0_ + 0x1c), volume << 8, fadeDuration);
}
