#include <globaldefs.h>

struct Struct_02042c68 {
    short unknown_0_;
    short y_2_;
    short width_4_;
    short height_6_;
    int state_8_;
    int unknown_c_;
    int widthScale_10_;
    int heightScale_14_;
    short tint_18_;
};

// USA: InitFrameRect_02042fcc
extern "C" ARM void InitFrameRect_02042fcc(struct Struct_02042c68* frameRect) {
    frameRect->height_6_ = 0;
    frameRect->width_4_ = 0;
    frameRect->y_2_ = 0;
    frameRect->unknown_0_ = 0;
    frameRect->state_8_ = 0;
    frameRect->unknown_c_ = 0;
    frameRect->heightScale_14_ = 0;
    frameRect->widthScale_10_ = 0;
    frameRect->tint_18_ = 0x7fff;
}
