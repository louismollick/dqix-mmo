#include <globaldefs.h>

struct Struct_020e12a8 {
    short left_0_;
    short top_2_;
    short right_4_;
    short bottom_6_;
};

// USA: SetEntryBounds_020e12a8
extern "C" ARM void SetEntryBounds_020e12a8(struct Struct_020e12a8* bounds, short left, short top, short right, short bottom) {
    bounds->left_0_ = left;
    bounds->top_2_ = top;
    bounds->right_4_ = right;
    bounds->bottom_6_ = bottom;
}
