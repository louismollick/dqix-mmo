#include <globaldefs.h>

struct Struct_020bc16c { char unknown_0_[0x40]; unsigned char volume_40_; };
struct Struct_020bc16c_2 { struct Struct_020bc16c *pSlot_0_; };

static inline bool inline_020bc158(const struct Struct_020bc16c_2 *arg0) { return arg0->pSlot_0_ != NULL; }

// USA: SetSoundHandleVolume_020bc16c
extern "C" ARM void SetSoundHandleVolume_020bc16c(struct Struct_020bc16c_2 *handle, unsigned char volume) {
    if (inline_020bc158(handle)) {
        handle->pSlot_0_->volume_40_ = volume;
    }
}
