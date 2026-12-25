#include <globaldefs.h>

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif


extern "C" int func_020d2ff0(const char* arg0);
extern "C" int sprintf(char* arg0, const char* arg1, ...);
extern const char gFillRectangleTagFormat_020efec0;

// USA: AppendFilledRectTag_02041bac
extern "C" ARM int AppendFilledRectTag_02041bac(char* buffer, int colorIndex, int x, int y, int width, int height) {
    char* end = buffer + func_020d2ff0(buffer);
    return (end + sprintf(end, &gFillRectangleTagFormat_020efec0, colorIndex, x, y, width, height)) - buffer;
}
