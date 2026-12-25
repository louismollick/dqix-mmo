#include <globaldefs.h>

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif


extern "C" int func_020d2ff0(const char* arg0);
extern "C" int sprintf(char* arg0, const char* arg1, ...);
extern const char gXYPositionTagFormat_020efe86;

// USA: AppendPositionTag_02041a90
extern "C" ARM int AppendPositionTag_02041a90(char* buffer, int x, int y) {
    char* end = buffer + func_020d2ff0(buffer);
    return (end + sprintf(end, &gXYPositionTagFormat_020efe86, x, y)) - buffer;
}
