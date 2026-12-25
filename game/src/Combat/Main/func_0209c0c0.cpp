#include <globaldefs.h>

struct Struct_0209c0c0 {
    unsigned short ids_0_[12];
    unsigned short count_18_;
};

// USA: CopyZoneMonsterIds_0209c0c0
extern "C" ARM unsigned short CopyZoneMonsterIds_0209c0c0(struct Struct_0209c0c0* source, struct Struct_0209c0c0* destination) {
    int i;
    for (i = 0; i < source->count_18_; i++) {
        destination->ids_0_[i] = source->ids_0_[i];
    }
    return source->count_18_;
}
