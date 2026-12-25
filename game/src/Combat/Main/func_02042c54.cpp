#include <globaldefs.h>

struct Struct_02042b98_2 {
    int left_0_;
    int top_4_;
    int right_8_;
    int bottom_c_;
};

// USA: SetTextBounds_02042c54
extern "C" ARM void SetTextBounds_02042c54(struct Struct_02042b98_2* bounds, int left, int top, int right, int bottom) {
    bounds->left_0_ = left;
    bounds->top_4_ = top;
    bounds->right_8_ = right;
    bounds->bottom_c_ = bottom;
}
