#include <globaldefs.h>
#include "Resource/GameStrings.h"

#if defined(jpn)
extern char data_020f2d2c[];
extern char data_020f2d31[];
enum { Enum_020e1cdc_12 = 12, Enum_020e1cdc_9 = 9, Enum_020e1cdc_12_2 = 12, Enum_020e1cdc_11 = 11 };
#else
enum { Enum_020e1cdc_9_2 = 9, Enum_020e1cdc_1 = 1, Enum_020e1cdc_11_2 = 11, Enum_020e1cdc_1_2 = 1 };
#endif

struct Struct_020e1cdc { char unknown_0_[0x38]; unsigned char unknown_38_, unknown_39_, unknown_3a_, unknown_3b_; };
struct Struct_020e1cdc_2 { const void* pStaging_0_; Struct_020e1cdc* pLayout_4_; unsigned char entryCount_8_; };
extern "C" int func_020420e8(int, unsigned char);
extern "C" void LayoutCanvasRects_020e1b2c(Struct_020e1cdc_2*, int);
extern "C" int BeginCanvasStaging_020e1f1c(Struct_020e1cdc_2*);
extern "C" void DrawCanvasFrame_020e2110(Struct_020e1cdc_2*);
extern "C" void func_020e2310(char*, int, int, int, int, unsigned char, unsigned char);
extern "C" void StageCanvasToVRAM_020e23f4(Struct_020e1cdc_2*);
void FreeVRAMStagingMemory(const void*);
// USA: BuildYesNoWindowText_020e1cdc
extern "C" ARM int BuildYesNoWindowText_020e1cdc(Struct_020e1cdc_2* canvasWindow, int objVRAMEnd) {
    if (!canvasWindow->pLayout_4_) return 1;
    canvasWindow->pLayout_4_->unknown_38_ = 0xc2;
    canvasWindow->pLayout_4_->unknown_39_ = 0x48;
    canvasWindow->pLayout_4_->unknown_3a_ = 0x3c;
    canvasWindow->pLayout_4_->unknown_3b_ = 0x2c;
#if !defined(jpn)
    int yesText = ((int)GetGameString((eGameString)(27)));
    int noText = ((int)GetGameString((eGameString)(28)));
    int textWidth = func_020420e8(yesText, 1);
    int noTextWidth = func_020420e8(noText, 1);
    if (textWidth < noTextWidth) textWidth = noTextWidth;
    int width = textWidth + 24;
    canvasWindow->pLayout_4_->unknown_38_ = 256 - (width + 2);
    canvasWindow->pLayout_4_->unknown_3a_ = width;
#endif
    LayoutCanvasRects_020e1b2c(canvasWindow, objVRAMEnd);
    if (BeginCanvasStaging_020e1f1c(canvasWindow)) {
        canvasWindow->entryCount_8_ = 0;
        DrawCanvasFrame_020e2110(canvasWindow);
#if defined(jpn)
        func_020e2310((char*)canvasWindow, 0, 12, 8, (int)data_020f2d2c, Enum_020e1cdc_12, Enum_020e1cdc_9);
        func_020e2310((char*)canvasWindow, 1, 12, 24, (int)data_020f2d31, Enum_020e1cdc_12_2, Enum_020e1cdc_11);
#else
        func_020e2310((char*)canvasWindow, 0, 12, 8, yesText, Enum_020e1cdc_9_2, Enum_020e1cdc_1);
        func_020e2310((char*)canvasWindow, 1, 12, 24, noText, Enum_020e1cdc_11_2, Enum_020e1cdc_1_2);
#endif
        StageCanvasToVRAM_020e23f4(canvasWindow);
        if (canvasWindow->pStaging_0_) FreeVRAMStagingMemory(canvasWindow->pStaging_0_);
        return 0;
    }
    return 1;
}
