#include <globaldefs.h>

extern "C" void func_0202f45c(void*, int, int, int, int, int, int);

struct Struct_0202f404 {
    short x_0_;
    short y_2_;
    short width_4_;
    short height_6_;
    int   state_8_;
    int   unknown_c_;
    int   widthScale_10_;
    int   heightScale_14_;
};

// USA: DrawWindowFrame_0202f404
extern "C" ARM void DrawWindowFrame_0202f404(void* frame, int isBorderDrawn, int arg2) {
    struct Struct_0202f404* frameRect = *(struct Struct_0202f404**)((char*)frame + 0x440);
    if (frameRect != NULL && frameRect->state_8_ != 0) {
        func_0202f45c(frame, frameRect->x_0_ << 12, frameRect->y_2_ << 12,
                      frameRect->width_4_ * frameRect->widthScale_10_, frameRect->height_6_ * frameRect->heightScale_14_, isBorderDrawn, arg2);
    }
}
