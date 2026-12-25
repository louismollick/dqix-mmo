#include <globaldefs.h>

#if defined(jpn)
#define func_0203be40 func_0203b898
#endif

#if defined(jpn)
#define func_0203be4c func_0203b8a4
#endif

#if defined(jpn)
#define func_0203bd08 func_0203b760
#endif

extern "C" void* func_0203bd08(void);
extern "C" void* func_0203be40(void* arg0);
extern "C" void* func_0203be4c(void* arg0);
extern "C" unsigned int GetOBJVRAMSize_020937f0(int isSubScreen);
extern "C" int GetOBJCharBoundaryShift_0209378c(int isSubScreen);

struct Struct_020e1780_2 {
    unsigned int unknown_0_;
    unsigned short unknown_4_;
};
extern "C" void func_020e197c(struct Struct_020e1780_2* arg0, int arg1, int arg2, int arg3,
        int arg4, int arg5, int arg6, int arg7, int arg8, int arg9, int arg10, int arg11);

struct CanvasRectDefinition_020e1780_3 {
    unsigned int oamSizeBits_0_;
    unsigned int characterOffset_4_;
    unsigned char x_8_;
    unsigned char y_9_;
    unsigned char unknown_a_;
    unsigned char unknown_b_;
};

struct CanvasLayout_020e1780_4 {
    char unknown_0_[8];
    struct CanvasRectDefinition_020e1780_3* pRectDefinitions_8_;
    char unknown_c_[0x24 - 0xc];
    unsigned int insetRectOAMSizeBits_24_;
    char unknown_28_[0x2e - 0x28];
    unsigned char insetRectWidth_2e_;
    unsigned char insetRectHeight_2f_;
    unsigned int characterDataOffset_30_;
    unsigned int characterDataSize_34_;
    unsigned char x_38_;
    unsigned char y_39_;
    unsigned char width_3a_;
    unsigned char height_3b_;
    unsigned char rectCount_3c_;
    unsigned char firstOAMIndex_3d_;
    unsigned char isSubScreen_3e_;
    unsigned char isOpen_3f_0_ : 1;
};

struct CanvasWindow_020e1780 {
    char unknown_0_[4];
    struct CanvasLayout_020e1780_4* pLayout_4_;
};

// USA: DrawCanvasWindowSprites_020e1780
extern "C" ARM void DrawCanvasWindowSprites_020e1780(struct CanvasWindow_020e1780* canvasWindow) {
    int x;
    int isSubScreen;
    struct CanvasLayout_020e1780_4* layout;
    struct Struct_020e1780_2* oamEntry;
    int y;
    int rectCount;
    int charBoundaryShift;
    unsigned int insetCharacterIndex;
    struct CanvasRectDefinition_020e1780_3* rectDefinitions;
    int i;
    int offsetY;
    int insetWidth;
    unsigned int characterDataOffset;
    int insetHeight;
    void* oamManager;

    if (canvasWindow->pLayout_4_ == 0) return;
    if (!canvasWindow->pLayout_4_->isOpen_3f_0_ || (rectDefinitions = canvasWindow->pLayout_4_->pRectDefinitions_8_) == 0) return;

    oamManager = func_0203bd08();
    func_0203be40(oamManager);
    isSubScreen = canvasWindow->pLayout_4_->isSubScreen_3e_;
    x = canvasWindow->pLayout_4_->x_38_;
    y = canvasWindow->pLayout_4_->y_39_;
    GetOBJVRAMSize_020937f0(isSubScreen);
    charBoundaryShift = GetOBJCharBoundaryShift_0209378c(isSubScreen);
    oamEntry = (struct Struct_020e1780_2*)func_0203be40(oamManager);
    if (isSubScreen != 0) {
        oamEntry = (struct Struct_020e1780_2*)func_0203be4c(oamManager);
    }

    oamEntry += canvasWindow->pLayout_4_->firstOAMIndex_3d_;
    characterDataOffset = canvasWindow->pLayout_4_->characterDataOffset_30_;
    rectCount = canvasWindow->pLayout_4_->rectCount_3c_;
    for (i = 0; i < rectCount; i++) {
        struct CanvasRectDefinition_020e1780_3* rectDefinition = &rectDefinitions[i];
        unsigned int characterIndex = characterDataOffset + rectDefinition->characterOffset_4_;
        characterIndex >>= charBoundaryShift;
        func_020e197c(oamEntry, x + rectDefinition->x_8_, y + rectDefinition->y_9_, 0, 0, 0, 0, rectDefinition->oamSizeBits_0_, 0,
                characterIndex, 0xe, 0);
        oamEntry++;
    }

    layout = canvasWindow->pLayout_4_;
    insetCharacterIndex = (characterDataOffset + layout->characterDataSize_34_) >> charBoundaryShift;
    insetWidth = layout->width_3a_ - 4;
    insetHeight = layout->height_3b_ - 4;
    i = 0;
    for (offsetY = 0; offsetY < insetHeight; offsetY += layout->insetRectHeight_2f_) {
        if (insetHeight < offsetY + layout->insetRectHeight_2f_) offsetY = insetHeight - layout->insetRectHeight_2f_;
        for (; i < insetWidth; i += layout->insetRectWidth_2e_) {
            if (insetWidth < i + layout->insetRectWidth_2e_) i = insetWidth - layout->insetRectWidth_2e_;
            func_020e197c(oamEntry, x + i + 2, y + offsetY + 2, 0, 1, 0, 0, layout->insetRectOAMSizeBits_24_, 0, insetCharacterIndex, 0xe, 0);
            oamEntry++;
        }
        i = 0;
    }
}
