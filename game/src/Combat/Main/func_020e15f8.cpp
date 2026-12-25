#include <globaldefs.h>

struct Struct_020e12a8;
extern "C" void SetEntryBounds_020e12a8(struct Struct_020e12a8* bounds, short left, short top, short right, short bottom);

struct DisplayWindow_020e2bd8;
extern "C" void InitDisplayWindow_020e2bd8(struct DisplayWindow_020e2bd8* displayWindow, int isSubScreen, int windowIndex);

// USA: InitCanvasWindow_020e15f8
extern "C" ARM void InitCanvasWindow_020e15f8(char* canvasWindow, int isSubScreen, int windowIndex) {
    *(int*)(canvasWindow + 0) = 0;
    *(int*)(canvasWindow + 4) = 0;
    *(unsigned char*)(canvasWindow + 8) = 0;
    int i;
    for (i = 0; i < 3; i++) {
        SetEntryBounds_020e12a8((struct Struct_020e12a8*)(canvasWindow + 0xa + i * 8), 0, 0, 0, 0);
    }
    *(short*)(canvasWindow + 0x22) = 0x7fff;
    *(short*)(canvasWindow + 0x24) = 0xf0a;
    InitDisplayWindow_020e2bd8((struct DisplayWindow_020e2bd8*)(canvasWindow + 0x28), isSubScreen, windowIndex);
}
