#include <globaldefs.h>

struct Struct_020bc084 {
    int pHandle_0_;
};

static inline bool inline_020bc084(struct Struct_020bc084* const* arg0) {
    return *arg0 != NULL;
}

// USA: DetachSoundHandle_020bc084
extern "C" ARM void DetachSoundHandle_020bc084(struct Struct_020bc084** handle) {
    if (!inline_020bc084(handle)) {
        return;
    }
    (*handle)->pHandle_0_ = 0;
    *handle = NULL;
}
