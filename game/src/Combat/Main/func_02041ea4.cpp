#include <globaldefs.h>

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif


extern char gCursorEntryTagFormat_020eff87;
extern "C" int func_020d2ff0(const char* arg0);
extern "C" int sprintf(char* arg0, const char* arg1, ...);

// USA: AppendCursorTag_02041ea4
extern "C" ARM int AppendCursorTag_02041ea4(char* buffer, int entryIndex) {
    char* end = buffer + func_020d2ff0(buffer);
    return (end + sprintf(end, &gCursorEntryTagFormat_020eff87, entryIndex)) - buffer;
}
