#include <globaldefs.h>


extern "C" int func_020d2ff0(const char* arg0);
extern "C" int sprintf(char* arg0, const char* arg1, ...);
extern "C" const char gVerticalSegmentTagFormat_020eff2f[];


// USA: AppendVerticalLineSegmentTag_02041d48
extern "C" ARM int AppendVerticalLineSegmentTag_02041d48(char* buffer, int colorIndex, int x, int top, int bottom) {
    char* end = buffer + func_020d2ff0(buffer);
    return (end + sprintf(end, gVerticalSegmentTagFormat_020eff2f, colorIndex, x, top, bottom)) - buffer;
}
