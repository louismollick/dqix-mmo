#include <globaldefs.h>

// USA: GetCanvasWindowLayout_020e1b24
extern "C" ARM void* GetCanvasWindowLayout_020e1b24(void* canvasWindow) {
    return *(void**)((char*)canvasWindow + 0x4);
}
