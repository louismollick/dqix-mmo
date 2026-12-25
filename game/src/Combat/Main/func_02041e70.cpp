#include <globaldefs.h>

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif


extern char gTextColorTagFormat_020eff74;
extern "C" int func_020d2ff0(const char* arg0);
extern "C" int sprintf(char* arg0, const char* arg1, ...);

// USA: AppendTextColorTag_02041e70
extern "C" ARM int AppendTextColorTag_02041e70(char* buffer, int colorIndex) {
    char* end = buffer + func_020d2ff0(buffer);
    return (end + sprintf(end, &gTextColorTagFormat_020eff74, colorIndex)) - buffer;
}
