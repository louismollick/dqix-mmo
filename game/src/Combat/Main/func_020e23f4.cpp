#include <globaldefs.h>
#include "Graphics/VRAMStaging.h"
#if defined(jpn)
#define data_020ee950 data_020eea14
#endif

struct CanvasLayout_020e1288;
extern "C" int GetFirstCanvasRectBytes_020e1288(struct CanvasLayout_020e1288* layout);

extern VRAMSubregion data_020ee950[];

struct Struct_020e23f4 { unsigned char unknown_0_0_ : 1; };

struct Struct_020e23f4_2 {
    char unknown_0_[0x30];
    int characterDataOffset_30_;
    int characterDataSize_34_;
    char unknown_38_[0x6];
    unsigned char unknown_3e_;
    unsigned char flags_3f_;
};

struct Struct_020e23f4_3 {
    unsigned char* unknown_0_;
    struct Struct_020e23f4_2* unknown_4_;
};

// USA: StageCanvasToVRAM_020e23f4
extern "C" ARM void StageCanvasToVRAM_020e23f4(struct Struct_020e23f4_3* canvasWindow) {
    struct Struct_020e23f4_2* layout = canvasWindow->unknown_4_;
    if (layout == 0 || canvasWindow->unknown_0_ == 0) return;
    ((struct Struct_020e23f4*)&layout->flags_3f_)->unknown_0_0_ = 1;
    layout = canvasWindow->unknown_4_;
    int characterDataOffset = layout->characterDataOffset_30_;
    int rectBytes = GetFirstCanvasRectBytes_020e1288((struct CanvasLayout_020e1288*)layout);
    StageMemoryToVRAM(
        data_020ee950[layout->unknown_3e_],
        canvasWindow->unknown_0_ + characterDataOffset,
        characterDataOffset,
        layout->characterDataSize_34_ + rectBytes,
        true, false);
}
