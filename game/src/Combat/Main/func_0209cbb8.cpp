#include <globaldefs.h>

struct Struct_0209cbb8 {
    int* pEntries_0_;
    unsigned char count_4_;
    unsigned char capacity_5_;
};

// USA: ResetZoneMusicOverrides_0209cbb8
extern "C" ARM void ResetZoneMusicOverrides_0209cbb8(struct Struct_0209cbb8* overrides) {
    overrides->pEntries_0_ = NULL;
    overrides->count_4_ = 0;
    overrides->capacity_5_ = 0;
}
