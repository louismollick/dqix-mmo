#include <globaldefs.h>

struct Struct_ov011_02188184_3 {
    char unknown_0_[0x4];
    unsigned short type_4_;
    unsigned short id_6_;
    unsigned short heapId_8_;
    char unknown_a_[0x1c - 0xa];
    int loadState_1c_;
    unsigned short id_20_;
    unsigned short x_22_;
    unsigned short y_24_;
    unsigned short width_26_;
    unsigned short height_28_;
    unsigned short callbackIndex_2a_;
    unsigned char unknown_2c_;
};

extern "C" void InitMenuObjectBase_ov023_021f6ed8(void*);

// USA: InitMenuTouchArea_ov023_021fd320
extern "C" ARM int InitMenuTouchArea_ov023_021fd320(struct Struct_ov011_02188184_3* touchArea, int menu, int id, int heapId, int x, int y, int width, int height, int arg8) {
    InitMenuObjectBase_ov023_021f6ed8(touchArea);
    touchArea->type_4_ = 0x13;
    touchArea->id_6_ = (unsigned short)id;
    touchArea->heapId_8_ = (unsigned short)heapId;
    touchArea->loadState_1c_ = 2;
    touchArea->id_20_ = (unsigned short)id;
    touchArea->x_22_ = (unsigned short)x;
    touchArea->y_24_ = (unsigned short)y;
    touchArea->width_26_ = (unsigned short)width;
    touchArea->height_28_ = (unsigned short)height;
    touchArea->callbackIndex_2a_ = 0;
    touchArea->unknown_2c_ = (unsigned char)arg8;
    return 1;
}
