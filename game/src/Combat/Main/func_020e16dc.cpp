#include <globaldefs.h>

// USA: SetCanvasWindowTextColor_020e16dc
extern "C" ARM void SetCanvasWindowTextColor_020e16dc(unsigned char* canvasWindow, int textColorIndex, short textColor) {
    if (textColorIndex < 0) return;
    if (textColorIndex < 2) {
        *(short*)(canvasWindow + 0x22 + textColorIndex * 2) = textColor;
    }
}
