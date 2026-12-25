#include <globaldefs.h>

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif

extern "C" int func_020d2ff0(const char* arg0);
extern "C" int sprintf(char* arg0, const char* arg1, ...);
extern "C" const char gHorizontalSegmentTagFormat_020eff1b[];

// USA: AppendHorizontalLineSegmentTag_02041cf4
extern "C" ARM int AppendHorizontalLineSegmentTag_02041cf4(char* buffer, int colorIndex, int left, int right, int y) {
    char* end = buffer + func_020d2ff0(buffer);
    return (end + sprintf(end, gHorizontalSegmentTagFormat_020eff1b, colorIndex, left, right, y)) - buffer;
}
