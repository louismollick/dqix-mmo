#include <globaldefs.h>

struct Rect_020439b0_7 {
    short x_0_;
    short y_2_;
    short width_4_;
    short height_6_;
};

// USA: SetRect_0204408c
extern "C" ARM void SetRect_0204408c(struct Rect_020439b0_7* rect, short x, short y, short width, short height) {
    rect->x_0_ = x;
    rect->y_2_ = y;
    rect->width_4_ = width;
    rect->height_6_ = height;
}
