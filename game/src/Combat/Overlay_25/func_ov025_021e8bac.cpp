#include <globaldefs.h>

struct Struct_ov025_021e267c_3 {
    char unknown_0_[1];
    unsigned char resourceLevel_1_;
    char unknown_2_[6];
    struct Struct_ov025_021e267c_3* pNext_8_;
};
struct Struct_ov025_021e267c_2 {
    char unknown_0_[0x30];
    unsigned char resourceLevel_30_;
    char unknown_31_[0x1a7];
    struct Struct_ov025_021e267c_3* pFirstRecord_1d8_;
};

// USA: AddBACTResourceRecord_ov025_021e8bac
extern "C" ARM void AddBACTResourceRecord_ov025_021e8bac(struct Struct_ov025_021e267c_2* bactResources, struct Struct_ov025_021e267c_3* record) {
    record->resourceLevel_1_ = bactResources->resourceLevel_30_;
    record->pNext_8_ = bactResources->pFirstRecord_1d8_;
    bactResources->pFirstRecord_1d8_ = record;
}
