#include <globaldefs.h>

struct Struct_0203109c {
    int x_0_;
    int y_4_;
    int z_8_;
};

struct Struct_0203109c_2 {
    Struct_0203109c maxCorner_0_;
    Struct_0203109c minCorner_c_;
};

// USA: AreBoundingBoxesOverlapping_0203109c
extern "C" ARM bool AreBoundingBoxesOverlapping_0203109c(Struct_0203109c_2* box, Struct_0203109c_2* otherBox) {
    if (box->maxCorner_0_.x_0_ < otherBox->minCorner_c_.x_0_) {
        return false;
    }
    if (box->maxCorner_0_.y_4_ < otherBox->minCorner_c_.y_4_) {
        return false;
    }
    if (box->maxCorner_0_.z_8_ < otherBox->minCorner_c_.z_8_) {
        return false;
    }
    if (otherBox->maxCorner_0_.x_0_ < box->minCorner_c_.x_0_) {
        return false;
    }
    if (otherBox->maxCorner_0_.y_4_ < box->minCorner_c_.y_4_) {
        return false;
    }
    return otherBox->maxCorner_0_.z_8_ >= box->minCorner_c_.z_8_;
}
