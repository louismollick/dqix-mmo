#include <globaldefs.h>

struct CanvasRectDefinition_020e1b2c {
    unsigned int unknown_0_;
    unsigned int characterOffset_4_;
    unsigned char unknown_8_;
    unsigned char unknown_9_;
    unsigned char width_a_;
    unsigned char height_b_;
};

struct Struct_020e1384 {
    int sourceOffset_0_;
    int sourceSize_4_;
    char unknown_8_[4];
    int destinationOffset_c_;
    char unknown_10_[4];
    unsigned char destinationArea_14_;
};

struct CanvasLayout_020e1b2c_2 {
    char unknown_0_[8];
    struct CanvasRectDefinition_020e1b2c* pRectDefinitions_8_;
    char unknown_c_[0x30 - 0xc];
    int characterDataOffset_30_;
    int characterDataSize_34_;
    unsigned char unknown_38_;
    unsigned char unknown_39_;
    unsigned char width_3a_;
    unsigned char height_3b_;
    unsigned char rectCount_3c_;
    unsigned char unknown_3d_;
    unsigned char isSubScreen_3e_;
};

struct CanvasWindow_020e1b2c_3 {
    char unknown_0_[4];
    struct CanvasLayout_020e1b2c_2* pLayout_4_;
};

struct CanvasWindow_020e1674_2;
struct CanvasLayout_020e1288;

extern "C" unsigned int FillCanvasRectDefinitions_020e1438(struct CanvasRectDefinition_020e1b2c* rectDefinitions, unsigned int maxRectCount,
                                      unsigned int x, unsigned int y,
                                      unsigned int width, unsigned int height);
extern "C" unsigned int GetOBJCharBoundaryShift_0209378c(int isSubScreen);
extern "C" int GetOBJVRAMSize_020937f0(int isSubScreen);
extern "C" int GetFirstCanvasRectBytes_020e1288(struct CanvasLayout_020e1288* layout);
extern "C" void SaveVRAMBackup_020e1384(struct Struct_020e1384* backup);
extern "C" void LoadCanvasWindowPalette_020e16f4(struct CanvasWindow_020e1674_2* canvasWindow);

// USA: LayoutCanvasRects_020e1b2c
extern "C" ARM int LayoutCanvasRects_020e1b2c(struct CanvasWindow_020e1b2c_3* canvasWindow, int objVRAMEnd) {
    if (canvasWindow->pLayout_4_ == 0) return 0;

    LoadCanvasWindowPalette_020e16f4((struct CanvasWindow_020e1674_2*)canvasWindow);

    struct CanvasRectDefinition_020e1b2c* rectDefinitions = canvasWindow->pLayout_4_->pRectDefinitions_8_;
    unsigned int height = canvasWindow->pLayout_4_->height_3b_;
    unsigned int maxRectCount = canvasWindow->pLayout_4_->rectCount_3c_;
    unsigned int width = canvasWindow->pLayout_4_->width_3a_;
    unsigned int columnWidth;
    int rectIndex;
    unsigned int columnX;
    unsigned int alignedWidth;
    unsigned int alignedHeight;

    if (rectDefinitions == 0 || maxRectCount == 0 || width == 0 || height == 0) {
        rectIndex = 0;
    } else {
        rectIndex = 0;
        alignedWidth = (width + 7) & ~7u;
        columnX = 0;
        alignedHeight = (height + 7) & ~7u;
        while (columnX < alignedWidth) {
            if (rectIndex >= maxRectCount) break;
            columnWidth = 0x40;
            unsigned int remainingWidth = alignedWidth - columnX;
            while (columnWidth > 8 && columnWidth > remainingWidth) columnWidth >>= 1;
            rectIndex += FillCanvasRectDefinitions_020e1438(&rectDefinitions[rectIndex], maxRectCount - rectIndex, columnX, 0, columnWidth, alignedHeight);
            columnX += columnWidth;
        }
    }
    canvasWindow->pLayout_4_->rectCount_3c_ = rectIndex;

    unsigned int characterOffset = 0;
    unsigned char isSubScreen = canvasWindow->pLayout_4_->isSubScreen_3e_;
    int pixelCount;
    struct CanvasRectDefinition_020e1b2c* builtRectDefinitions;
    unsigned int rectCount = canvasWindow->pLayout_4_->rectCount_3c_;
    builtRectDefinitions = canvasWindow->pLayout_4_->pRectDefinitions_8_;
    for (rectIndex = 0; rectIndex < rectCount; rectIndex++) {
        struct CanvasRectDefinition_020e1b2c* rectDefinition = &builtRectDefinitions[rectIndex];
        rectDefinition->characterOffset_4_ = characterOffset;
        pixelCount = rectDefinition->width_a_ * rectDefinition->height_b_;
        unsigned int boundaryMask = 1 << GetOBJCharBoundaryShift_0209378c(isSubScreen);
        if (boundaryMask != 0) boundaryMask--;
        characterOffset += (~boundaryMask) & (boundaryMask + (pixelCount >> 1));
    }
    canvasWindow->pLayout_4_->characterDataSize_34_ = characterOffset;

    int characterDataEnd = GetOBJVRAMSize_020937f0(canvasWindow->pLayout_4_->isSubScreen_3e_);
    if (objVRAMEnd != -1) characterDataEnd = objVRAMEnd;
    canvasWindow->pLayout_4_->characterDataOffset_30_ =
        characterDataEnd - (canvasWindow->pLayout_4_->characterDataSize_34_ + GetFirstCanvasRectBytes_020e1288((struct CanvasLayout_020e1288*)canvasWindow->pLayout_4_));
    SaveVRAMBackup_020e1384((struct Struct_020e1384*)((char*)canvasWindow->pLayout_4_ + 0xc));
    return canvasWindow->pLayout_4_->characterDataOffset_30_;
}
