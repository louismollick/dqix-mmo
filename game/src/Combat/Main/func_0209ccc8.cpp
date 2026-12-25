#include <globaldefs.h>

struct Struct_0209cb94_2 {
    int unknown_0_;
};

struct Struct_0209cb94 {
    struct Struct_0209cb94_2* pEntries_0_;
    unsigned char count_4_;
    unsigned char capacity_5_;
};

// USA: AppendZoneMusicOverride_0209ccc8
extern "C" ARM void AppendZoneMusicOverride_0209ccc8(struct Struct_0209cb94* overrides, struct Struct_0209cb94_2* override) {
    unsigned char count = overrides->count_4_;
    if (count < (unsigned int)overrides->capacity_5_) {
        overrides->count_4_ = count + 1;
        overrides->pEntries_0_[count] = *override;
    }
}
