#include <globaldefs.h>

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif

extern "C" int func_020d2ff0(const char* arg0);
extern "C" int sprintf(char* arg0, const char* arg1, ...);
extern "C" const char gFramedEntryTagFormat_020efee4[];

// USA: AppendFrameTag_02041c08
extern "C" ARM int AppendFrameTag_02041c08(char* buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin) {
    char* end = buffer + func_020d2ff0(buffer);
    return (end + sprintf(end, gFramedEntryTagFormat_020efee4, entryIndex, leftMargin, topMargin, rightMargin, bottomMargin)) - buffer;
}
