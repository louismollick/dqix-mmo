#include <globaldefs.h>

struct Struct_02015134_4 {
    int unknown_0_;
    int scaleShift_4_;
    short boundsMinX_8_;
    short boundsMinY_a_;
    short boundsMinZ_c_;
    short boundsMaxX_e_;
    short boundsMaxY_10_;
    short boundsMaxZ_12_;
    int unknown_14_;
    int unknown_18_;
    int cellColumnCount_1c_;
    unsigned int cellRowCount_20_;
    int trianglesOffset_24_;
    int cellTriangleCountsOffset_28_;
    int cellFirstIndicesOffset_2c_;
    int triangleIndicesOffset_30_;
    int unknown_34_;
    int unknown_38_;
};

struct Struct_02015134_3 {
    struct Struct_02015134_4 *unknown_0_;
    char *unknown_4_;
    char *unknown_8_;
    char *unknown_c_;
    char *unknown_10_;
    char *unknown_14_;
    int unknown_18_;
    int unknown_1c_;
    int unknown_20_;
    int unknown_24_;
    int unknown_28_;
    int unknown_2c_;
    int unknown_30_[6];
    int unknown_48_;
};

// USA: func_0204bf44
extern "C" ARM void func_0204bf44(Struct_02015134_3* arg0, void* arg1, Struct_02015134_4* arg2, unsigned int) {
    arg0->unknown_0_ = arg2;
    arg0->unknown_4_ = (char*)arg2 + arg0->unknown_0_->trianglesOffset_24_;
    arg0->unknown_8_ = (char*)arg2 + arg0->unknown_0_->cellTriangleCountsOffset_28_;
    arg0->unknown_c_ = (char*)arg2 + arg0->unknown_0_->cellFirstIndicesOffset_2c_;
    arg0->unknown_10_ = (char*)arg2 + arg0->unknown_0_->triangleIndicesOffset_30_;
    if (arg0->unknown_0_->unknown_0_ == 3) {
        arg0->unknown_14_ = (char*)arg2 + arg0->unknown_0_->unknown_38_;
    }
    arg0->unknown_24_ = arg0->unknown_0_->boundsMinX_8_ << arg0->unknown_0_->scaleShift_4_;
    arg0->unknown_28_ = arg0->unknown_0_->boundsMinY_a_ << arg0->unknown_0_->scaleShift_4_;
    arg0->unknown_2c_ = arg0->unknown_0_->boundsMinZ_c_ << arg0->unknown_0_->scaleShift_4_;
    arg0->unknown_18_ = arg0->unknown_0_->boundsMaxX_e_ << arg0->unknown_0_->scaleShift_4_;
    arg0->unknown_1c_ = arg0->unknown_0_->boundsMaxY_10_ << arg0->unknown_0_->scaleShift_4_;
    arg0->unknown_20_ = arg0->unknown_0_->boundsMaxZ_12_ << arg0->unknown_0_->scaleShift_4_;
    arg0->unknown_48_ = arg0->unknown_0_->cellColumnCount_1c_ * arg0->unknown_0_->cellRowCount_20_ + (arg0->unknown_0_->cellRowCount_20_ >> 1);
}
