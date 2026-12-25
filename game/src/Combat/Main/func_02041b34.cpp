#include <globaldefs.h>

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif

extern "C" int func_020d2ff0(const char* arg0);
extern "C" int sprintf(char* arg0, const char* arg1, ...);
extern const char gXYOffsetTagFormat_020efe9f;

// USA: AppendOffsetTag_02041b34
extern "C" ARM int AppendOffsetTag_02041b34(char* buffer, int xOffset, int yOffset) {
    char* end = buffer + func_020d2ff0(buffer);
    return (end + sprintf(end, &gXYOffsetTagFormat_020efe9f, xOffset, yOffset)) - buffer;
}
