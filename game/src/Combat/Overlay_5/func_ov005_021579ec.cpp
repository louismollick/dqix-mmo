#if defined(jpn)
#define R(j,u) (j)
#define data_ov005_0215cbd4 data_ov005_0215dfb4
#define data_ov014_02189480 data_ov014_0218a2c0
#define data_ov014_02189498 data_ov014_0218a2d8
#define data_ov015_02193fe0 data_ov015_02194b20
#define data_ov015_02194564 data_ov015_02195184
#define data_ov015_02194570 data_ov015_02195190
#define data_ov015_021945a0 data_ov015_021951c0
#define data_ov015_021945d0 data_ov015_021951f0
#define data_ov024_021ff17c data_ov023_021ff17c
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>

struct Struct_ov005_021579ec;

struct Struct_ov005_02153954 {
    char unknown_0_[R(0x19ac, 0x1a34)];
    char unknown_1a34_[4];
};

extern "C" void SetSelectionFrameTargetPosition_ov005_02154d18(Struct_ov005_021579ec* frame, int x, int y);
extern "C" void SetSelectionFrameTargetSize_ov005_02154d50(Struct_ov005_021579ec* frame, int width, int height);
extern "C" void func_ov005_021553b4(Struct_ov005_02153954* arg0, int arg1, int* arg2, int* arg3);

// USA: PlaceEquipMenuSelectionFrame_ov005_021579ec
extern "C" ARM void PlaceEquipMenuSelectionFrame_ov005_021579ec(Struct_ov005_02153954* equipMenuUI, unsigned int mode, unsigned char selectionIndex) {
    int x = 0;
    int y = 0;
    switch (mode) {
    case 2:
        x = selectionIndex * 16 + 0x81;
        if (selectionIndex == 7)
            x--;
        SetSelectionFrameTargetPosition_ov005_02154d18((Struct_ov005_021579ec*)equipMenuUI->unknown_1a34_, x << 12, 0x1000);
        SetSelectionFrameTargetSize_ov005_02154d50((Struct_ov005_021579ec*)equipMenuUI->unknown_1a34_, 0xf000, 0x11000);
        break;
    case 3:
        SetSelectionFrameTargetPosition_ov005_02154d18((Struct_ov005_021579ec*)equipMenuUI->unknown_1a34_, 0x85000, 0x17000);
        SetSelectionFrameTargetSize_ov005_02154d50((Struct_ov005_021579ec*)equipMenuUI->unknown_1a34_, 0x76000, 0x16000);
        break;
    case 4:
    case 6:
        func_ov005_021553b4(equipMenuUI, selectionIndex, &x, &y);
        SetSelectionFrameTargetPosition_ov005_02154d18((Struct_ov005_021579ec*)equipMenuUI->unknown_1a34_, x << 12, y << 12);
        SetSelectionFrameTargetSize_ov005_02154d50((Struct_ov005_021579ec*)equipMenuUI->unknown_1a34_, 0x18000, 0x18000);
        break;
    }
}
