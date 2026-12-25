#include <globaldefs.h>

struct Struct_ov023_021fd420 {
    char unknown_0_[0x22];
    unsigned short x_22_;
    unsigned short y_24_;
    unsigned short width_26_;
    unsigned short height_28_;
};

// USA: GetMenuTouchAreaRect_ov023_021fd420
extern "C" ARM void GetMenuTouchAreaRect_ov023_021fd420(struct Struct_ov023_021fd420* touchArea, unsigned short* left, unsigned short* top, unsigned short* right, unsigned short* bottom) {
    *left = touchArea->x_22_;
    *top = touchArea->y_24_;
    *right = *left + touchArea->width_26_;
    *bottom = *top + touchArea->height_28_;
}
