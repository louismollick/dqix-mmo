#include <globaldefs.h>

struct Struct_ov023_021f6d14_2 {
    unsigned int startOffset_0_;
    int unknown_4_;
    struct Struct_ov023_021f6d14_2* pPrevious_8_;
    struct Struct_ov023_021f6d14_2* pNext_c_;
};

struct Struct_ov023_021f6d14 { char unknown_0_[0x28]; struct Struct_ov023_021f6d14_2* pUsedObjVRAMRanges_28_; };

// USA: ReserveOBJVRAMRange_ov023_021f6d14
extern "C" ARM void ReserveOBJVRAMRange_ov023_021f6d14(struct Struct_ov023_021f6d14* objectList, struct Struct_ov023_021f6d14_2* range) {
    if (range == NULL) return;
    range->pPrevious_8_ = NULL;
    range->pNext_c_ = NULL;
    struct Struct_ov023_021f6d14_2* node = objectList->pUsedObjVRAMRanges_28_;
    if (node == NULL) {
        objectList->pUsedObjVRAMRanges_28_ = range;
        return;
    }
    while (node != NULL) {
        if (range->startOffset_0_ < node->startOffset_0_) {
            if (node->pPrevious_8_ != NULL) {
                node->pPrevious_8_->pNext_c_ = range;
            }
            range->pNext_c_ = node;
            range->pPrevious_8_ = node->pPrevious_8_;
            node->pPrevious_8_ = range;
            if (node == objectList->pUsedObjVRAMRanges_28_) {
                objectList->pUsedObjVRAMRanges_28_ = range;
            }
            return;
        }
        if (node->pNext_c_ == NULL) {
            node->pNext_c_ = range;
            range->pPrevious_8_ = node;
            return;
        }
        node = node->pNext_c_;
    }
}
