#include <globaldefs.h>
#include "std_library_functions.h"

struct Struct_020200c0_3 {
    int characterOffset_0_;
    short x_4_;
    short y_6_;
    short width_8_;
    short height_a_;
};

struct Struct_020e1f1c {
    int unknown_0_;
    int characterOffset_4_;
    unsigned char x_8_;
    unsigned char y_9_;
    unsigned char width_a_;
    unsigned char height_b_;
};

struct Struct_020e1f1c_2 {
    Struct_020200c0_3* pRects_0_;
    void* pCanvas_4_;
    Struct_020e1f1c* pRectDefinitions_8_;
    char unknown_c_[0x30 - 0xc];
    int characterDataOffset_30_;
    int characterDataSize_34_;
    char unknown_38_[0x3c - 0x38];
    unsigned char rectCount_3c_;
};

struct Struct_020e1f1c_3 {
    void* pStaging_0_;
    Struct_020e1f1c_2* pLayout_4_;
};

void* AllocateVRAMStagingMemory(unsigned int value);
struct CanvasLayout_020e1288;
extern "C" int GetFirstCanvasRectBytes_020e1288(CanvasLayout_020e1288*);
extern "C" void func_020e2018(void* arg0);
extern "C" void func_02020520(Struct_020200c0_3* arg0);
struct Canvas_020200c0_4;
extern "C" void InitCanvas_0205b20c(Canvas_020200c0_4*);
extern "C" void SetCanvasCharacterData_0205b220(void* canvas, int characterData);
extern "C" void SetCanvasRects_0205b228(void* canvas, int rects, unsigned char rectCount);

// USA: BeginCanvasStaging_020e1f1c
extern "C" ARM void* BeginCanvasStaging_020e1f1c(Struct_020e1f1c_3* canvasWindow) {
    void* staging = AllocateVRAMStagingMemory(0x4000);
    canvasWindow->pStaging_0_ = staging;
    if (staging != 0) {
        Struct_020e1f1c_2* layout = canvasWindow->pLayout_4_;
        int rectBytes = GetFirstCanvasRectBytes_020e1288((CanvasLayout_020e1288*)layout);
        memset((char*)canvasWindow->pStaging_0_ + layout->characterDataOffset_30_, 0, layout->characterDataSize_34_ + rectBytes);
        func_020e2018(canvasWindow);
        int rectCount = canvasWindow->pLayout_4_->rectCount_3c_;
        for (int i = 0; i < rectCount; i++) {
            Struct_020200c0_3* rect = &canvasWindow->pLayout_4_->pRects_0_[i];
            Struct_020e1f1c* rectDefinition = &canvasWindow->pLayout_4_->pRectDefinitions_8_[i];
            func_02020520(rect);
            rect->characterOffset_0_ = rectDefinition->characterOffset_4_;
            rect->x_4_ = rectDefinition->x_8_;
            rect->y_6_ = rectDefinition->y_9_;
            rect->width_8_ = rectDefinition->width_a_;
            rect->height_a_ = rectDefinition->height_b_;
        }
        void* canvas = canvasWindow->pLayout_4_->pCanvas_4_;
        InitCanvas_0205b20c((Canvas_020200c0_4*)canvas);
        SetCanvasCharacterData_0205b220(canvas, (int)((unsigned int)canvasWindow->pStaging_0_ + canvasWindow->pLayout_4_->characterDataOffset_30_));
        SetCanvasRects_0205b228(canvas, (int)canvasWindow->pLayout_4_->pRects_0_, rectCount);
    }
    return canvasWindow->pStaging_0_;
}
