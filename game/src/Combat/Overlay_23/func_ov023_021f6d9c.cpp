#include <globaldefs.h>

struct Struct_ov023_021f6d9c_2 {
    char unknown_0_[0x8];
    struct Struct_ov023_021f6d9c_2* pPrevious_8_;
    struct Struct_ov023_021f6d9c_2* pNext_c_;
};

struct Struct_ov023_021f6d9c {
    char unknown_0_[0x28];
    struct Struct_ov023_021f6d9c_2* pUsedObjVRAMRanges_28_;
};

// USA: ReleaseOBJVRAMRange_ov023_021f6d9c
extern "C" ARM void ReleaseOBJVRAMRange_ov023_021f6d9c(struct Struct_ov023_021f6d9c* objectList, struct Struct_ov023_021f6d9c_2* range) {
    if (range == NULL) {
        return;
    }
    if (range == objectList->pUsedObjVRAMRanges_28_) {
        objectList->pUsedObjVRAMRanges_28_ = range->pNext_c_;
    }
    if (range->pPrevious_8_ != NULL) {
        range->pPrevious_8_->pNext_c_ = range->pNext_c_;
    }
    if (range->pNext_c_ != NULL) {
        range->pNext_c_->pPrevious_8_ = range->pPrevious_8_;
    }
}
